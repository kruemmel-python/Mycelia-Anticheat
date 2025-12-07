#pragma once

#include <cstddef>   // std::byte, std::size_t
#include <vector>

#include "game_types.h"

namespace mycelia::game {

// -----------------------------------------------------------------------------
// Minimaler, eigener Span-Typ (pointer + size)
//   - Keine Abhängigkeit von std::span, funktioniert mit GCC 10 / TDM problemlos.
// -----------------------------------------------------------------------------
template <typename T>
class Span {
public:
    using value_type = T;
    using pointer    = T*;
    using reference  = T&;
    using size_type  = std::size_t;

    Span() noexcept : data_(nullptr), size_(0) {}
    Span(pointer data, size_type size) noexcept : data_(data), size_(size) {}

    pointer   data()  const noexcept { return data_; }
    size_type size()  const noexcept { return size_; }
    bool      empty() const noexcept { return size_ == 0; }

    pointer   begin() const noexcept { return data_; }
    pointer   end()   const noexcept { return data_ + size_; }

    reference operator[](size_type i) const noexcept { return data_[i]; }

private:
    pointer   data_;
    size_type size_;
};

class GPUBuffer {
public:
    explicit GPUBuffer(const GameConfig& config);

    // Setzt den Buffer auf eine neue Config zurück (z. B. neues Match)
    void reset(const GameConfig& config);

    // Direkter Zugriff auf den Player-State
    PlayerState& player();

    // Zugriff auf einen einzelnen Gegner-State
    EnemyState& enemy(std::size_t index);

    // Sicht auf alle Gegner-States
    Span<EnemyState> enemies();

    // Rohbytes (Player + Enemies linearisiert)
    Span<std::byte> raw_bytes();

    // Synchronisiert player_ + enemies_ in backing_bytes_
    void sync();

private:
    PlayerState             player_{};
    std::vector<EnemyState> enemies_{};
    std::vector<std::byte>  backing_bytes_{};

    void rebuild_backing_bytes();
};

}  // namespace mycelia::game
