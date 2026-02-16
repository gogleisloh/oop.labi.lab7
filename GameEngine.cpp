#include "GameEngine.hpp"
#include <iostream>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include "NPCFactory.hpp"
#include "BattleVisitor.hpp"

GameEngine::GameEngine(int npcCount) 
    : gen(std::random_device{}()), 
      distX(0, MAP_WIDTH - 1), 
      distY(0, MAP_HEIGHT - 1),
      running(false), 
      timeLeft(0) {
    
    dungeon.addObserver(std::make_shared<ConsoleObserver>());
    dungeon.addObserver(std::make_shared<FileObserver>("game_log_lab7.txt"));
    
    initializeNPCs(npcCount);
}

GameEngine::~GameEngine() {
    if (running) {
        stop();
    }
}

void GameEngine::initializeNPCs(int count) {
    std::vector<std::string> types = {"Squirrel", "Werewolf", "Druid"};
    std::uniform_int_distribution<> typeDist(0, 2);
    
    for (int i = 0; i < count; ++i) {
        std::string type = types[typeDist(gen)];
        std::string name = type + "_" + std::to_string(i);
        int x = distX(gen);
        int y = distY(gen);
        
        NPCPtr npc = NPCFactory::createNPC(type, x, y, name);
        dungeon.addNPC(npc);
    }
    
    {
        std::lock_guard<std::mutex> coutLock(coutMutex);
        std::cout << "Created " << count << " NPCs" << std::endl;
    }
}

void GameEngine::run(int durationSeconds) {
    if (running.load()) {
        std::lock_guard<std::mutex> coutLock(coutMutex);
        std::cout << "Game is already running!" << std::endl;
        return;
    }
    
    running = true;
    timeLeft = durationSeconds;
    
    {
        std::lock_guard<std::mutex> coutLock(coutMutex);
        std::cout << "Starting simulation for " << durationSeconds << " seconds" << std::endl;
        std::cout << "Map size: " << MAP_WIDTH << "x" << MAP_HEIGHT << std::endl;
    }
    
    movementThread = std::thread();
    battleThread = std::thread();
    mainThread = std::thread();
    
    movementThread = std::thread(&GameEngine::movementTask, this);
    battleThread = std::thread(&GameEngine::battleTask, this);
    mainThread = std::thread(&GameEngine::mainTask, this);
}

void GameEngine::stop() {
    bool wasRunning = running.exchange(false);
    
    if (!wasRunning) {
        return;  
    }
    
    battleCV.notify_all();
    
    if (movementThread.joinable() && movementThread.get_id() != std::this_thread::get_id()) {
        movementThread.join();
    }
    
    if (battleThread.joinable() && battleThread.get_id() != std::this_thread::get_id()) {
        battleThread.join();
    }
    
    if (mainThread.joinable() && mainThread.get_id() != std::this_thread::get_id()) {
        mainThread.join();
    }
}

void GameEngine::movementTask() {
    while (running.load()) {
        if (timeLeft <= 0) {
            break;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        const auto& allNPCs = dungeon.getNPCs();
        std::vector<NPCPtr> aliveNPCs;
        
        for (const auto& npc : allNPCs) {
            if (npc->isAlive) {
                aliveNPCs.push_back(npc);
            }
        }
        
        for (size_t i = 0; i < aliveNPCs.size(); ++i) {
            if (!running.load()) break;
            if (!aliveNPCs[i]->isAlive) continue;
            
            aliveNPCs[i]->moveRandomly(MAP_WIDTH, MAP_HEIGHT);
            
            for (size_t j = 0; j < aliveNPCs.size(); ++j) {
                if (!running.load()) break;
                if (i == j || !aliveNPCs[j]->isAlive) continue;
                
                if (aliveNPCs[i]->distanceTo(*aliveNPCs[j]) <= aliveNPCs[i]->getKillDistance()) {
                    {
                        std::lock_guard<std::mutex> lock(battleQueueMutex);
                        battleQueue.push({aliveNPCs[i], aliveNPCs[j]});
                    }
                    battleCV.notify_one();
                }
            }
        }
    }
}

void GameEngine::battleTask() {
    std::random_device rd;
    std::mt19937 localGen(rd());
    std::uniform_int_distribution<> dice(1, 6);
    
    while (running.load()) {
        if (timeLeft <= 0) {
            break;
        }
        
        std::pair<NPCPtr, NPCPtr> battlePair;
        bool hasBattle = false;
        
        {
            std::unique_lock<std::mutex> lock(battleQueueMutex);
            
            if (battleCV.wait_for(lock, std::chrono::milliseconds(500), 
                [this]() { return !battleQueue.empty(); })) {
                
                battlePair = battleQueue.front();
                battleQueue.pop();
                hasBattle = true;
            }
        }
        
        if (hasBattle && battlePair.first->isAlive && battlePair.second->isAlive) {
            int attackPower = dice(localGen);
            int defensePower = dice(localGen);
            
            if (attackPower > defensePower) {
                BattleVisitor visitor(battlePair.first);
                battlePair.second->accept(visitor);
                
                if (visitor.getFightResult()) {
                    std::lock_guard<std::mutex> coutLock(coutMutex);
                    std::cout << "[BATTLE] " << battlePair.first->getName() 
                              << " (" << battlePair.first->getType() 
                              << ") killed " << battlePair.second->getName() 
                              << " (" << battlePair.second->getType() 
                              << ") [Dice: " << attackPower << " vs " << defensePower << "]" 
                              << std::endl;
                }
            }
        }
    }
}

void GameEngine::mainTask() {
    auto startTime = std::chrono::steady_clock::now();
    
    while (running.load() && timeLeft > 0) {
        printMap();
        
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - startTime).count();
        timeLeft = std::max(0, static_cast<int>(30 - elapsed));
    }
    
    running = false;
    battleCV.notify_all();  
    
    {
        std::lock_guard<std::mutex> coutLock(coutMutex);
        std::cout << "\n=== Game Over ===" << std::endl;
    }
    
    printSurvivors();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

void GameEngine::printMap() {
    const auto& npcs = dungeon.getNPCs();
    
    {
        std::lock_guard<std::mutex> coutLock(coutMutex);
        
        std::cout << "\n=== MAP (Time: " << timeLeft << "s) ===" << std::endl;
        
        const int DISPLAY_WIDTH = 20;
        const int DISPLAY_HEIGHT = 20;
        
        char mapGrid[DISPLAY_HEIGHT][DISPLAY_WIDTH];
        for (int y = 0; y < DISPLAY_HEIGHT; ++y) {
            for (int x = 0; x < DISPLAY_WIDTH; ++x) {
                mapGrid[y][x] = '.';
            }
        }
        
        int aliveCount = 0;
        
        for (const auto& npc : npcs) {
            if (npc->isAlive) {
                aliveCount++;
                int x = npc->getX() * DISPLAY_WIDTH / MAP_WIDTH;
                int y = npc->getY() * DISPLAY_HEIGHT / MAP_HEIGHT;
                
                if (x >= 0 && x < DISPLAY_WIDTH && y >= 0 && y < DISPLAY_HEIGHT) {
                    char symbol = '.';
                    if (npc->getType() == "Squirrel") symbol = 'S';
                    else if (npc->getType() == "Werewolf") symbol = 'W';
                    else if (npc->getType() == "Druid") symbol = 'D';
                    
                    mapGrid[y][x] = symbol;
                }
            }
        }
        
        for (int y = 0; y < DISPLAY_HEIGHT; ++y) {
            for (int x = 0; x < DISPLAY_WIDTH; ++x) {
                std::cout << mapGrid[y][x];
            }
            std::cout << std::endl;
        }
        
        std::cout << "Alive NPCs: " << aliveCount << std::endl;
        std::cout << "------------------------" << std::endl;
    }
}

void GameEngine::printSurvivors() const {
    dungeon.printAll();
}