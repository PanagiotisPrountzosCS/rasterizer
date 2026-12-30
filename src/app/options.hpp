#pragma once

#include "logger.hpp"

#include <filesystem>

namespace rasterizer {

namespace options {

struct options_t {
    std::filesystem::path input_file;
    logger::log_level verbosity;

    //interface
    enum class interface : int { TUI = 0, GUI = 1, COUNT } interface;

    //gpu/software?
    bool gpu_backend;
};

options_t get_options(int argc, const char** argv);

}  // namespace options

}  // namespace rasterizer