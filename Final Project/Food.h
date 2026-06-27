#ifndef Food_h 
#define Food_h

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include "Grid.h"

class Food {
private:
    float position[2];
    sf::Texture foodTexture;
    sf::Sprite foodSprite;
    bool spriteReady;

public:
    Food() : foodSprite(foodTexture), spriteReady(false) {
        position[0] = 0;
        position[1] = 0;
        spriteReady = foodTexture.loadFromFile("Textures/snake_food.png");
        foodSprite.setTexture(foodTexture);
    }

    void spawn(Grid& grid) {
        position[0] = (playableLeftColumns + rand() % (playableRightColumns - playableLeftColumns)) * grid.boxWidth;
        position[1] = (playableTopRows + rand() % (playableBottomRows - playableTopRows)) * grid.boxHeight;
    }

    void draw(sf::RenderWindow& window) {
        sf::CircleShape beacon(15.0f);
        beacon.setFillColor(sf::Color(255, 221, 92, 52));
        beacon.setOutlineColor(sf::Color(255, 221, 92, 110));
        beacon.setOutlineThickness(2.0f);
        beacon.setPosition({ position[0] + 1.0f, position[1] + 1.0f });
        window.draw(beacon);

        if (spriteReady) {
            foodSprite.setPosition({ position[0], position[1] });
            window.draw(foodSprite);
            sf::CircleShape dot(4.0f);
            dot.setFillColor(sf::Color(255, 245, 190));
            dot.setPosition({ position[0] + 10.0f, position[1] + 10.0f });
            window.draw(dot);
            return;
        }

        sf::CircleShape glow(boxPixelsX * 0.55f);
        glow.setFillColor(sf::Color(255, 64, 88, 80));
        glow.setPosition({ position[0] - 2.0f, position[1] - 2.0f });
        window.draw(glow);

        sf::CircleShape food(boxPixelsX * 0.42f);
        food.setFillColor(sf::Color(238, 48, 75));
        food.setOutlineColor(sf::Color(255, 207, 99));
        food.setOutlineThickness(3.0f);
        food.setPosition({ position[0] + 2.0f, position[1] + 2.0f });
        window.draw(food);
    }

    float* getPosition() {
        return position;
    }
};

#endif
