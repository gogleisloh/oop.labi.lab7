#include "ConcreteNPCs.hpp"
#include <iostream>

Squirrel::Squirrel(int x, int y, const std::string& name) 
    : NPC(x, y, name) {
}

void Squirrel::accept(NPCVisitor& visitor) {
    visitor.visit(*this);
}

std::string Squirrel::getType() const {
    return "Squirrel";
}

int Squirrel::getMoveDistance() const {
    return 5;
}

int Squirrel::getKillDistance() const {
    return 5;
}

Werewolf::Werewolf(int x, int y, const std::string& name) 
    : NPC(x, y, name) {
}

void Werewolf::accept(NPCVisitor& visitor) {
    visitor.visit(*this);
}

std::string Werewolf::getType() const {
    return "Werewolf";
}

int Werewolf::getMoveDistance() const {
    return 40;
}

int Werewolf::getKillDistance() const {
    return 5;
}

Druid::Druid(int x, int y, const std::string& name) 
    : NPC(x, y, name) {
}

void Druid::accept(NPCVisitor& visitor) {
    visitor.visit(*this);
}

std::string Druid::getType() const {
    return "Druid";
}

int Druid::getMoveDistance() const {
    return 10;
}

int Druid::getKillDistance() const {
    return 10;
}