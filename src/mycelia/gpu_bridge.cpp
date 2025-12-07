#include "mycelia/gpu_bridge.h"

#include <algorithm>
#include <stdexcept>
#include <string>

namespace mycelia::mycelia_adapter {
namespace {

std::vector<float> flatten_states(const FeatureVector& latest,
                                  const std::vector<FeatureVector>& history,
                                  int feature_dim) {
    const int rows = static_cast<int>(history.size() + 1);
    std::vector<float> buffer;
    buffer.reserve(static_cast<std::size_t>(rows * feature_dim));

    auto append = [&](const FeatureVector& vec) {
        for (int i = 0; i < feature_dim; ++i) {
            const float value = i < static_cast<int>(vec.values.size()) ? vec.values[i] : 0.0f;
            buffer.push_back(value);
        }
    };

    append(latest);
    for (const auto& prior : history) {
        append(prior);
    }

    return buffer;
}

}  // namespace

GpuBridge::GpuBridge() { initialize_device(); }

GpuBridge::GpuBridge(GpuBridge&& other) noexcept {
    gpu_index_ = other.gpu_index_;
    ready_ = other.ready_;
    other.ready_ = false;
    other.gpu_index_ = 0;
}

GpuBridge& GpuBridge::operator=(GpuBridge&& other) noexcept {
    if (this != &other) {
        if (ready_) {
            finish_gpu(gpu_index_);
            shutdown_gpu(gpu_index_);
        }

        gpu_index_ = other.gpu_index_;
        ready_ = other.ready_;
        other.ready_ = false;
        other.gpu_index_ = 0;
    }

    return *this;
}

GpuBridge::~GpuBridge() {
    if (ready_) {
        finish_gpu(gpu_index_);
        shutdown_gpu(gpu_index_);
    }
}

float GpuBridge::pairwise_similarity(const FeatureVector& latest,
                                     const std::vector<FeatureVector>& history) const {
    if (!ready_) {
        throw std::runtime_error("OpenCL driver not initialized: cc_OpenCL runtime unavailable");
    }

    const int N = static_cast<int>(history.size() + 1);
    const int D = static_cast<int>(latest.values.size());
    if (N <= 1 || D == 0) {
        return 0.0f;
    }

    const std::vector<float> state_matrix = flatten_states(latest, history, D);
    std::vector<float> similarity(static_cast<std::size_t>(N * N), 0.0f);

    if (!execute_pairwise_similarity_gpu(gpu_index_, const_cast<float*>(state_matrix.data()),
                                         similarity.data(), N, D)) {
        const char* last_error = cc_get_last_error();
        std::string message = "GPU pairwise similarity kernel execution failed";
        if (last_error) {
            message += std::string(": ") + last_error;
        }
        throw std::runtime_error(message);
    }

    float max_similarity = 0.0f;
    for (int j = 1; j < N; ++j) {
        max_similarity = std::max(max_similarity, similarity[j]);
    }

    return max_similarity;
}

void GpuBridge::initialize_device() {
    const int init_result = initialize_gpu(gpu_index_);
    if (init_result != 0) {
        const char* last_error = cc_get_last_error();
        std::string message = "GPU initialization failed via cc_OpenCL runtime";
        if (last_error) {
            message += std::string(": ") + last_error;
        }
        throw std::runtime_error(message);
    }

    ready_ = true;
}

}  // namespace mycelia::mycelia_adapter

