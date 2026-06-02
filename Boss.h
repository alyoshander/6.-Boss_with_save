#ifndef BOSS_H
#define BOSS_H

#include "Monster.h"
#include "Player.h"

class Boss : public Monster {
private:
    int phase;
    int specialCooldown;
    
public:
    Boss();
    
    void attack(Player& player) override;
    void takeDamage(int damage) override;
    void onDeath(Player& player) override;
    void printStatus() const;
    
private:
    void phaseTransition();
};

#endif