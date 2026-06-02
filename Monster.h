#ifndef MONSTER_H
#define MONSTER_H

#include <string>
#include <iostream>
#include "Player.h"

class Monster {
protected:
    std::string name;
    int health;
    int maxHealth;
    int strength;
    int expReward;
    int goldReward;
    
public:
    Monster(const std::string& n, int hp, int str, int exp, int gold)
        : name(n), health(hp), maxHealth(hp), strength(str), expReward(exp), goldReward(gold) {}
    
    virtual ~Monster() = default;
    
    virtual void attack(Player& player) {
        int damage = strength + (rand() % 10);
        player.takeDamage(damage);
        std::cout << "👊 " << name << " атакует! " << damage << " урона\n";
    }
    
    virtual void takeDamage(int damage) {
        health -= damage;
        if (health < 0) health = 0;
    }
    
    virtual void onDeath(Player& player) {
        std::cout << "💀 " << name << " повержен! 💀\n";
        player.addExperience(expReward);
        player.addGold(goldReward);
        std::cout << "💰 Найдено " << goldReward << " золота!\n";
    }
    
    void printStatus() const {
        std::cout << name << " ❤️ " << health << "/" << maxHealth << " ⚔️ " << strength << "\n";
    }
    
    bool isAlive() const { return health > 0; }
    std::string getName() const { return name; }
};

class Goblin : public Monster {
public:
    Goblin() : Monster("Гоблин", 40, 12, 50, 30) {}
    void attack(Player& player) override;
};

class Orc : public Monster {
public:
    Orc() : Monster("Орк", 70, 18, 100, 60) {}
    void attack(Player& player) override;
};

class Troll : public Monster {
public:
    Troll() : Monster("Тролль", 100, 22, 150, 90) {}
    void attack(Player& player) override;
};

#endif