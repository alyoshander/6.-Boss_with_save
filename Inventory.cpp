#include "Inventory.h"
#include "Player.h"
#include <iostream>

bool Inventory::addItem(std::unique_ptr<Item> item) {
    if (static_cast<int>(items.size()) >= maxSize) {
        std::cout << "❌ Инвентарь полон!\n";
        return false;
    }
    items.push_back(std::move(item));
    std::cout << "📦 Предмет добавлен в инвентарь\n";
    return true;
}

void Inventory::removeItem(int index) {
    if (index >= 0 && index < static_cast<int>(items.size())) {
        items.erase(items.begin() + index);
    }
}

void Inventory::useItem(int index, Player* player) {
    if (index >= 0 && index < static_cast<int>(items.size())) {
        items[index]->use(player);
        removeItem(index);
    }
}

void Inventory::print() const {
    if (items.empty()) {
        std::cout << "  (пусто)\n";
        return;
    }
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << "  " << i << ". " << items[i]->name << " - " << items[i]->description << "\n";
    }
}