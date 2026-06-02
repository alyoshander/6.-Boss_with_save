#include "Item.h"
#include "Player.h"
#include <iostream>

void HealthPotion::use(Player* player) {
    player->heal(30);
    std::cout << "💚 Вы выпили зелье здоровья! +30 HP\n";
}

void StrengthPotion::use(Player* player) {
    player->addStrength(5);
    std::cout << "⚔️ Вы выпили зелье силы! +5 к силе\n";
}