#include "Monster.h"
#include "Player.h"
#include <iostream>

void Goblin::attack(Player& player) {
    int damage = strength + (rand() % 8);
    player.takeDamage(damage);
    std::cout << "🗡️ " << name << " колет кинжалом! " << damage << " урона\n";
}

void Orc::attack(Player& player) {
    int damage = strength + (rand() % 12);
    player.takeDamage(damage);
    std::cout << "🪓 " << name << " рубит топором! " << damage << " урона\n";
}

void Troll::attack(Player& player) {
    int damage = strength + (rand() % 15);
    player.takeDamage(damage);
    std::cout << "👊 " << name << " наносит сокрушительный удар! " << damage << " урона\n";
}