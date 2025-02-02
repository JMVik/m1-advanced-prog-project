cmake_minimum_required(VERSION 3.28)
project(ProgAvancee VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY $<1:${CMAKE_BINARY_DIR}>)
set(EXEC_NAME ${PROJECT_NAME})

include(FetchContent)

FetchContent_Declare(
    SDL
    GIT_REPOSITORY https://github.com/libsdl-org/SDL
    GIT_TAG release-2.30.x
)

FetchContent_MakeAvailable(SDL)

file(GLOB_RECURSE SOURCES src/*.cpp)
file(GLOB_RECURSE HEADERS src/*.hpp)

include_directories(
    ${sdl_SOURCE_DIR}/include
    src/
)

add_executable(${EXEC_NAME} ${SOURCES} ${HEADERS})
target_link_libraries(${EXEC_NAME} 
    PRIVATE SDL2::SDL2
)