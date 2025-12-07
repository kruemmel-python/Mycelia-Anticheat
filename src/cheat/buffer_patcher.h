#pragma once

#include <cstddef>
#include <cstdint>

#include "game/gpu_buffer.h"

namespace mycelia::cheat {

class BufferPatcher {
  public:
    explicit BufferPatcher(game::GPUBuffer& buffer);

    // Simulates an external tool writing directly into GPU memory.
    void apply_unfair_advantage(float hp_boost, std::size_t every_n_frames, uint32_t current_frame);

  private:
    game::GPUBuffer& buffer_;
};

}  // namespace mycelia::cheat

