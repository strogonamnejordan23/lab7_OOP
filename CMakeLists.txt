cmake_minimum_required(VERSION 3.10)
project(rpg_game)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# Исходные файлы
set(SRC_FILES
    src/NPC.cpp
    src/Fighter.cpp
    src/BattleQueue.cpp
    src/ThreadPool.cpp
    src/GameEngine.cpp
)

# Основное приложение
add_executable(rpg_game
    main.cpp
    ${SRC_FILES}
)

target_include_directories(rpg_game PRIVATE include)
target_link_libraries(rpg_game PRIVATE Threads::Threads)