#include "mycelia/similarity.h"

namespace mycelia::mycelia_adapter {

SimilarityEngine::SimilarityEngine(float threshold) : threshold_(threshold) {}

SimilarityResult SimilarityEngine::execute_pairwise_similarity_gpu(
    const FeatureVector& latest, const std::vector<FeatureVector>& history) const {
    SimilarityResult result;
    result.threshold = threshold_;
    if (history.empty()) {
        result.similarity = 0.0f;
        result.suspicious = false;
        return result;
    }

    const float max_similarity = gpu_bridge_.pairwise_similarity(latest, history);

    result.similarity = max_similarity;
    result.suspicious = max_similarity < threshold_;
    return result;
}

}  // namespace mycelia::mycelia_adapter

