#include "SaveSystem.h"
#include <fstream>
#include <iostream>

bool SaveSystem::saveGame(const Player& player, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "❌ Не удалось сохранить игру!\n";
        return false;
    }
    
    file << player.getName() << "\n";
    file << player.getLevel() << "\n";
    file << player.getExperience() << "\n";
    file << player.getHealth() << "\n";
    file << player.getMaxHealth() << "\n";
    file << player.getStrength() << "\n";
    file << player.getGold() << "\n";
    
    file.close();
    std::cout << "💾 Игра сохранена!\n";
    return true;
}

bool SaveSystem::loadGame(Player& player, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    std::string name;
    int level, exp, health, maxHealth, strength, gold;
    
    file >> name >> level >> exp >> health >> maxHealth >> strength >> gold;
    
    // Восстанавливаем игрока (упрощённо)
    player = Player(name);
    // Нужно добавить методы setLevel и т.д., или пересоздать
    // Для простоты используем addExperience
    for (int i = 1; i < level; ++i) player.addExperience(100 + i * 50);
    
    file.close();
    return true;
}

bool SaveSystem::saveExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}