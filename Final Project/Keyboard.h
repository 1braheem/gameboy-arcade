#ifndef Keyboard_H
#define Keyboard_H
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <cstdlib>
#include <array>
#include <cctype>
#include "Grid.h"
#include "WordDictionary.h"

using namespace std;

class Keyboard {
private:
    const string rows[3] = { "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM" };
    // 0 = unused, 1 = absent, 2 = present, 3 = correct position.
    std::array<int, 26> letterState{};

public:
    void clear() {
        letterState.fill(0);
    }

    void updateFromGuess(const string& guess, const string& correctWord) {
        for (std::size_t i = 0; i < guess.size() && i < correctWord.size(); ++i) {
            char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(guess[i])));
            if (lower < 'a' || lower > 'z') {
                continue;
            }

            int newState = 1;
            if (lower == correctWord[i]) {
                newState = 3;
            }
            else if (correctWord.find(lower) != string::npos) {
                newState = 2;
            }

            int& state = letterState[lower - 'a'];
            if (newState > state) {
                state = newState;
            }
        }
    }

    void drawKeyboard(sf::RenderWindow& window, sf::Font& font) {
        const float keyWidth = 58.0f;
        const float keyHeight = 46.0f;
        const float gap = 9.0f;
        const float startY = 640.0f;

        for (int i = 0; i < 3; i++) {
            int keys;
            float rowWidth;

            if (i == 0) {
                keys = 10;
            }
            else if (i == 1) {
                keys = 9;
            }
            else {
                keys = 7;
            }
            rowWidth = keys * keyWidth + (keys - 1) * gap;
            float startX = (resolutionX - rowWidth) / 2.0f;

            for (int j = 0; j < keys; j++) {
                float x = startX + j * (keyWidth + gap);
                float y = startY + i * (keyHeight + 13.0f);
                int state = letterState[rows[i][j] - 'A'];

                sf::RectangleShape key(sf::Vector2f(keyWidth, keyHeight));
                key.setPosition({ x, y });
                if (state == 3) {
                    key.setFillColor(sf::Color(91, 166, 89));
                }
                else if (state == 2) {
                    key.setFillColor(sf::Color(204, 166, 72));
                }
                else if (state == 1) {
                    key.setFillColor(sf::Color(75, 72, 99));
                }
                else {
                    key.setFillColor(sf::Color(222, 229, 210));
                }
                key.setOutlineColor(sf::Color(36, 44, 40));
                key.setOutlineThickness(2.0f);
                window.draw(key);

                sf::Text keyText(font);
                keyText.setFont(font);
                keyText.setString(string(1, rows[i][j]));
                keyText.setCharacterSize(25);
                keyText.setStyle(sf::Text::Bold);
                keyText.setFillColor(state == 1 ? sf::Color(218, 211, 232) : sf::Color(31, 40, 36));
                sf::FloatRect bounds = keyText.getLocalBounds();
                keyText.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
                keyText.setPosition({ x + keyWidth / 2.0f, y + keyHeight / 2.0f });
                window.draw(keyText);

                if (state == 1) {
                    const float lineLength = 48.0f;
                    sf::RectangleShape slash(sf::Vector2f(lineLength, 4.0f));
                    slash.setOrigin({ lineLength / 2.0f, 2.0f });
                    slash.setPosition({ x + keyWidth / 2.0f, y + keyHeight / 2.0f });
                    slash.setFillColor(sf::Color(255, 102, 151));
                    slash.setRotation(sf::degrees(38.0f));
                    window.draw(slash);
                    slash.setRotation(sf::degrees(-38.0f));
                    window.draw(slash);
                }
            }
        }
    }
};
#endif
