#include "mycelia/adapter.h"

#include <utility>

namespace mycelia::mycelia_adapter {

Adapter::Adapter(FeatureBuilder builder, SimilarityEngine&& engine, telemetry::Logger& logger,
                 float max_expected_hp)
    : builder_(std::move(builder)),
      engine_(std::move(engine)),
      logger_(logger),
      max_expected_hp_(max_expected_hp) {}

SimilarityResult Adapter::capture_and_analyze(const game::SimulationFrame& frame) {
    auto vector = builder_.build(frame);

    std::vector<FeatureVector> history_copy{history_.begin(), history_.end()};
    auto similarity = engine_.execute_pairwise_similarity_gpu(vector, history_copy);

    const bool hp_out_of_bounds = frame.player.hp > max_expected_hp_;
    if (hp_out_of_bounds) {
        similarity.suspicious = true;
    }

    telemetry::FeatureDump dump{frame.frame_index, vector, similarity};
    logger_.log_feature(dump);

    history_.push_back(vector);
    if (history_.size() > max_history_) {
        history_.pop_front();
    }

    if (similarity.suspicious) {
        const auto payload = hp_out_of_bounds ? "hp_threshold_exceeded" : "outlier vector";
        logger_.log_event({frame.frame_index, "similarity_alert", payload});
    }

    return similarity;
}

}  // namespace mycelia::mycelia_adapter

