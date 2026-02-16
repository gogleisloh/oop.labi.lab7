#include "DungeonEditor.hpp"
#include "NPCFactory.hpp"
#include "BattleVisitor.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <stdexcept>

void DungeonEditor::addNPC(const NPCPtr& npc) {
    npcs.push_back(npc);
    std::string message = "Added " + npc->getType() + " '" + npc->getName() + 
                          "' at (" + std::to_string(npc->getX()) + ", " + 
                          std::to_string(npc->getY()) + ")";
    notifyObservers(message);
}

void DungeonEditor::removeNPC(const NPCPtr& npc) {
    auto it = std::remove_if(npcs.begin(), npcs.end(),
        [&](const NPCPtr& ptr) { return ptr == npc; });
    npcs.erase(it, npcs.end());
}

void DungeonEditor::printAll() const {
    std::cout << "=== NPC List ===" << std::endl;
    for (const auto& npc : npcs) {
        if (npc->isAlive) {
            std::cout << npc->getType() << " '" << npc->getName() 
                      << "' at (" << npc->getX() << ", " << npc->getY() << ")"
                      << std::endl;
        }
    }
    std::cout << "Total: " << npcs.size() << " NPCs" << std::endl;
}

void DungeonEditor::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing");
    }
    
    for (const auto& npc : npcs) {
        file << NPCFactory::saveNPC(npc) << std::endl;
    }
    file.close();
    
    const_cast<DungeonEditor*>(this)->notifyObservers(
        "Saved " + std::to_string(npcs.size()) + " NPCs to " + filename
    );
}

void DungeonEditor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for reading");
    }
    
    npcs.clear();
    std::string line;
    while (std::getline(file, line)) {
        try {
            NPCPtr npc = NPCFactory::loadNPC(line);
            npcs.push_back(npc);
        } catch (const std::exception& e) {
            std::cerr << "Error loading NPC: " << e.what() << std::endl;
        }
    }
    file.close();
    
    notifyObservers("Loaded " + std::to_string(npcs.size()) + " NPCs from " + filename);
}

void DungeonEditor::startBattle(float range) {
    notifyObservers("=== BATTLE STARTED (range: " + std::to_string(range) + ") ===");
    
    std::vector<NPCPtr> aliveNPCs;
    for (const auto& npc : npcs) {
        if (npc->isAlive) {
            aliveNPCs.push_back(npc);
        }
    }
    
    for (size_t i = 0; i < aliveNPCs.size(); ++i) {
        if (!aliveNPCs[i]->isAlive) continue;
        
        for (size_t j = 0; j < aliveNPCs.size(); ++j) {
            if (i == j || !aliveNPCs[j]->isAlive) continue;
            
            int dx = aliveNPCs[i]->getX() - aliveNPCs[j]->getX();
            int dy = aliveNPCs[i]->getY() - aliveNPCs[j]->getY();
            float distance = std::sqrt(dx*dx + dy*dy);
            
            if (distance <= range) {
                BattleVisitor visitor(aliveNPCs[i]);
                aliveNPCs[j]->accept(visitor);
                
                if (visitor.getFightResult()) {
                    std::string message = aliveNPCs[i]->getName() + " (" + aliveNPCs[i]->getType() + 
                                          ") killed " + aliveNPCs[j]->getName() + 
                                          " (" + aliveNPCs[j]->getType() + ")";
                    notifyObservers(message);
                    aliveNPCs[j]->isAlive = false;
                }


}
        }
    }
    
    npcs.erase(std::remove_if(npcs.begin(), npcs.end(),
        [](const NPCPtr& npc) { return !npc->isAlive; }), npcs.end());
    
    notifyObservers("=== BATTLE ENDED ===");
    notifyObservers("Survivors: " + std::to_string(npcs.size()));
}

const std::vector<NPCPtr>& DungeonEditor::getNPCs() const {
    return npcs;
}