#include "cheat/buffer_patcher.h"

#include <algorithm>
#include <cstring>

namespace mycelia::cheat {

BufferPatcher::BufferPatcher(game::GPUBuffer& buffer) : buffer_(buffer) {}

void BufferPatcher::apply_unfair_advantage(float hp_boost, std::size_t every_n_frames, uint32_t current_frame) {
    if (every_n_frames == 0 || (current_frame % every_n_frames) != 0) {
        return;
    }

    auto bytes = buffer_.raw_bytes();
    if (bytes.empty()) return;

    // Overwrite the PlayerState HP directly in the byte array to simulate a rogue writer.
    float* player_hp = reinterpret_cast<float*>(bytes.data() + sizeof(uint32_t));
    *player_hp = std::min(9999.0f, *player_hp + hp_boost);

    // Reflect the mutated HP into the structured player state without memcpy-ing the whole object.
    buffer_.player().hp = *player_hp;
    buffer_.sync();
}

}  // namespace mycelia::cheat

