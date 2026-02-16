#ifndef NPCVISITOR_HPP
#define NPCVISITOR_HPP

class Squirrel;
class Werewolf;
class Druid;

class NPCVisitor {
public:
    virtual ~NPCVisitor() = default;
    virtual void visit(Squirrel& squirrel) = 0;
    virtual void visit(Werewolf& werewolf) = 0;
    virtual void visit(Druid& druid) = 0;
};

#endif