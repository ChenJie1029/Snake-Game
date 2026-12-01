cmake_minimum_required(VERSION 3.20)

project("Snake Game" LANGUAGES C CXX)

include(FetchContent)

# 统一设置第三方库路径
set(LIBRARIES_DIR
    "C:/Software/Developer/VisualStudio2022/Libraries"
)

# ==================== SDL2 ====================

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2
    SOURCE_DIR "${LIBRARIES_DIR}/SDL2"
)

FetchContent_MakeAvailable(SDL2)

# ================= SDL2_image =================

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_VENDORED OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_BACKEND_STB ON CACHE BOOL "" FORCE)
set(SDL2IMAGE_PNG ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2_image
    SOURCE_DIR "${LIBRARIES_DIR}/SDL2_image"
)

FetchContent_MakeAvailable(SDL2_image)

# ==================== 项目 ====================

add_subdirectory("Snake Game")
