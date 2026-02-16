#include "NPC.hpp"
#include <cmath>
#include <random>
#include <chrono>

NPC::NPC(int x, int y, const std::string& name) 
    : x(x), y(y), name(name), isAlive(true) {
}

int NPC::getX() const {
    std::lock_guard<std::mutex> lock(mtx);  
    return x;
}

int NPC::getY() const {
    std::lock_guard<std::mutex> lock(mtx);  
    return y;
}

const std::string& NPC::getName() const {
    return name;
}

void NPC::moveRandomly(int mapWidth, int mapHeight) {
    if (!isAlive) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(mtx);  
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> moveDist(0, getMoveDistance());
    
    int moveX = moveDist(gen) * (gen() % 2 ? 1 : -1);
    int moveY = moveDist(gen) * (gen() % 2 ? 1 : -1);
    
    x = std::max(0, std::min(mapWidth - 1, x + moveX));
    y = std::max(0, std::min(mapHeight - 1, y + moveY));
}

double NPC::distanceTo(const NPC& other) const {
    std::lock_guard<std::mutex> lock1(mtx);      
    std::lock_guard<std::mutex> lock2(other.mtx); 
    
    int dx = x - other.x;
    int dy = y - other.y;
    return std::sqrt(dx * dx + dy * dy);
}

bool NPC::isInKillRange(const NPC& other) const {
    return distanceTo(other) <= getKillDistance();
}