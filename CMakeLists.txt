cmake_minimum_required(VERSION 3.10)
project(DungeonEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(DungeonEditor
    main.cpp                
    NPC.cpp
    ConcreteNPCs.cpp
    NPCFactory.cpp
    BattleVisitor.cpp
    DungeonEditor.cpp
    Observers.cpp
    GameEngine.cpp
)



find_package(Threads REQUIRED)
target_link_libraries(DungeonEditor Threads::Threads)


