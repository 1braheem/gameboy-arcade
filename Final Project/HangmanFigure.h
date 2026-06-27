#ifndef HangmanFigure_H
#define HangmanFigure_H
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include <ctime>
#include"Grid.h"
using namespace std;

const int numGuesses = 5;

class HangmanFigure {
private:
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

public:
    HangmanFigure() : backgroundSprite(backgroundTexture) {}

    void loadFigure(int remaining) {
        string textureFile;
        switch (remaining) {

        case 4:
            textureFile = "Textures/p1.jpg";
            break;
        case 3:
            textureFile = "Textures/p2.jpg";
            break;
        case 2:
            textureFile = "Textures/p3.jpg";
            break;
        case 1:
            textureFile = "Textures/p4.jpg";
            break;
        default:
            break;
        }
        backgroundTexture.loadFromFile(textureFile);
        backgroundSprite.setTexture(backgroundTexture);
        backgroundSprite.setScale({
            static_cast<float>(resolutionX) / backgroundTexture.getSize().x,
            static_cast<float>(resolutionY) / backgroundTexture.getSize().y
        });
    }

    void draw(sf::RenderWindow& window) {
        window.draw(backgroundSprite);
    }
};


#endif
