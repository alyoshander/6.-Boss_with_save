#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>
#include <memory>

class Inventory {
private:
    std::vector<std::unique_ptr<Item>> items;
    int maxSize;
    
public:
    Inventory(int max = 10) : maxSize(max) {}
    
    bool addItem(std::unique_ptr<Item> item);
    void removeItem(int index);
    void useItem(int index, Player* player);
    void print() const;
    int getSize() const { return items.size(); }
    std::vector<std::unique_ptr<Item>>& getItems() { return items; }
};

#endif