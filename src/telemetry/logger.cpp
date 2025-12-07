#include "telemetry/logger.h"

#include <iomanip>
#include <iostream>

namespace mycelia::telemetry {

Logger::Logger(std::filesystem::path base_dir) : base_dir_(std::move(base_dir)) { ensure_dirs(); }

void Logger::log_event(const EventRecord& event) { events_.push_back(event); }

void Logger::log_feature(const FeatureDump& dump) { features_.push_back(dump); }

void Logger::ensure_dirs() {
    std::filesystem::create_directories(base_dir_ / "events");
    std::filesystem::create_directories(base_dir_ / "features");
}

void Logger::flush() {
    ensure_dirs();

    std::ofstream events_file(base_dir_ / "events" / "events.log", std::ios::app);
    for (const auto& ev : events_) {
        events_file << ev.frame_index << "," << ev.event_name << "," << ev.payload << "\n";
    }
    events_.clear();

    std::ofstream feature_file(base_dir_ / "features" / "features.csv", std::ios::app);
    for (const auto& dump : features_) {
        feature_file << dump.frame_index << "," << dump.similarity.similarity << ","
                     << dump.similarity.threshold << "," << dump.similarity.suspicious;
        for (float value : dump.feature.values) {
            feature_file << "," << std::setprecision(5) << value;
        }
        feature_file << "\n";
    }
    features_.clear();
}

}  // namespace mycelia::telemetry

