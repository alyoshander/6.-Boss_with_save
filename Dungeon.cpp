#include "Dungeon.h"
#include "Boss.h"
#include <random>

Dungeon::Dungeon(int rooms) : currentRoom(0), totalRooms(rooms) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> monsterType(0, 2);
    
    for (int i = 0; i < rooms - 1; ++i) {
        switch (monsterType(gen)) {
            case 0: monsters.push_back(std::make_unique<Goblin>()); break;
            case 1: monsters.push_back(std::make_unique<Orc>()); break;
            case 2: monsters.push_back(std::make_unique<Troll>()); break;
        }
    }
    // Последняя комната — босс
    monsters.push_back(std::make_unique<Boss>());
}

Monster* Dungeon::getCurrentMonster() {
    if (currentRoom < static_cast<int>(monsters.size())) {
        return monsters[currentRoom].get();
    }
    return nullptr;
}

void Dungeon::nextRoom() {
    if (currentRoom < static_cast<int>(monsters.size())) {
        currentRoom++;
    }
}

bool Dungeon::isComplete() const {
    return currentRoom >= static_cast<int>(monsters.size());
}

void Dungeon::printStatus() const {
    std::cout << "📊 Комната " << currentRoom + 1 << " из " << totalRooms << "\n";
}