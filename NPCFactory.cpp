#include "NPCFactory.hpp"
#include "ConcreteNPCs.hpp"
#include <sstream>
#include <stdexcept>  

NPCPtr NPCFactory::createNPC(const std::string& type, int x, int y, const std::string& name) {
    if ((x < 0)||(  x > 500)||  (y < 0) || (y > 500)) {
        throw std::invalid_argument("Coordinates must be between 0 and 500");
    }
    
    if (type == "Squirrel") {
        return std::make_shared<Squirrel>(x, y, name);
    } else if (type == "Werewolf") {
        return std::make_shared<Werewolf>(x, y, name);
    } else if (type == "Druid") {
        return std::make_shared<Druid>(x, y, name);
    }
    throw std::invalid_argument("Unknown NPC type");
}

NPCPtr NPCFactory::loadNPC(const std::string& data) {
    std::istringstream iss(data);
    std::string type, name;
    int x, y;
    
    if (!(iss >> type >> x >> y >> std::ws)) {
        throw std::runtime_error("Invalid NPC data format");
    }
    
    std::getline(iss, name);
    return createNPC(type, x, y, name);
}

std::string NPCFactory::saveNPC(const NPCPtr& npc) {
    std::ostringstream oss;
    oss << npc->getType() << " " 
        << npc->getX() << " " 
        << npc->getY() << " " 
        << npc->getName();
    return oss.str();
}