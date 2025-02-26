cmake_minimum_required(VERSION 3.20)
project(Konkr VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY $<1:${CMAKE_BINARY_DIR}>)
set(EXEC_NAME ${PROJECT_NAME})

include(FetchContent)

set(SDL2IMAGE_AVIF OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL
    GIT_TAG release-2.32.0
)
FetchContent_Declare(
    SDL_Image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image
    GIT_TAG release-2.8.5
)
FetchContent_Declare(
    SDL_Net
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_net
    GIT_TAG release-2.2.0
)
FetchContent_Declare(
    SDL_Ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf
    GIT_TAG release-2.24.0
)
FetchContent_MakeAvailable(SDL2 SDL_Image SDL_Net SDL_Ttf)

file(GLOB_RECURSE SOURCES src/*.cpp)
file(GLOB_RECURSE HEADERS src/*.hpp)

include_directories(
    ${sdl_SOURCE_DIR}/include
    src/
)

add_executable(${EXEC_NAME} ${SOURCES} ${HEADERS})
target_link_libraries(${EXEC_NAME} 
    PRIVATE SDL2::SDL2 SDL2_image::SDL2_image SDL2_net::SDL2_net SDL2_ttf::SDL2_ttf
)