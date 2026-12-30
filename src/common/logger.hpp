#pragma once

#include <iostream>

#ifndef LOGGER_CT_THRESHOLD
#define LOGGER_CT_THRESHOLD DEBUG
#endif

namespace rasterizer {

namespace logger {

enum class log_level {
    NULLLOG = 0,
    FATAL = 1,
    ERROR = 2,
    WARNING = 3,
    INFO = 4,
    TRACE = 5,
    DEBUG = 6,
    COUNT
};

namespace log_detail__ {

constexpr std::string_view indentation_text = "    ";
constexpr log_level compile_time_log_threshold =
    logger::log_level::LOGGER_CT_THRESHOLD;

// inline (since C++17) enables external linkage for these variables
// making sure that these definitions(which are also modified in logger.cpp)
// are global, across all consumers of logger.hpp, under the same application
inline std::string log_prefix = "";
inline log_level runtime_log_threshold = log_level::DEBUG;

template <log_level lv>
consteval std::string_view log_level_to_string() {
    switch (lv) {
        case log_level::NULLLOG:
            return "[NULLLOG] ";
        case log_level::FATAL:
            return "[FATAL] ";
        case log_level::ERROR:
            return "[ERROR] ";
        case log_level::WARNING:
            return "[WARNING] ";
        case log_level::INFO:
            return "[INFO] ";
        case log_level::TRACE:
            return "[TRACE] ";
        case log_level::DEBUG:
            return "[DEBUG] ";
        default:
            return "";
    }
}

void set_log_level(const log_level lv);

void set_log_prefix(const std::string& s);

template <log_level lv>
consteval bool keep_logs() {
    using enum logger::log_level;
    return (lv <= compile_time_log_threshold && lv > log_level::NULLLOG);
}

template <typename T>
concept Streamable = requires(std::ostream & os, T a) {
    os << a;
};

struct null_stream {
    null_stream& operator<<(const Streamable auto&) { return *this; }
};

template <log_level lv>
struct valid_stream {
    unsigned indentation = 0;
    valid_stream& operator<<(const Streamable auto& s) {
        if (lv <= runtime_log_threshold) {
            for (unsigned i = 0; i < indentation; ++i)
                std::cout << indentation_text;
            std::cout << log_prefix << log_level_to_string<lv>() << s << '\n';
            indentation += 1;
        }
        return *this;
    }
};

template <log_level lv>
struct log_traits {
    using corresponding_stream =
        std::conditional<keep_logs<lv>(), valid_stream<lv>, null_stream>::type;
};

template <log_level lv>
consteval typename log_traits<lv>::corresponding_stream get_logger_stream() {
    if constexpr (keep_logs<lv>())
        return valid_stream<lv>{};
    else
        return null_stream{};
}

}  // namespace log_detail__

void initialize_logger(const std::string& s = "",
                       const log_level lv = log_level::INFO);

}  // namespace logger

}  // namespace rasterizer

using enum rasterizer::logger::log_level;
using rasterizer::logger::initialize_logger;
// macro which returns the correct stream, at compile time
#define LOG(x) rasterizer::logger::log_detail__::get_logger_stream<x>()