#ifndef PLAYER_H
#define PLAYER_H

#include "Inventory.h"
#include <string>

class Player {
private:
    std::string name;
    int level;
    int experience;
    int maxHealth;
    int health;
    int strength;
    int gold;
    Inventory inventory;
    
    int expToNextLevel() const { return 100 + level * 50; }
    
public:
    Player(const std::string& n = "Герой");
    
    void levelUp();
    void addExperience(int exp);
    void takeDamage(int damage);
    void heal(int amount);
    void addStrength(int amount);
    void addGold(int amount) { gold += amount; }
    void spendGold(int amount) { if (amount <= gold) gold -= amount; }
    
    // Геттеры
    std::string getName() const { return name; }
    int getLevel() const { return level; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getStrength() const { return strength; }
    int getGold() const { return gold; }
    int getExperience() const { return experience; }
    Inventory& getInventory() { return inventory; }
    bool isAlive() const { return health > 0; }
    
    void printStats() const;
};

#endif