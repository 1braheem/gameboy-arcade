#ifndef WordleGame_H
#define WordleGame_H
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <optional>
#include "Grid.h"
#include "WordDictionary.h"
#include "Keyboard.h"
#include "Letter.h"
#include "Game.h"
using namespace std;

class WordleGame : public Game {
private:
    WordDictionary dictionary;
    Keyboard keyboard;
    Letter letter;
    string correctWord;
    sf::RenderWindow& window;
    int currentRow;
    int currentCol;
    bool gameOver;
    bool isPaused;
    bool wasPressed;
    sf::Clock gameClock;
    sf::Time elapsedBeforePause;
    sf::Time timeLimit;
        sf::Music bgMusic;
    int totalScore;
    sf::Font font;

    void drawAestheticBackdrop() {
        for (int y = 0; y < resolutionY; y += 6) {
            float t = static_cast<float>(y) / static_cast<float>(resolutionY);
            sf::Color top(22, 20, 58);
            sf::Color mid(78, 57, 151);
            sf::Color bottom(255, 171, 199);
            sf::Color a = t < 0.55f ? top : mid;
            sf::Color b = t < 0.55f ? mid : bottom;
            float local = t < 0.55f ? t / 0.55f : (t - 0.55f) / 0.45f;
            sf::Color c(
                static_cast<unsigned char>(a.r + (b.r - a.r) * local),
                static_cast<unsigned char>(a.g + (b.g - a.g) * local),
                static_cast<unsigned char>(a.b + (b.b - a.b) * local)
            );
            sf::RectangleShape stripe(sf::Vector2f(static_cast<float>(resolutionX), 6.0f));
            stripe.setPosition({ 0.0f, static_cast<float>(y) });
            stripe.setFillColor(c);
            window.draw(stripe);
        }

        sf::CircleShape sun(82.0f);
        sun.setPosition({ 705.0f, 110.0f });
        sun.setFillColor(sf::Color(255, 224, 130, 210));
        window.draw(sun);

        for (int i = 0; i < 28; ++i) {
            sf::CircleShape star(2.0f + (i % 2));
            star.setPosition({ static_cast<float>((i * 89) % 880 + 40), static_cast<float>((i * 61) % 360 + 40) });
            star.setFillColor(sf::Color(255, 244, 214, 140));
            window.draw(star);
        }
    }

public:
    WordleGame(sf::RenderWindow& win)
        : Game("Wordle"),
        correctWord(dictionary.getRandomWord()),
        window(win),
        currentRow(0), currentCol(0), gameOver(false), isPaused(false), wasPressed(false),
        timeLimit(sf::seconds(120)), totalScore(0) {
        if (gameDifficulty == "Easy") {
            timeLimit = sf::seconds(180);
        }
        else if (gameDifficulty == "Hard") {
            timeLimit = sf::seconds(75);
        }


        bgMusic.openFromFile("Music/wordle.mp3");
        bgMusic.play();
        bgMusic.setVolume(32);

        if (!font.openFromFile("Fonts/G_ari_bd.TTF")) {
            font.openFromFile("Fonts/arial.ttf");
        }
        window.setView(sf::View(sf::FloatRect({ 0.0f, 0.0f }, { static_cast<float>(resolutionX), static_cast<float>(resolutionY) })));
    }

    void startGame() override {
        totalScore = 0;
        if (gameDifficulty == "Easy") {
            timeLimit = sf::seconds(180);
        }
        else if (gameDifficulty == "Hard") {
            timeLimit = sf::seconds(75);
        }
        else {
            timeLimit = sf::seconds(120);
        }
        gameClock.restart();
        elapsedBeforePause = sf::Time::Zero;
        playNewRound();
        endGame();
    }

    void playNewRound() {
        correctWord = dictionary.getRandomWord();
        currentRow = 0;
        currentCol = 0;
        gameOver = false;
        keyboard.clear();
        letter.clearAllInput();
        letter.clearAllBoxes();
        render();
    }

    void endGame() override {
        cout << "Game Over! Final score: " << totalScore << endl;
        bgMusic.stop();
    }

    void handleGameOver(const string& cw, bool won = false) {
        bgMusic.stop();
        sf::Music loseMusic;

        sf::RectangleShape panel(sf::Vector2f(620, 300));
        panel.setPosition({ 170, 300 });
        panel.setFillColor(sf::Color(24, 22, 61, 235));
        panel.setOutlineColor(won ? sf::Color(109, 220, 255) : sf::Color(255, 126, 182));
        panel.setOutlineThickness(5.0f);

        sf::Text text(font);
        text.setFont(font);
        text.setString((won ? "You Won!\nThe Word Was: " : "You Lose!\nThe Correct Word Was: ") + cw);
        loseMusic.openFromFile(won ? "Music/win.ogg" : "Music/lose.ogg");

        loseMusic.play();
        loseMusic.setVolume(55);

        text.setCharacterSize(34);
        text.setFillColor(sf::Color(245, 240, 255));
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
        text.setPosition({ 480, 450 });

        sf::Text hint(font);
        hint.setString("Returning to menu...");
        hint.setCharacterSize(22);
        hint.setFillColor(sf::Color(218, 231, 255));
        sf::FloatRect hintBounds = hint.getLocalBounds();
        hint.setOrigin({ hintBounds.position.x + hintBounds.size.x / 2.0f, hintBounds.position.y + hintBounds.size.y / 2.0f });
        hint.setPosition({ 480, 585 });

        sf::Clock returnClock;
        float holdSeconds = loseMusic.getDuration().asSeconds();
        if (holdSeconds < 5.0f) {
            holdSeconds = 5.0f;
        }
        if (holdSeconds > 9.0f) {
            holdSeconds = 9.0f;
        }

        while (window.isOpen()) {
            if (returnClock.getElapsedTime().asSeconds() > holdSeconds && loseMusic.getStatus() != sf::SoundSource::Status::Playing) {
                loseMusic.stop();
                return;
            }

            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                    return;
                }
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        loseMusic.stop();
                        return;
                    }
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        loseMusic.stop();
                        return;
                    }
                }
            }

            window.clear(sf::Color(22, 20, 58));
            drawAestheticBackdrop();
            window.draw(panel);
            window.draw(text);
            window.draw(hint);
            window.display();
        }
    }

    void render() override {
        sf::Text timerText(font);
        timerText.setFont(font);
        timerText.setCharacterSize(24);
        timerText.setFillColor(sf::Color(245, 240, 255));
        timerText.setPosition({ 80, 86 });

        sf::Text scoreText(font);
        scoreText.setFont(font);
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(sf::Color(245, 240, 255));
        scoreText.setPosition({ 740, 86 });

        sf::Text pausedText(font);
        pausedText.setFont(font);
        pausedText.setCharacterSize(50);
        pausedText.setStyle(sf::Text::Bold);
        pausedText.setFillColor(sf::Color(214, 70, 118));
        pausedText.setString("PAUSED");
        sf::FloatRect pausedBounds = pausedText.getLocalBounds();
        pausedText.setOrigin({ pausedBounds.position.x + pausedBounds.size.x / 2.0f, pausedBounds.position.y + pausedBounds.size.y / 2.0f });
        pausedText.setPosition({ 480, 575 });

        sf::Text titleText(font);
        titleText.setFont(font);
        titleText.setString("WORDLE");
        titleText.setCharacterSize(48);
        titleText.setStyle(sf::Text::Bold);
        titleText.setFillColor(sf::Color(255, 224, 130));
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setOrigin({ titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f });
        titleText.setPosition({ 480, 82 });

        sf::Text hintText(font);
        hintText.setFont(font);
        hintText.setString("Enter submits  |  Backspace deletes  |  Space pauses");
        hintText.setCharacterSize(20);
        hintText.setFillColor(sf::Color(218, 231, 255));
        sf::FloatRect hintBounds = hintText.getLocalBounds();
        hintText.setOrigin({ hintBounds.position.x + hintBounds.size.x / 2.0f, hintBounds.position.y + hintBounds.size.y / 2.0f });
        hintText.setPosition({ 480, 580 });

        while (window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                    gameOver = true;
                    return;
                }

                if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>()) {
                    if (keyReleased->code == sf::Keyboard::Key::Space) {
                    wasPressed = false;
                    }
                }

                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Space && !wasPressed) {
                        wasPressed = true;
                        if (!isPaused) {
                            elapsedBeforePause += gameClock.getElapsedTime();
                            isPaused = true;
                        }
                        else {
                            gameClock.restart();
                            isPaused = false;
                        }
                    }

                    if (!gameOver && !isPaused) {
                    if (keyPressed->code >= sf::Keyboard::Key::A && keyPressed->code <= sf::Keyboard::Key::Z) {
                        if (currentCol < 5) {
                            char key = static_cast<char>('A' + static_cast<int>(keyPressed->code));
                            key = std::tolower(key);

                            letter.setInput(currentRow, currentCol, std::string(1, key));
                            currentCol++;
                        }
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::Backspace) {
                        if (currentCol > 0) {
                            currentCol--;
                            letter.clearInput(currentRow, currentCol);
                        }
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        if (currentCol == 5) {
                            string guess = letter.getRowInput(currentRow);
                            if (dictionary.isValidWord(guess)) {
                                keyboard.updateFromGuess(guess, correctWord);
                                if (guess == correctWord) {
                                    letter.setRowResult(currentRow, correctWord, true);
                                    totalScore += 10;
                                    cout << "Correct! Total Score: " << totalScore << endl;
                                    gameOver = true;
                                    handleGameOver(correctWord, true);
                                    return;
                                }
                                else {
                                    letter.setRowResult(currentRow, correctWord, false);
                                    currentRow++;
                                    currentCol = 0;

                                    if (currentRow == 5) {
                                        gameOver = true;
                                        handleGameOver(correctWord);
                                        return;
                                    }
                                }
                            }
                            else {
                                cout << "Invalid word! Try again." << endl;
                            }
                        }
                    }
                    }
                }
            }

            sf::Time elapsedTime = elapsedBeforePause + (isPaused ? sf::Time::Zero : gameClock.getElapsedTime());
            if (elapsedTime >= timeLimit) {
                cout << "Time's up!" << endl;
                gameOver = true;
                handleGameOver(correctWord);
                return;
            }

            int remainingTime = static_cast<int>(timeLimit.asSeconds() - elapsedTime.asSeconds());
            timerText.setString("Time left: " + std::to_string(remainingTime) + "s");

            scoreText.setString("Score: " + std::to_string(totalScore));

            window.clear(sf::Color(22, 20, 58));
            drawAestheticBackdrop();

            sf::RectangleShape screen(sf::Vector2f(820, 820));
            screen.setPosition({ 70, 70 });
            screen.setFillColor(sf::Color(24, 22, 61, 225));
            screen.setOutlineColor(sf::Color(109, 220, 255));
            screen.setOutlineThickness(4.0f);
            window.draw(screen);

            window.draw(titleText);

            letter.drawBoxes(window, font, correctWord, currentRow, currentCol);
            keyboard.drawKeyboard(window, font);

            window.draw(timerText);
            window.draw(scoreText);
            window.draw(hintText);

            if (isPaused) {
                sf::RectangleShape overlay(sf::Vector2f(820, 820));
                overlay.setPosition({ 70, 70 });
                overlay.setFillColor(sf::Color(0, 0, 0, 120));
                window.draw(overlay);
                window.draw(pausedText);
            }

            window.display();
        }
    }
};
#endif
