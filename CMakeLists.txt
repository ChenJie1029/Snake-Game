cmake_minimum_required(VERSION 3.20)

project("Snake Game" LANGUAGES C CXX)

include(FetchContent)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2
    SOURCE_DIR "C:/Software/Developer/VisualStudio2022/Libraries/SDL2"
)

FetchContent_MakeAvailable(SDL2)

add_subdirectory("Snake Game")
