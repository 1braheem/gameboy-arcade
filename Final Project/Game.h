#ifndef Game_H
#define Game_H

#include <iostream>
#include <string>
using namespace std;

class Game {
protected:

    int score;

public:
    Game() {
        score = 0;
    }
    Game(const string& playerName) : score(0) {}
    virtual ~Game() {}

    virtual void startGame() = 0;
    virtual void endGame() = 0;
    virtual void render() = 0;
};

#endif