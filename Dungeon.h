#ifndef DUNGEON_H
#define DUNGEON_H

#include "Monster.h"
#include <vector>
#include <memory>

class Dungeon {
private:
    std::vector<std::unique_ptr<Monster>> monsters;
    int currentRoom;
    int totalRooms;
    
public:
    Dungeon(int rooms = 5);
    
    Monster* getCurrentMonster();
    void nextRoom();
    bool isComplete() const;
    void printStatus() const;
    int getCurrentRoom() const { return currentRoom + 1; }
    int getTotalRooms() const { return totalRooms; }
};

#endif