#pragma once

#include <vector>

#include "cc_opencl.h"
#include "game_types.h"

namespace mycelia::mycelia_adapter {

class GpuBridge {
  public:
    GpuBridge();
    ~GpuBridge();

    GpuBridge(const GpuBridge&) = delete;
    GpuBridge& operator=(const GpuBridge&) = delete;
    GpuBridge(GpuBridge&& other) noexcept;
    GpuBridge& operator=(GpuBridge&& other) noexcept;

    // Computes the maximum cosine similarity between the latest feature vector
    // and the provided history using the OpenCL pairwise similarity kernel.
    float pairwise_similarity(const FeatureVector& latest,
                              const std::vector<FeatureVector>& history) const;

  private:
    void initialize_device();
    int gpu_index_{0};
    bool ready_{false};
};

}  // namespace mycelia::mycelia_adapter

