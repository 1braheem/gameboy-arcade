#ifndef Gameboy_H
#define Gameboy_H


#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <ctime>
#include <string>
#include "SnakeGame.h"
#include "SnakeSegment.h"
#include "Food.h"
#include "Grid.h"
#include "Game.h"
#include "LeaderBoard.h"
#include "Player.h"
#include "Menu.h"

class GameBoy {
public:
    Player player;
    Leaderboard leaderboard;
    Menu menu;
    void start() {
        menu.run();

    }
};

#endif