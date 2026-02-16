#ifndef NPCFACTORY_HPP
#define NPCFACTORY_HPP

#include "NPC.hpp"
#include <string>

class NPCFactory {
public:
    static NPCPtr createNPC(const std::string& type, int x, int y, const std::string& name);
    static NPCPtr loadNPC(const std::string& data);
    static std::string saveNPC(const NPCPtr& npc);
};

#endif