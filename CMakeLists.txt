cmake_minimum_required(VERSION 3.20)
project(Konkr VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY $<1:${CMAKE_BINARY_DIR}>)
set(EXEC_NAME ${PROJECT_NAME})

set(RES_PATH ${CMAKE_CURRENT_SOURCE_DIR}/res)
add_definitions("-DDEF_RES_PATH=${RES_PATH}")

include(FetchContent)

# SDL2_image config
set(SDL2IMAGE_JPG ON CACHE BOOL "Support loading JPEG images")
set(SDL2IMAGE_PNG ON CACHE BOOL "Support loading PNG images")
set(SDL2IMAGE_AVIF OFF CACHE BOOL "Support loading AVIF images")
set(SDL2IMAGE_BMP OFF CACHE BOOL "Support loading BMP images")
set(SDL2IMAGE_GIF OFF CACHE BOOL "Support loading GIF images")
set(SDL2IMAGE_JXL OFF CACHE BOOL "Support loading JXL images")
set(SDL2IMAGE_LBM OFF CACHE BOOL "Support loading LBM images")
set(SDL2IMAGE_PCX OFF CACHE BOOL "Support loading PCX images")
set(SDL2IMAGE_PNM OFF CACHE BOOL "Support loading PNM images")
set(SDL2IMAGE_QOI OFF CACHE BOOL "Support loading QOI images")
set(SDL2IMAGE_SVG OFF CACHE BOOL "Support loading SVG images")
set(SDL2IMAGE_TGA OFF CACHE BOOL "Support loading TGA images")
set(SDL2IMAGE_TIF OFF CACHE BOOL "Support loading TIFF images")
set(SDL2IMAGE_WEBP OFF CACHE BOOL "Support loading WEBP images")
set(SDL2IMAGE_XCF OFF CACHE BOOL "Support loading XCF images")
set(SDL2IMAGE_XPM OFF CACHE BOOL "Support loading XPM images")
set(SDL2IMAGE_XV OFF CACHE BOOL "Support loading XV images")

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