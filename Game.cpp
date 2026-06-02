#include "Game.h"
#include "SaveSystem.h"
#include <iostream>
#include <limits>

Game::Game() : running(true), totalTurns(0) {}

void Game::battle(Monster* monster) {
    int battleTurns = 0;
    std::cout << "\n⚔️⚔️⚔️ НАЧАЛО БИТВЫ ⚔️⚔️⚔️\n";
    
    while (player.isAlive() && monster->isAlive()) {
        battleTurns++;
        totalTurns++;
        
        std::cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "📊 БОЕВОЙ ХОД #" << battleTurns;
        std::cout << "  |  ВСЕГО ХОДОВ: " << totalTurns << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        
        monster->printStatus();
        player.printStats();
             
        std::cout << "\nВыберите действие:\n";
        std::cout << "1. ⚔️ Атаковать\n";
        std::cout << "2. 🧪 Использовать предмет\n";
        std::cout << "3. 🏃 Сбежать\n";
        std::cout << "> ";
        
        int choice;
        std::cin >> choice;
        
        if (choice == 1) {
            // Атака игрока
            int damage = player.getStrength() + (rand() % 15);
            monster->takeDamage(damage);
            std::cout << "⚡ Вы нанесли " << damage << " урона!\n";
            
            if (!monster->isAlive()) break;
            
            // Атака монстра
            monster->attack(player);
        } else if (choice == 2) {
            player.getInventory().print();
            std::cout << "Какой предмет использовать? (номер или -1 для отмены): ";
            int idx;
            std::cin >> idx;
            if (idx >= 0 && idx < player.getInventory().getSize()) {
                player.getInventory().useItem(idx, &player);
            }
        } else if (choice == 3) {
            // Шанс побега
            if (rand() % 100 < 50) {
                std::cout << "🏃 Вы сбежали!\n";
                return;
            } else {
                std::cout << "😫 Побег не удался!\n";
                monster->attack(player);
            }
        }
    }
    
    if (!monster->isAlive()) {
        monster->onDeath(player);
        dungeon->nextRoom();
    } else if (!player.isAlive()) {
        gameOver();
    }
}

void Game::shop() {
    std::cout << "\n🏪 ДОБРО ПОЖАЛОВАТЬ В ЛАВКУ 🏪\n";
    std::cout << "💰 У вас " << player.getGold() << " золота\n\n";
    
    bool shopping = true;
    while (shopping) {
        std::cout << "Что хотите купить?\n";
        std::cout << "1. 🧪 Зелье здоровья - 50 золота\n";
        std::cout << "2. ⚔️ Зелье силы - 80 золота\n";
        std::cout << "3. 💚 Полное лечение - 100 золота\n";
        std::cout << "4. ❌ Выход\n";
        std::cout << "> ";
        
        int choice;
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                if (player.getGold() >= 50) {
                    player.spendGold(50);
                    player.getInventory().addItem(std::make_unique<HealthPotion>());
                } else {
                    std::cout << "❌ Недостаточно золота!\n";
                }
                break;
            case 2:
                if (player.getGold() >= 80) {
                    player.spendGold(80);
                    player.getInventory().addItem(std::make_unique<StrengthPotion>());
                } else {
                    std::cout << "❌ Недостаточно золота!\n";
                }
                break;
            case 3:
                if (player.getGold() >= 100) {
                    player.spendGold(100);
                    player.heal(player.getMaxHealth());
                    std::cout << "❤️ Вы полностью восстановили здоровье!\n";
                } else {
                    std::cout << "❌ Недостаточно золота!\n";
                }
                break;
            case 4:
                shopping = false;
                break;
        }
    }
}

void Game::victory() {
    std::cout << "\n🎉🎉🎉 ВЫ ПРОШЛИ ИГРУ! 🎉🎉🎉\n";
    std::cout << "Тёмный Властелин повержен, королевство спасено!\n";
    std::cout << "\n📊 СТАТИСТИКА ПРОХОЖДЕНИЯ:\n";
    std::cout << "   🎚️ Итоговый уровень: " << player.getLevel() << "\n";
    std::cout << "   ✨ Заработано опыта: " << player.getExperience() << "\n";
    std::cout << "   💰 Собрано золота: " << player.getGold() << "\n";
    std::cout << "   📋 Всего совершено ходов: " << totalTurns << "\n";
    player.printStats();
    running = false;
}

void Game::gameOver() {
    std::cout << "\n💀💀💀 ИГРА ОКОНЧЕНА 💀💀💀\n";
    std::cout << "Ваш герой пал в бою...\n";
    std::cout << "Вы достигли " << player.getLevel() << " уровня\n";
    std::cout << "Заработано " << player.getExperience() << " опыта\n";
    std::cout << "Собрано " << player.getGold() << " золота\n";
    running = false;
}

void Game::save() {
    SaveSystem::saveGame(player);
}

void Game::load() {
    if (SaveSystem::loadGame(player)) {
        std::cout << "📀 Игра загружена!\n";
    } else {
        std::cout << "❌ Нет сохранённой игры\n";
    }
}

void Game::start() {
    dungeon = std::make_unique<Dungeon>(6);  // 5 обычных комнат + босс
    
    std::cout << "\n🏰 ДОБРО ПОЖАЛОВАТЬ В ПОДЗЕМЕЛЬЕ 🏰\n";
    std::cout << "Вас ждёт " << dungeon->getTotalRooms() << " комнат испытаний\n";
    std::cout << "В конце вас ждёт Тёмный Властелин!\n";
    
    while (running && player.isAlive() && !dungeon->isComplete()) {
        dungeon->printStatus();
        
        // Магазин между битвами
        if (dungeon->getCurrentRoom() > 1) {
            std::cout << "\nХотите посетить лавку? (y/n): ";
            char choice;
            std::cin >> choice;
            if (choice == 'y' || choice == 'Y') shop();
        }
        
        Monster* monster = dungeon->getCurrentMonster();
        if (monster) {
            battle(monster);
        }
    }
    
    if (dungeon->isComplete() && player.isAlive()) {
        victory();
    }
}

void Game::mainMenu() {
    std::cout << "\n╔══════════════════════════╗\n";
    std::cout << "║     КОРПОРАТИВ    ║\n";
    std::cout << "╚══════════════════════════╝\n";
    std::cout << "1. 🆕 Новая игра\n";
    std::cout << "2. 💾 Продолжить\n";
    std::cout << "3. ❌ Выход\n";
    std::cout << "> ";
    
    int choice;
    std::cin >> choice;
    
    if (choice == 1) {
        player = Player();
        start();
    } else if (choice == 2) {
        if (SaveSystem::saveExists()) {
            load();
            start();
        } else {
            std::cout << "❌ Нет сохранений\n";
            mainMenu();
        }
    } else {
        running = false;
    }
}