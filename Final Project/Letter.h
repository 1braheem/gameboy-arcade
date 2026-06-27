#ifndef Letter_H
#define Letter_H
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <cstdlib>
#include "Grid.h"
#include "WordDictionary.h"
#include "Keyboard.h"

using namespace std;

class Letter {
private:
    string input[5][5] = { {" "}, {" "}, {" "}, {" "}, {" "} };
    string displayWord[5][5] = { {"", "", "", "", "_"},
                                 {"", "", "", "", "_"},
                                 {"", "", "", "", "_"},
                                 {"", "", "", "", "_"},
                                 {"", "", "", "", "_"} };

public:
    void setInput(int row, int col, const string& value) {
        input[row][col] = value;
    }

    void clearInput(int row, int col) {
        input[row][col] = " ";
    }

    string getRowInput(int row) {
        string rowInput;
        for (int i = 0; i < 5; i++) {
            rowInput += input[row][i];
        }
        return rowInput;
    }

    void setRowResult(int row, const string& correctWord, bool isCorrect) {
        for (int i = 0; i < 5; i++) {
            if (input[row][i][0] == correctWord[i]) {
                displayWord[row][i] = "W";
            }
            else {
                bool found = false;
                for (int j = 0; j <5; j++) {
                    if (input[row][i][0] == correctWord[j]) {
                        found = true;
                        break;
                    }
                }
                if (found) {
                    displayWord[row][i] = "E";
                }
                else {
                    displayWord[row][i] = "L";
                }
            }
        }

    }

    void drawBoxes(sf::RenderWindow& window, sf::Font& font, const string& correctWord, int currentRow, int currentCol) {
        const float cellSize = 66.0f;
        const float gap = 12.0f;
        const float startX = (resolutionX - (5 * cellSize + 4 * gap)) / 2.0f;
        const float startY = 165.0f;

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                float x = startX + j * (cellSize + gap);
                float y = startY + i * (cellSize + gap);

                sf::Color boxColor = sf::Color(229, 235, 218);
                if (displayWord[i][j] == "W") {
                    boxColor = sf::Color(91, 166, 89);
                }
                else if (displayWord[i][j] == "L") {
                    boxColor = sf::Color(94, 102, 100);
                }
                else if (displayWord[i][j] == "E") {
                    boxColor = sf::Color(204, 166, 72);
                }

                sf::RectangleShape tile(sf::Vector2f(cellSize, cellSize));
                tile.setPosition({ x, y });
                tile.setFillColor(boxColor);
                tile.setOutlineColor(i == currentRow && j == currentCol ? sf::Color(214, 70, 118) : sf::Color(37, 44, 40));
                tile.setOutlineThickness(i == currentRow && j == currentCol ? 4.0f : 2.0f);
                window.draw(tile);

                if (!input[i][j].empty() && input[i][j] != " ") {
                    sf::Text text(font);
                    text.setFont(font);
                    text.setString(input[i][j]);
                    text.setCharacterSize(38);
                    text.setStyle(sf::Text::Bold);
                    text.setFillColor(sf::Color(28, 36, 32));
                    sf::FloatRect bounds = text.getLocalBounds();
                    text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
                    text.setPosition({ x + cellSize / 2.0f, y + cellSize / 2.0f });
                    window.draw(text);
                }
            }
        }
    }

    void clearAllInput() {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                input[i][j] = " ";
            }
        }
    }
    void clearAllBoxes() {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                displayWord[i][j] = " ";
            }
        }
    }
};

#endif
