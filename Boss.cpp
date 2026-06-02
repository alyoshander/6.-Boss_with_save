#include "Boss.h"
#include <iostream>

Boss::Boss() 
    : Monster("👑 Тёмный Властелин 👑", 200, 25, 500, 500), 
      phase(1), specialCooldown(0) {}

void Boss::attack(Player& player) {
    if (specialCooldown <= 0 && (rand() % 100) < 30) {
        // Специальная атака
        std::cout << "🔮 " << name << " колдует огненный шар! 🔥\n";
        int damage = strength * 2 + (rand() % 20);
        player.takeDamage(damage);
        specialCooldown = 3;
    } else {
        // Обычная атака
        int damage = strength + (rand() % 15);
        player.takeDamage(damage);
        std::cout << "⚔️ " << name << " атакует тёмным мечом! " << damage << " урона\n";
    }
    
    if (specialCooldown > 0) specialCooldown--;
}

void Boss::takeDamage(int damage) {
    health -= damage;
    if (health < 0) health = 0;
    std::cout << "💥 " << damage << " урона по боссу! 💥\n";
    
    // Проверка смены фазы
    if (phase == 1 && health < maxHealth / 2) {
        phase = 2;
        phaseTransition();
    }
}

void Boss::phaseTransition() {
    std::cout << "\n⚡⚡⚡ " << name << " впадает в ярость! ⚡⚡⚡\n";
    strength += 10;
    std::cout << "⚠️ Сила босса увеличилась до " << strength << "!\n";
}

void Boss::onDeath(Player& player) {
    std::cout << "\n🏆🏆🏆 ПОБЕДА НАД ТЁМНЫМ ВЛАСТЕЛИНОМ! 🏆🏆🏆\n";
    player.addExperience(expReward * 2);  // Бонусный опыт
    player.addGold(goldReward * 2);
    std::cout << "🎉 Вы спасли королевство! 🎉\n";
}

void Boss::printStatus() const {
    std::cout << "👾 " << name << " [Фаза " << phase << "] ";
    std::cout << "❤️ " << health << "/" << maxHealth << " ⚔️ " << strength << "\n";
}