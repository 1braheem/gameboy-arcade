#ifndef Achievements_H
#define Achievements_H

#include <string>

using namespace std;

class Achievements {
public:
    // Method to categorize achievements based on score
    string categorizeAchievement(int score) {
        if (score > 100) {
            return "Professional";
        }
        else if (score > 50) {
            return "Amateur";
        }
        else if (score > 20) {
            return "Beginner";
        }
        return "Rookie";
    }
};

#endif
