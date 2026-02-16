#ifndef BATTLEVISITOR_HPP
#define BATTLEVISITOR_HPP

#include "NPCVisitor.hpp"
#include <memory>
#include "NPC.hpp"

class BattleVisitor : public NPCVisitor {
private:
    NPCPtr attacker;
    bool fightResult;
public:
    BattleVisitor(NPCPtr attacker);
    void visit(Squirrel& squirrel) override;
    void visit(Werewolf& werewolf) override;
    void visit(Druid& druid) override;
    
    bool getFightResult() const;
};

#endif