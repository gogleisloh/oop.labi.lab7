#ifndef NPC_HPP
#define NPC_HPP

#include <string>
#include <memory>
#include <mutex>

class NPCVisitor;

class NPC {
protected:
    int x, y;
    std::string name;
    mutable std::mutex mtx;  
    
public:
    NPC(int x, int y, const std::string& name);
    virtual ~NPC() = default;

    virtual void accept(NPCVisitor& visitor) = 0;
    virtual std::string getType() const = 0;
    
    virtual int getMoveDistance() const = 0;    
    virtual int getKillDistance() const = 0;    
    
    int getX() const;
    int getY() const;
    const std::string& getName() const;
    
    void moveRandomly(int mapWidth, int mapHeight);
    double distanceTo(const NPC& other) const;
    bool isInKillRange(const NPC& other) const;
    
    bool isAlive;
};

using NPCPtr = std::shared_ptr<NPC>;

#endif