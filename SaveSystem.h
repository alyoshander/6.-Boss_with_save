#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include "Player.h"
#include <string>

class SaveSystem {
public:
    static bool saveGame(const Player& player, const std::string& filename = "savegame.txt");
    static bool loadGame(Player& player, const std::string& filename = "savegame.txt");
    static bool saveExists(const std::string& filename = "savegame.txt");
};

#endif