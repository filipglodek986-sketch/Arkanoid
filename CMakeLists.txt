cmake_minimum_required(VERSION 3.24)
project(Arkanoid LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(SFML)

add_library(ArkanoidCore STATIC
    src/Entity.cpp
    src/Paddle.cpp
    src/Ball.cpp
    src/Brick.cpp
    src/Bonus.cpp
    src/BonusFactory.cpp
    src/Level.cpp
    src/LevelLibrary.cpp
    src/Player.cpp
    src/Hud.cpp
    src/Game.cpp)
target_include_directories(ArkanoidCore PUBLIC src)
target_link_libraries(ArkanoidCore PUBLIC SFML::Graphics)

add_executable(Arkanoid src/main.cpp)
target_link_libraries(Arkanoid PRIVATE ArkanoidCore)

add_executable(ArkanoidTests tests/TestRunner.cpp tests/tests.cpp)
target_include_directories(ArkanoidTests PRIVATE tests)
target_link_libraries(ArkanoidTests PRIVATE ArkanoidCore)

enable_testing()
add_test(NAME ArkanoidTests COMMAND ArkanoidTests)
