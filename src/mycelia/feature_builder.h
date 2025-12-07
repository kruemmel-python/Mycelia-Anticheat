#pragma once

#include <vector>

#include "game_types.h"

namespace mycelia::mycelia_adapter {

class FeatureBuilder {
  public:
    FeatureVector build(const game::SimulationFrame& frame) const;
};

}  // namespace mycelia::mycelia_adapter

