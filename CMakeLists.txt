
cmake_minimum_required(VERSION 3.20)

project(Pacman LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)
pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)

add_executable(Pacman
        main.cpp
        src/WindowManager.cpp
        src/TextureManager.cpp
        src/Game.cpp
        src/Map.cpp
        src/Pacman.cpp
        src/Ghost.cpp
        src/Blinky.cpp
        src/Pinky.cpp
        src/Inky.cpp
        src/Clyde.cpp
        src/SoundManager.cpp
        src/FruitManager.cpp
        include/WallTiles.h
)
if(WIN32)
    target_sources(Pacman PRIVATE app.rc)
endif()
target_include_directories(Pacman PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(Pacman PRIVATE
        PkgConfig::SDL2
        PkgConfig::SDL2_IMAGE
        PkgConfig::SDL2_MIXER
        PkgConfig::SDL2_TTF
)
