add_executable(CMakeTarget
    "Snake Game.cpp"
    "Snake Game.h"
    "Scene.h"
    "Scene.cpp"
    "World.h"
    "World.cpp"
    "MovementSystem.h"
    "MovementSystem.cpp"
    "FileIO.h"
    "FileIO.cpp"
)

set_property(TARGET CMakeTarget PROPERTY CXX_STANDARD 20)

target_include_directories(CMakeTarget PRIVATE
    "${sdl2_SOURCE_DIR}/include"
)

target_compile_definitions(CMakeTarget PRIVATE
    SDL_MAIN_HANDLED
)

target_link_libraries(CMakeTarget PRIVATE
    SDL2::SDL2-static
    SDL2_image::SDL2_image-static
)

# 编译完成后自动复制图片资源
add_custom_command(
    TARGET CMakeTarget
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:CMakeTarget>/assets"
)