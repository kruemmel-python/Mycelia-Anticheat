#pragma once

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "game_types.h"

namespace mycelia::telemetry {

class Logger {
  public:
    explicit Logger(std::filesystem::path base_dir);

    void log_event(const EventRecord& event);
    void log_feature(const FeatureDump& dump);

    void flush();

  private:
    std::filesystem::path base_dir_;
    std::vector<EventRecord> events_;
    std::vector<FeatureDump> features_;

    void ensure_dirs();
};

}  // namespace mycelia::telemetry

