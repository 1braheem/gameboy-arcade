#ifndef Player_H
#define Player_H

#include <iostream>
#include <string>
using namespace std;

class Player {
public:
    string name;
    int score;
    string rank;
    Player() {
        name = " ";
        score = 0;
        rank = " ";
    }
    Player(string n, int s,string r) {
        name = n;
        score = s;
        rank = r;
    }
};

#endif