#pragma once

#include <deque>

#include "game_types.h"
#include "mycelia/feature_builder.h"
#include "mycelia/similarity.h"
#include "telemetry/logger.h"

namespace mycelia::mycelia_adapter {

class Adapter {
  public:
    Adapter(FeatureBuilder builder, SimilarityEngine&& engine, telemetry::Logger& logger,
            float max_expected_hp = 125.0f);

    SimilarityResult capture_and_analyze(const game::SimulationFrame& frame);

  private:
    FeatureBuilder builder_;
    SimilarityEngine engine_;
    telemetry::Logger& logger_;
    float max_expected_hp_;
    std::deque<FeatureVector> history_{};
    std::size_t max_history_{120};
};

}  // namespace mycelia::mycelia_adapter

