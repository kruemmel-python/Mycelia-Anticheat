#include "mycelia/feature_builder.h"

#include <cmath>

namespace mycelia::mycelia_adapter {

FeatureVector FeatureBuilder::build(const game::SimulationFrame& frame) const {
    FeatureVector features;
    features.label = "player_state";
    features.values.reserve(4 + frame.enemies.size() * 3);

    // --- Normalization Constants (based on GameConfig) ---
    // Durch das Skalieren aller Werte auf einen Bereich von ca. 0.0 bis 1.0
    // verhindern wir, dass große Zahlen (wie HP) den Vektor dominieren.
    // Ein Cheat (z.B. 350 HP) wird dann zu 3.5 und verzerrt den Winkel stark -> Erkennung!
    constexpr float NORM_HP = 100.0f;         // Max legal HP
    constexpr float NORM_POS = 50.0f;         // World bounds (+/- 50)
    constexpr float NORM_SPEED = 10.0f;       // Max expected speed buffer
    constexpr float NORM_ENEMY_HP = 25.0f;    // Max enemy HP

    // Player features: HP, position (x,y), speed magnitude.
    const auto& p = frame.player;
    float speed = std::sqrt(p.velocity.x * p.velocity.x + p.velocity.y * p.velocity.y);

    features.values.insert(features.values.end(), {
        p.hp / NORM_HP,           // 100 becomes 1.0, 350 becomes 3.5 (Outlier!)
        p.position.x / NORM_POS,  // Ranges approx -1.0 to 1.0
        p.position.y / NORM_POS,
        speed / NORM_SPEED
    });

    // Enemy aggregate: mean HP and centroid.
    float hp_sum = 0.0f;
    float centroid_x = 0.0f;
    float centroid_y = 0.0f;
    for (const auto& e : frame.enemies) {
        hp_sum += e.hp;
        centroid_x += e.position.x;
        centroid_y += e.position.y;
    }
    const float inv = frame.enemies.empty() ? 0.0f : 1.0f / static_cast<float>(frame.enemies.size());

    features.values.push_back((hp_sum * inv) / NORM_ENEMY_HP);
    features.values.push_back((centroid_x * inv) / NORM_POS);
    features.values.push_back((centroid_y * inv) / NORM_POS);

    return features;
}

}  // namespace mycelia::mycelia_adapter