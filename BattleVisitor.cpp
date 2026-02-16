#include "BattleVisitor.hpp"
#include "ConcreteNPCs.hpp"
#include <stdexcept>
#include <string>

BattleVisitor::BattleVisitor(NPCPtr attacker) 
    : attacker(attacker), fightResult(false) {
}

bool BattleVisitor::getFightResult() const {
    return fightResult;
}

void BattleVisitor::visit(Squirrel& squirrel) {
    if (!attacker->isAlive) return;
    
    if (attacker->getType() == "Werewolf" || attacker->getType() == "Druid") {
        fightResult = true;
        squirrel.isAlive = false;
    } else if (attacker->getType() == "Squirrel") {
        fightResult = false;
    } else {
        fightResult = false;
    }
}

void BattleVisitor::visit(Werewolf& werewolf) {
    if (!attacker->isAlive) return;
    
    if (attacker->getType() == "Druid") {
        fightResult = true;
        werewolf.isAlive = false;
    } else if (attacker->getType() == "Squirrel") {
        fightResult = true;
        werewolf.isAlive = false;
    } else {
        fightResult = false;
    }
}

void BattleVisitor::visit(Druid& druid) {
    if (!attacker->isAlive) return;
    
    if (attacker->getType() == "Squirrel") {
        fightResult = true;
        druid.isAlive = false;
    } else if (attacker->getType() == "Werewolf") {
        fightResult = true;
        druid.isAlive = false;
    } else {
        fightResult = false;
    }
}