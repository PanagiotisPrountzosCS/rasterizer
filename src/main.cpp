#include "app.hpp"
#include "logger.hpp"
#include "options.hpp"

#include <stdlib.h>
#include <stdexcept>

int main(int argc, const char** argv) {
    using namespace rasterizer;
    try {
        auto options = options::get_options(argc, argv);
        logger::initialize_logger("rasterizer", options.verbosity);

        // launch app
        app{};
        app.launch();
    } catch (const std::exception& e) {
        LOG(ERROR) << e.what();
        return EXIT_FAILURE;
    }
    // exit
    return EXIT_SUCCESS;
}