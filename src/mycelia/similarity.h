#pragma once

#include <vector>

#include "game_types.h"
#include "mycelia/gpu_bridge.h"

namespace mycelia::mycelia_adapter {

class SimilarityEngine {
  public:
    explicit SimilarityEngine(float threshold = 0.8f);

    SimilarityEngine(const SimilarityEngine&) = delete;
    SimilarityEngine& operator=(const SimilarityEngine&) = delete;
    SimilarityEngine(SimilarityEngine&&) noexcept = default;
    SimilarityEngine& operator=(SimilarityEngine&&) noexcept = default;

    SimilarityResult execute_pairwise_similarity_gpu(const FeatureVector& latest,
                                                      const std::vector<FeatureVector>& history) const;

  private:
    GpuBridge gpu_bridge_{};
    float threshold_;
};

}  // namespace mycelia::mycelia_adapter

