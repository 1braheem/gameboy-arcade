#ifndef LeaderBoaed_H
#define LeaderBoaed_H

#include <iostream>
#include <ctime>
#include <fstream>
#include <sstream>
#include<string>
#include "Player.h"
#include"achievements.h"

using namespace std;

class Leaderboard {
private:
    string pname;
    int scoreP;
    Player highScores[10];
    string rank;

public:
    Leaderboard() {
        scoreP = 0;
    }

    void setname(string newname) {
        pname = newname;
    }

    void setScore(int newScore) {
        scoreP = newScore;
    }

    void updateHighScore() {
        ifstream inputFile("highscore.txt");
        int index = 0;
        string playerName;
        int playerScoreValue;
        string playerRank;

        if (inputFile) {
            string line;
            while (getline(inputFile, line) && index < 10) {
                istringstream row(line);
                if (!(row >> playerName >> playerScoreValue)) {
                    continue;
                }
                if (!(row >> playerRank)) {
                    Achievements fallback;
                    playerRank = fallback.categorizeAchievement(playerScoreValue);
                }
                highScores[index++] = Player(playerName, playerScoreValue, playerRank);
            }
            inputFile.close();
        }
        Achievements obj;
        rank = obj.categorizeAchievement(scoreP);
        if (index < 10) {
            highScores[index] = Player(pname, scoreP,rank);
            ++index;
        }
        else {
            for (int i = 0; i < 10; ++i) {
                if (highScores[i].score < scoreP) {
                    highScores[i] = Player(pname, scoreP,rank);
                    break;
                }
            }
        }
        for (int i = 0; i < index - 1; ++i) {
            for (int j = i + 1; j < index; ++j) {
                if (highScores[i].score < highScores[j].score) {
                    Player temp = highScores[i];
                    highScores[i] = highScores[j];
                    highScores[j] = temp;
                }
            }
        }
        ofstream myfile("highscore.txt", ios::out | ios::trunc);
        for (int i = 0; i < index; ++i) {
            myfile << highScores[i].name << " " << highScores[i].score << " " << highScores[i].rank << "\n";
        }
        myfile.close();
    }
};

#endif
