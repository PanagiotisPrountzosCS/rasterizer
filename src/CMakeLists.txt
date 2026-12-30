add_subdirectory(3rd/cxxopts)

add_subdirectory(common)
add_subdirectory(engine)
add_subdirectory(tui)
add_subdirectory(app)

add_executable(rasterizer
    main.cpp)

target_link_libraries(rasterizer
    PRIVATE
    app
    common
    # engine
    # gui
    # tui
    )