#include "logger.hpp"

namespace rasterizer {
void set_log_level(const logger::log_level lv) {
    logger::log_detail__::runtime_log_threshold = lv;
}

void set_log_prefix(const std::string& s) {
    logger::log_detail__::log_prefix = s;
    logger::log_detail__::log_prefix.push_back(' ');
}

void logger::initialize_logger(const std::string& s, const log_level lv) {
    set_log_level(lv);
    set_log_prefix(s);
}
}  // namespace rasterizer