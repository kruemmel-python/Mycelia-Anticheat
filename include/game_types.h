#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace mycelia::game {

struct Vec2 {
    float x{0.0f};
    float y{0.0f};
};

struct PlayerState {
    uint32_t id{0};
    float hp{100.0f};
    Vec2 position{};
    Vec2 velocity{};
};

struct EnemyState {
    uint32_t id{0};
    float hp{25.0f};
    Vec2 position{};
    Vec2 velocity{};
};

struct GameConfig {
    uint32_t enemy_count{10};
    uint32_t max_frames{600};
    float dt{0.016f};
    float world_bounds{50.0f};
};

struct SimulationFrame {
    uint32_t frame_index{0};
    PlayerState player{};
    std::vector<EnemyState> enemies{};
};

}  // namespace mycelia::game

namespace mycelia::mycelia_adapter {

struct FeatureVector {
    std::vector<float> values;
    std::string label;
};

struct SimilarityResult {
    float similarity{0.0f};
    float threshold{0.8f};
    bool suspicious{false};
};

}  // namespace mycelia::mycelia_adapter

namespace mycelia::telemetry {

struct EventRecord {
    uint32_t frame_index{0};
    std::string event_name;
    std::string payload;
};

struct FeatureDump {
    uint32_t frame_index{0};
    mycelia::mycelia_adapter::FeatureVector feature;
    mycelia::mycelia_adapter::SimilarityResult similarity;
};

}  // namespace mycelia::telemetry

