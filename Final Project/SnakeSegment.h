#ifndef SnakeSegment_H
#define SnakeSegment_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include "Grid.h"

const int maxSegments = 100;

class SnakeSegment {
private:
    float segments[maxSegments][2];
    int length;
    sf::Texture bodyTextureA, bodyTextureB, headLeftTexture, headRightTexture, headUpTexture, headDownTexture;
    sf::Sprite bodySpriteA, bodySpriteB, headSprite;
    bool spritesReady;

public:
    SnakeSegment() : length(1), bodySpriteA(bodyTextureA), bodySpriteB(bodyTextureB), headSprite(headRightTexture), spritesReady(false) {
        segments[0][0] = resolutionX / 2;
        segments[0][1] = resolutionY / 2;

        spritesReady =
            bodyTextureA.loadFromFile("Textures/snake_body_a.png") &&
            bodyTextureB.loadFromFile("Textures/snake_body_b.png") &&
            headLeftTexture.loadFromFile("Textures/snake_head_left.png") &&
            headRightTexture.loadFromFile("Textures/snake_head_right.png") &&
            headUpTexture.loadFromFile("Textures/snake_head_up.png") &&
            headDownTexture.loadFromFile("Textures/snake_head_down.png");

        bodySpriteA.setTexture(bodyTextureA, true);
        bodySpriteB.setTexture(bodyTextureB, true);

        setTextureDirection("right");
        headSprite.setTexture(headRightTexture);
        headSprite.setTextureRect(sf::IntRect({ 0, 0 }, { boxPixelsX, boxPixelsY }));
    }

    void setTextureDirection(const std::string& direction) {
        if (direction == "left") {
            headSprite.setTexture(headLeftTexture);
        }
        else if (direction == "right") {
            headSprite.setTexture(headRightTexture);
        }
        else if (direction == "up") {
            headSprite.setTexture(headUpTexture);
        }
        else if (direction == "down") {
            headSprite.setTexture(headDownTexture);
        }
    }

    void grow() {
        if (length < maxSegments) {
            segments[length][0] = segments[length - 1][0];
            segments[length][1] = segments[length - 1][1];
            length++;
        }
    }

    void move(float playerSpeed, sf::Keyboard::Key& currentDirection, bool& isGameOver) {
        float newX = segments[0][0];
        float newY = segments[0][1];

        if (currentDirection == sf::Keyboard::Key::Left) {
            newX -= playerSpeed;
        }
        if (currentDirection == sf::Keyboard::Key::Right) {
            newX += playerSpeed;
        }
        if (currentDirection == sf::Keyboard::Key::Up) {
            newY -= playerSpeed;
        }
        if (currentDirection == sf::Keyboard::Key::Down) {
            newY += playerSpeed;
        }

        if (newX < playableLeftColumns * boxPixelsX || newX >= playableRightColumns * boxPixelsX || newY < playableTopRows * boxPixelsY || newY >= playableBottomRows * boxPixelsY) {
            isGameOver = true;
            return;
        }

        for (int i = 1; i < length; ++i) {
            if (segments[i][0] == newX && segments[i][1] == newY) {
                isGameOver = true;
                return;
            }
        }

        for (int i = length - 1; i > 0; --i) {
            segments[i][0] = segments[i - 1][0];
            segments[i][1] = segments[i - 1][1];
        }

        segments[0][0] = newX;
        segments[0][1] = newY;
    }

    void draw(sf::RenderWindow& window) {
        if (spritesReady) {
            headSprite.setPosition({ segments[0][0], segments[0][1] });
            window.draw(headSprite);

            for (int i = 1; i < length; ++i) {
                sf::Sprite& body = (i % 2 == 0) ? bodySpriteA : bodySpriteB;
                body.setPosition({ segments[i][0], segments[i][1] });
                window.draw(body);
            }
            return;
        }

        sf::RectangleShape head(sf::Vector2f(boxPixelsX - 4.0f, boxPixelsY - 4.0f));
        head.setPosition({ segments[0][0] + 2.0f, segments[0][1] + 2.0f });
        head.setFillColor(sf::Color(130, 255, 111));
        head.setOutlineColor(sf::Color(26, 84, 44));
        head.setOutlineThickness(2.0f);
        window.draw(head);

        sf::CircleShape eye(3.0f);
        eye.setFillColor(sf::Color(19, 31, 25));
        eye.setPosition({ segments[0][0] + 21.0f, segments[0][1] + 8.0f });
        window.draw(eye);

        for (int i = 1; i < length; ++i) {
            sf::RectangleShape body(sf::Vector2f(boxPixelsX - 5.0f, boxPixelsY - 5.0f));
            body.setPosition({ segments[i][0] + 2.5f, segments[i][1] + 2.5f });
            body.setFillColor(i % 2 == 0 ? sf::Color(75, 214, 87) : sf::Color(58, 190, 78));
            body.setOutlineColor(sf::Color(24, 75, 42));
            body.setOutlineThickness(1.5f);
            window.draw(body);
        }
    }

    float* getHeadPosition() { return segments[0]; }
};

#endif
