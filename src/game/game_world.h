#pragma once

#include <random>

#include "game/gpu_buffer.h"

namespace mycelia::game {

class GameWorld {
  public:
    explicit GameWorld(GameConfig config);

    void update();
    const SimulationFrame& frame() const { return current_frame_; }
    GPUBuffer& gpu_buffer() { return buffer_; }

    // Rebuilds the structured frame snapshot from the authoritative GPU buffer.
    // Use after external writers (e.g., cheat/debug tools) mutate raw bytes so
    // downstream feature extraction sees the tampered state.
    void refresh_frame_from_buffer();

  private:
    GameConfig config_{};
    GPUBuffer buffer_;
    SimulationFrame current_frame_{};
    std::mt19937 rng_;

    void integrate_player(float dt);
    void integrate_enemies(float dt);
};

}  // namespace mycelia::game

