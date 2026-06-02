#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Dungeon.h"
#include <memory>

class Game {
private:
    Player player;
    std::unique_ptr<Dungeon> dungeon;
    bool running;
    int totalTurns;  // Общее количество ходов в игре
    
    void battle(Monster* monster);
    void shop();
    void victory();
    void gameOver();
    
public:
    Game();
    void start();
    void mainMenu();
    void save();
    void load();
};

#endif