#ifndef Category_H
#define Category_H
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

class Category {
private:
    string wordbank[30] = {
        "apple", "banana", "grape", "orange", "pineapple",
        "strawberry", "blueberry", "raspberry", "kiwi", "watermelon",
        "peach", "plum", "cherry", "apricot", "pear",
        "lemon", "lime", "coconut", "melon", "mango",
        "blackberry", "pomegranate", "fig", "avocado", "passionfruit",
        "nectarine", "tangerine", "grapefruit", "cantaloupe", "dragonfruit"
    };


public:
    string getRandomWord() {
        int index = rand() % 30;
        return wordbank[index];
    }
};
#endif