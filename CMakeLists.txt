cmake_minimum_required(VERSION 3.16)
project(LSM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

add_executable(game
    src/main.cpp
    src/note.cpp
    src/lane.cpp
    src/audioManager.cpp
    src/konNote.cpp
    src/chartManager.cpp
)

target_include_directories(game PRIVATE src)
target_link_libraries(game sfml-graphics sfml-window sfml-system sfml-audio)
