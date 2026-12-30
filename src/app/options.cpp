#include "options.hpp"

#include <cxxopts.hpp>

namespace {
using namespace rasterizer;
using namespace options;
cxxopts::ParseResult parse_options(int argc, const char** argv) {
    cxxopts::Options options("rasterizer", "A simple C++ rasterizer");

    options.add_options()("h,help", "Print usage")(
        "i,input", "Input file",
        cxxopts::value<std::string>()->default_value(""))(
        "v,verbosity", "Verbosity level threshold",
        cxxopts::value<int>()->default_value("3"))(
        "g,gui", "GUI mode", cxxopts::value<bool>()->default_value("false"))(
        "G,gpu", "GPU backend", cxxopts::value<bool>()->default_value("false"));

    auto ret = options.parse(argc, argv);
    if (ret.count("help")) {
        std::cout << options.help();
        exit(EXIT_SUCCESS);
    }
    return ret;
}

void validate_options(const rasterizer::options::options_t& in) {
    //throws on failure. caught by main try-catch
    if (!std::filesystem::exists(in.input_file))
        throw std::runtime_error("Invalid input file");
}

rasterizer::options::options_t construct_options(
    const cxxopts::ParseResult& in) {
    options_t ret;

    ret.input_file = std::filesystem::path{in["input"].as<std::string>()};
    ret.verbosity = static_cast<logger::log_level>(in["verbosity"].as<int>());
    ret.interface = in["gui"].as<bool>() ? options_t::interface::GUI
                                         : options_t::interface::TUI;
    ret.gpu_backend = in["gpu"].as<bool>();
    return ret;
}
}  // namespace

namespace rasterizer {

namespace options {

options_t get_options(int argc, const char** argv) {
    auto pr = parse_options(argc, argv);
    auto ret = construct_options(pr);
    validate_options(ret);
    return ret;
}

}  // namespace options
}  // namespace rasterizer