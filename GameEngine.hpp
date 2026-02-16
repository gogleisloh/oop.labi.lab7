#ifndef GAMEENGINE_HPP
#define GAMEENGINE_HPP

#include "DungeonEditor.hpp" 
#include <thread>
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <queue>
#include <random>
#include <memory>

class GameEngine {
private:
    DungeonEditor dungeon;  
    
    mutable std::mutex coutMutex;      
    
    std::thread movementThread;
    std::thread battleThread;
    std::thread mainThread;
    
    std::queue<std::pair<NPCPtr, NPCPtr>> battleQueue;
    std::mutex battleQueueMutex;
    std::condition_variable battleCV;
    
    std::atomic<bool> running;
    std::atomic<int> timeLeft;  

    static constexpr int MAP_WIDTH = 100;
    static constexpr int MAP_HEIGHT = 100;
    
    std::mt19937 gen;
    std::uniform_int_distribution<> distX;
    std::uniform_int_distribution<> distY;
    
    void initializeNPCs(int count);
    void movementTask();
    void battleTask();
    void mainTask();
    void printMap();
    void processBattle(NPCPtr attacker, NPCPtr defender);
    
public:
    GameEngine(int npcCount = 50);
    ~GameEngine();
    
    void run(int durationSeconds = 30);
    void stop();
    void printSurvivors() const;
};

#endif