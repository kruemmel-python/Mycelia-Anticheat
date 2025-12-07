#include "game/gpu_buffer.h"

#include <cstring>      // std::memcpy
#include <stdexcept>    // std::out_of_range

namespace mycelia::game {

GPUBuffer::GPUBuffer(const GameConfig& config) {
    reset(config);
}

void GPUBuffer::reset(const GameConfig& config) {
    // Spieler auf Default setzen
    player_ = PlayerState{};

    // Gegnerliste auf gewünschte Anzahl setzen
    enemies_.assign(config.enemy_count, EnemyState{});
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        enemies_[i].id = static_cast<uint32_t>(i + 1);
    }

    // CPU-Shadow-Puffer neu aufbauen
    rebuild_backing_bytes();
}

PlayerState& GPUBuffer::player() {
    return player_;
}

EnemyState& GPUBuffer::enemy(std::size_t index) {
    if (index >= enemies_.size()) {
        throw std::out_of_range("GPUBuffer::enemy index out of range");
    }
    return enemies_[index];
}

Span<EnemyState> GPUBuffer::enemies() {
    if (enemies_.empty()) {
        return Span<EnemyState>{nullptr, 0};
    }
    return Span<EnemyState>{enemies_.data(), enemies_.size()};
}

Span<std::byte> GPUBuffer::raw_bytes() {
    if (backing_bytes_.empty()) {
        return Span<std::byte>{nullptr, 0};
    }
    return Span<std::byte>{backing_bytes_.data(), backing_bytes_.size()};
}

void GPUBuffer::sync() {
    // Player + Enemies erneut in backing_bytes_ packen
    rebuild_backing_bytes();
}

void GPUBuffer::rebuild_backing_bytes() {
    const std::size_t total_size =
        sizeof(PlayerState) + enemies_.size() * sizeof(EnemyState);

    backing_bytes_.clear();
    backing_bytes_.resize(total_size);

    std::byte* cursor = backing_bytes_.data();

    // PlayerState kopieren
    std::memcpy(cursor, &player_, sizeof(PlayerState));
    cursor += sizeof(PlayerState);

    // EnemyStates kopieren
    if (!enemies_.empty()) {
        std::memcpy(cursor,
                    enemies_.data(),
                    enemies_.size() * sizeof(EnemyState));
    }
}

}  // namespace mycelia::game
