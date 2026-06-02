#include "Player.h"
#include <iostream>

Player::Player(const std::string& n) 
    : name(n), level(1), experience(0), maxHealth(100), 
      health(100), strength(15), gold(100), inventory(10) {}

void Player::levelUp() {
    level++;
    maxHealth += 20;
    health = maxHealth;
    strength += 5;
    std::cout << "🎉 УРОВЕНЬ " << level << "! 🎉\n";
    std::cout << "❤️ Макс. здоровье: " << maxHealth << "\n";
    std::cout << "⚔️ Сила: " << strength << "\n";
}

void Player::addExperience(int exp) {
    experience += exp;
    std::cout << "✨ Получено " << exp << " опыта! ✨\n";
    
    while (experience >= expToNextLevel()) {
        experience -= expToNextLevel();
        levelUp();
    }
}

void Player::takeDamage(int damage) {
    health -= damage;
    if (health < 0) health = 0;
    std::cout << "💔 Получено " << damage << " урона! ❤️ " << health << "/" << maxHealth << "\n";
}

void Player::heal(int amount) {
    health += amount;
    if (health > maxHealth) health = maxHealth;
}

void Player::addStrength(int amount) {
    strength += amount;
}

void Player::printStats() const {
    std::cout << "\n══ " << name << " ══\n";
    std::cout << "🎚️ Уровень: " << level << "  ✨ Опыт: " << experience << "/" << expToNextLevel() << "\n";
    std::cout << "❤️ Здоровье: " << health << "/" << maxHealth << "\n";
    std::cout << "⚔️ Сила: " << strength << "\n";
    std::cout << "💰 Золото: " << gold << "\n";
}