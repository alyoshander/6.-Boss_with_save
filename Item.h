#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
public:
    std::string name;
    std::string description;
    int value;
    
    Item(const std::string& n, const std::string& desc, int v)
        : name(n), description(desc), value(v) {}
    
    virtual ~Item() = default;
    virtual void use(class Player* player) = 0;
};

class HealthPotion : public Item {
public:
    HealthPotion() : Item("Зелье здоровья", "Восстанавливает 30 HP", 50) {}
    void use(Player* player) override;
};

class StrengthPotion : public Item {
public:
    StrengthPotion() : Item("Зелье силы", "Увеличивает силу на 5", 80) {}
    void use(Player* player) override;
};

#endif