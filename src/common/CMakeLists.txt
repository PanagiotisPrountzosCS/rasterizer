set(COMMON_SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/logger.cpp)

set(COMMON_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/logger.hpp)

add_library(common SHARED
    ${COMMON_SRC})

if(CMAKE_BUILD_TYPE STREQUAL Debug)
    target_compile_definitions(common PUBLIC LOGGER_CT_THRESHOLD=DEBUG)
else()
    target_compile_definitions(common PUBLIC LOGGER_CT_THRESHOLD=TRACE)
endif()

target_sources(common
    PUBLIC
    ${COMMON_HEADERS})

target_include_directories(common
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR})