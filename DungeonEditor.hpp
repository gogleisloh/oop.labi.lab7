#ifndef DUNGEONEDITOR_HPP
#define DUNGEONEDITOR_HPP

#include "NPC.hpp"
#include "Observers.hpp"
#include <vector>
#include <memory>

class DungeonEditor : public Observable {
private:
    std::vector<NPCPtr> npcs;
public:
    void addNPC(const NPCPtr& npc);
    void removeNPC(const NPCPtr& npc);
    
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
  
    void startBattle(float range);
    void printAll() const;
    
    const std::vector<NPCPtr>& getNPCs() const;
    
    using Observable::addObserver;
    using Observable::notifyObservers;
};

#endif
