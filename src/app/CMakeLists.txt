set(APP_SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/options.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/app.cpp)

set(APP_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/options.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/app.hpp)

add_library(app SHARED
    ${APP_SRC})

target_sources(app
    PUBLIC
    ${APP_HEADERS})

target_include_directories(app
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(app
    PUBLIC
    cxxopts
    PUBLIC
    common)