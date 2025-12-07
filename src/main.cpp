#include <chrono>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>
#include <utility>

#include "cheat/buffer_patcher.h"
#include "game/game_world.h"
#include "mycelia/adapter.h"
#include "mycelia/feature_builder.h"
#include "mycelia/similarity.h"
#include "telemetry/logger.h"

using namespace std::chrono_literals;

int main(int argc, char** argv) {
    bool enable_cheat = false;
    if (argc > 1) {
        enable_cheat = std::string(argv[1]) == "--cheat";
    }

    mycelia::game::GameConfig config;
    config.enemy_count = 10;
    config.max_frames = 600;

    mycelia::game::GameWorld world(config);
    mycelia::cheat::BufferPatcher patcher(world.gpu_buffer());

    mycelia::telemetry::Logger logger(std::filesystem::path("data") / (enable_cheat ? "cheat" : "legal"));
    mycelia::mycelia_adapter::FeatureBuilder builder;
    mycelia::mycelia_adapter::SimilarityEngine engine(0.92f);
    mycelia::mycelia_adapter::Adapter adapter(builder, std::move(engine), logger, 125.0f);

    for (uint32_t frame = 0; frame < config.max_frames; ++frame) {
        world.update();

        if (enable_cheat) {
            patcher.apply_unfair_advantage(250.0f, 45, world.frame().frame_index);
            // Ensure the frame snapshot reflects any raw buffer mutations from the cheat tool.
            world.refresh_frame_from_buffer();
        }

        const auto& snapshot = world.frame();
        auto result = adapter.capture_and_analyze(snapshot);
        if (frame % 120 == 0) {
            logger.log_event({snapshot.frame_index, enable_cheat ? "cheat_tick" : "legal_tick", "heartbeat"});
        }

        if (frame % 60 == 0) {
            std::cout << "Frame " << snapshot.frame_index << " similarity=" << result.similarity
                      << " suspicious=" << std::boolalpha << result.suspicious << "\n";
        }

        std::this_thread::sleep_for(1ms);
    }

    logger.flush();
    return 0;
}

