#include "game/game_world.h"

#include <algorithm>
#include <cmath>
#include <random>

namespace mycelia::game {

GameWorld::GameWorld(GameConfig config)
    : config_(config), buffer_(config), rng_(std::random_device{}()) {
    current_frame_.enemies.resize(config_.enemy_count);
}

void GameWorld::update() {
    integrate_player(config_.dt);
    integrate_enemies(config_.dt);
    buffer_.sync();  // keep raw view consistent

    current_frame_.frame_index += 1;
    current_frame_.player = buffer_.player();
    for (std::size_t i = 0; i < buffer_.enemies().size(); ++i) {
        current_frame_.enemies[i] = buffer_.enemy(i);
    }
}

void GameWorld::refresh_frame_from_buffer() {
    current_frame_.player = buffer_.player();
    for (std::size_t i = 0; i < buffer_.enemies().size(); ++i) {
        current_frame_.enemies[i] = buffer_.enemy(i);
    }
}

void GameWorld::integrate_player(float dt) {
    auto& player = buffer_.player();
    player.id = 0;

    // deterministic but visible motion
    player.velocity.x = std::sin(static_cast<float>(current_frame_.frame_index) * 0.1f) * 5.0f;
    player.velocity.y = std::cos(static_cast<float>(current_frame_.frame_index) * 0.1f) * 5.0f;

    player.position.x += player.velocity.x * dt;
    player.position.y += player.velocity.y * dt;

    // simple wrap
    if (player.position.x > config_.world_bounds) player.position.x = -config_.world_bounds;
    if (player.position.x < -config_.world_bounds) player.position.x = config_.world_bounds;
    if (player.position.y > config_.world_bounds) player.position.y = -config_.world_bounds;
    if (player.position.y < -config_.world_bounds) player.position.y = config_.world_bounds;
}

void GameWorld::integrate_enemies(float dt) {
    auto noise = std::normal_distribution<float>(0.0f, 0.5f);
    for (std::size_t i = 0; i < buffer_.enemies().size(); ++i) {
        auto& enemy = buffer_.enemy(i);
        enemy.velocity.x = noise(rng_);
        enemy.velocity.y = noise(rng_);
        enemy.position.x += enemy.velocity.x * dt;
        enemy.position.y += enemy.velocity.y * dt;

        if (enemy.position.x > config_.world_bounds) enemy.position.x = -config_.world_bounds;
        if (enemy.position.x < -config_.world_bounds) enemy.position.x = config_.world_bounds;
        if (enemy.position.y > config_.world_bounds) enemy.position.y = -config_.world_bounds;
        if (enemy.position.y < -config_.world_bounds) enemy.position.y = config_.world_bounds;

        // Slowly drain HP to make legal data shift.
        enemy.hp = std::max(0.0f, enemy.hp - 0.01f * dt);
    }
}

}  // namespace mycelia::game

