#ifndef Menu_H
#define Menu_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <string>
#include <fstream>
#include <vector>
#include <optional>
#include "SnakeGame.h"
#include "SnakeSegment.h"
#include "Food.h"
#include "Grid.h"
#include "Game.h"
#include "LeaderBoard.h"
#include "Player.h"
#include "HangmanFigure.h"
#include "HangmanGame.h"
#include "Category.h"
#include "Letter.h"
#include "WordleGame.h"
#include "WordDictionary.h"
#include "Keyboard.h"

class Menu {
private:
    string interface;
    string instruction;
    string currentGame;
    string difficulty;
    string pendingGame;
    string playerNameInput;

    sf::Font font;

    sf::Music bgMusic;
    sf::Music scrollMusic;

    const sf::Color shellColor = sf::Color(188, 196, 171);
    const sf::Color shellShadow = sf::Color(121, 129, 113);
    const sf::Color screenColor = sf::Color(31, 44, 38);
    const sf::Color screenGlow = sf::Color(151, 190, 89);
    const sf::Color textColor = sf::Color(236, 242, 222);
    const sf::Color mutedText = sf::Color(174, 184, 156);
    const sf::Color accent = sf::Color(214, 70, 118);
    const sf::Color accentDark = sf::Color(126, 41, 80);
    const sf::Color buttonColor = sf::Color(47, 51, 62);

    void centerText(sf::Text& text, float x, float y) {
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
        text.setPosition({ x, y });
    }

    sf::Text makeText(const string& value, unsigned int size, sf::Color color, float x, float y, bool centered = true) {
        sf::Text text(font);
        text.setFont(font);
        text.setString(value);
        text.setCharacterSize(size);
        text.setFillColor(color);
        if (centered) {
            centerText(text, x, y);
        }
        else {
            text.setPosition({ x, y });
        }
        return text;
    }

    void drawRoundedPanel(sf::RenderWindow& window, sf::Vector2f position, sf::Vector2f size, sf::Color fill, sf::Color outline, float outlineThickness = 0.0f) {
        sf::RectangleShape panel(size);
        panel.setPosition(position);
        panel.setFillColor(fill);
        panel.setOutlineColor(outline);
        panel.setOutlineThickness(outlineThickness);
        window.draw(panel);
    }

    void playScrollSound() {
        scrollMusic.stop();
        scrollMusic.play();
    }

    bool playStartCountdown(sf::RenderWindow& window) {
        sf::Music countdownMusic;
        bool soundReady = countdownMusic.openFromFile("Sound Effects/game_start_countdown.mp3");
        if (soundReady) {
            countdownMusic.setVolume(65);
            countdownMusic.play();
        }

        sf::Clock timer;
        float holdSeconds = soundReady ? countdownMusic.getDuration().asSeconds() : 2.4f;
        if (holdSeconds < 2.4f) {
            holdSeconds = 2.4f;
        }
        if (holdSeconds > 4.0f) {
            holdSeconds = 4.0f;
        }

        while (window.isOpen() && timer.getElapsedTime().asSeconds() < holdSeconds) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                    return false;
                }
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        if (soundReady) {
                            countdownMusic.stop();
                        }
                        return false;
                    }
                }
            }

            float elapsed = timer.getElapsedTime().asSeconds();
            string label = "GO!";
            if (elapsed < holdSeconds * 0.28f) {
                label = "3";
            }
            else if (elapsed < holdSeconds * 0.56f) {
                label = "2";
            }
            else if (elapsed < holdSeconds * 0.84f) {
                label = "1";
            }

            drawBackground(window);
            drawRoundedPanel(window, sf::Vector2f(250, 300), sf::Vector2f(460, 300), sf::Color(24, 22, 61, 240), sf::Color(255, 164, 214), 5.0f);
            window.draw(makeText(gameDisplayName(), 34, sf::Color(255, 224, 130), 480, 365, true));
            sf::Text countText = makeText(label, label == "GO!" ? 78 : 96, sf::Color(245, 240, 255), 480, 465, true);
            countText.setStyle(sf::Text::Bold);
            window.draw(countText);
            window.draw(makeText("Get ready", 24, sf::Color(218, 231, 255), 480, 550, true));
            window.display();
        }

        if (soundReady) {
            countdownMusic.stop();
        }
        return window.isOpen();
    }

    void drawBackground(sf::RenderWindow& window) {
        window.clear(sf::Color(20, 18, 44));

        for (int y = 0; y < resolutionY; y += 6) {
            float t = static_cast<float>(y) / static_cast<float>(resolutionY);
            sf::Color top(23, 21, 61);
            sf::Color mid(127, 58, 154);
            sf::Color bottom(255, 158, 183);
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

        sf::CircleShape sun(105.0f);
        sun.setPosition({ 670.0f, 120.0f });
        sun.setFillColor(sf::Color(255, 226, 135, 210));
        window.draw(sun);

        for (int i = 0; i < 10; ++i) {
            sf::RectangleShape cut(sf::Vector2f(205.0f, 4.0f));
            cut.setPosition({ 672.0f, 165.0f + i * 15.0f });
            cut.setFillColor(sf::Color(127, 58, 154, 160));
            window.draw(cut);
        }

        for (int i = 0; i < 32; ++i) {
            sf::CircleShape sparkle(2.0f + (i % 3));
            sparkle.setPosition({ static_cast<float>((i * 79) % 900 + 30), static_cast<float>((i * 53) % 520 + 30) });
            sparkle.setFillColor(sf::Color(255, 244, 214, 145));
            window.draw(sparkle);
        }
    }

    void drawGameBoyFrame(sf::RenderWindow& window, const string& title, const string& subtitle) {
        drawBackground(window);

        drawRoundedPanel(window, sf::Vector2f(128, 92), sf::Vector2f(704, 776), sf::Color(19, 17, 48, 230), sf::Color(255, 164, 214), 5.0f);
        drawRoundedPanel(window, sf::Vector2f(168, 132), sf::Vector2f(624, 650), sf::Color(24, 22, 61, 225), sf::Color(109, 220, 255), 3.0f);

        sf::CircleShape power(8.0f);
        power.setFillColor(sf::Color(255, 71, 142));
        power.setPosition({ 196, 164 });
        window.draw(power);
        window.draw(makeText("POWER", 14, sf::Color(255, 223, 238), 206, 195));

        sf::Text titleText = makeText(title, 56, sf::Color(255, 224, 130), 480, 220);
        titleText.setStyle(sf::Text::Bold);
        window.draw(titleText);
        window.draw(makeText(subtitle, 20, sf::Color(218, 231, 255), 480, 278));

        sf::CircleShape aButton(34.0f);
        aButton.setFillColor(sf::Color(255, 94, 160));
        aButton.setPosition({ 742, 772 });
        window.draw(aButton);
        window.draw(makeText("A", 22, sf::Color::White, 776, 806));

        sf::CircleShape bButton(34.0f);
        bButton.setFillColor(sf::Color(109, 220, 255));
        bButton.setPosition({ 670, 818 });
        window.draw(bButton);
        window.draw(makeText("B", 22, sf::Color(23, 21, 61), 704, 852));

        sf::RectangleShape dpadH(sf::Vector2f(125, 34));
        dpadH.setFillColor(sf::Color(35, 31, 70));
        dpadH.setPosition({ 104, 818 });
        window.draw(dpadH);

        sf::RectangleShape dpadV(sf::Vector2f(34, 125));
        dpadV.setFillColor(sf::Color(35, 31, 70));
        dpadV.setPosition({ 149, 773 });
        window.draw(dpadV);

        window.draw(makeText("UP/DOWN TO MOVE  |  ENTER TO SELECT", 17, sf::Color(255, 232, 214), 480, 910));
    }

    void drawOption(sf::RenderWindow& window, const string& label, float y, bool selected, const string& note = "") {
        sf::Vector2f position(290, y - 28);
        sf::Vector2f size(340, 56);
        sf::Color fill = selected ? sf::Color(255, 164, 214) : sf::Color(32, 28, 70, 230);
        sf::Color outline = selected ? sf::Color(255, 244, 214) : sf::Color(109, 220, 255);
        drawRoundedPanel(window, position, size, fill, outline, selected ? 3.0f : 1.0f);

        sf::Text text = makeText(label, 27, selected ? sf::Color(42, 28, 82) : sf::Color(245, 240, 255), 460, y);
        text.setStyle(selected ? sf::Text::Bold : sf::Text::Regular);
        window.draw(text);

        if (!note.empty()) {
            window.draw(makeText(note, 15, selected ? sf::Color(82, 45, 110) : sf::Color(218, 231, 255), 460, y + 20));
        }
    }

    void drawMenu1(sf::RenderWindow& window) {
        drawGameBoyFrame(window, "GAME BOY", "three classic games in one cartridge");
        drawOption(window, "Start", 390, instruction == "Start", "choose a game");
        drawOption(window, "Exit", 470, instruction == "Exit");
    }

    void drawMenu2(sf::RenderWindow& window) {
        drawGameBoyFrame(window, "ARCADE", "select your cartridge");
        drawOption(window, "Snake", 335, instruction == "Snake", "grid survival");
        drawOption(window, "Hangman", 415, instruction == "Hangman", "word guessing");
        drawOption(window, "Wordle", 495, instruction == "Wordle", "five-letter puzzle");
        drawOption(window, "<---", 575, instruction == "<---", "back");
    }

    string gameDisplayName() const {
        if (interface == "SnakeGame" || currentGame == "SnakeGame") {
            return "SNAKE";
        }
        if (interface == "HangmanGame" || currentGame == "HangmanGame") {
            return "HANGMAN";
        }
        return "WORDLE";
    }

    void drawGameMenu(sf::RenderWindow& window) {
        drawGameBoyFrame(window, gameDisplayName(), "choose mode");
        drawRoundedPanel(window, sf::Vector2f(350, 260), sf::Vector2f(220, 42), sf::Color(255, 224, 130, 230), sf::Color(255, 164, 214), 2.0f);
        window.draw(makeText("DIFFICULTY: " + difficulty, 18, sf::Color(42, 28, 82), 460, 281));
        drawOption(window, "Play", 350, instruction == "Play", "launch game");
        drawOption(window, "Easy", 425, instruction == "Easy", difficulty == "Easy" ? "selected" : "");
        drawOption(window, "Medium", 500, instruction == "Medium", difficulty == "Medium" ? "selected" : "");
        drawOption(window, "Hard", 575, instruction == "Hard", difficulty == "Hard" ? "selected" : "");
        drawOption(window, "HighScore", 650, instruction == "HighScore");
        drawOption(window, "Instructions", 725, instruction == "Instructions");
        drawOption(window, "<---", 800, instruction == "<---", "back");
    }

    void drawHighScore(sf::RenderWindow& window) {
        drawGameBoyFrame(window, "HIGH SCORE", "best runs saved locally");

        ifstream file("highscore.txt");
        string player;
        int scoreValue;
        string rankValue;
        int row = 0;
        while (file >> player >> scoreValue >> rankValue && row < 8) {
            drawRoundedPanel(window, sf::Vector2f(270, 315.0f + row * 47.0f), sf::Vector2f(380, 36), sf::Color(49, 65, 57), sf::Color(76, 91, 79), 1.0f);
            window.draw(makeText(to_string(row + 1), 19, sf::Color(255, 224, 130), 300, 333.0f + row * 47.0f));
            window.draw(makeText(player, 19, textColor, 405, 333.0f + row * 47.0f));
            window.draw(makeText(to_string(scoreValue), 19, sf::Color(109, 220, 255), 520, 333.0f + row * 47.0f));
            window.draw(makeText(rankValue, 17, sf::Color(255, 164, 214), 610, 333.0f + row * 47.0f));
            row++;
        }

        if (row == 0) {
            window.draw(makeText("No scores yet", 28, mutedText, 460, 430));
        }

        drawOption(window, "<---", 760, instruction == "<---", "back");
    }

    void drawInstructions(sf::RenderWindow& window) {
        drawGameBoyFrame(window, gameDisplayName(), "how to play");

        std::vector<string> lines;
        if (currentGame == "SnakeGame") {
            lines.push_back("Arrow keys steer the snake.");
            lines.push_back("Eat food to grow and score points.");
            lines.push_back("Avoid walls and your own body.");
            lines.push_back("Press P to pause during play.");
        }
        else if (currentGame == "HangmanGame") {
            lines.push_back("Press letter keys to guess the word.");
            lines.push_back("Correct letters reveal their positions.");
            lines.push_back("Wrong guesses reduce your lives.");
            lines.push_back("Win before the figure is complete.");
        }
        else {
            lines.push_back("Type a five-letter word.");
            lines.push_back("Enter submits and Backspace deletes.");
            lines.push_back("Green means correct position.");
            lines.push_back("Yellow means the letter exists.");
            lines.push_back("Press Space to pause the timer.");
        }

        for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
            window.draw(makeText(lines[i], 23, textColor, 460, 335.0f + i * 48.0f));
        }

        drawOption(window, "<---", 760, instruction == "<---", "back");
    }

    void drawNameEntry(sf::RenderWindow& window) {
        drawGameBoyFrame(window, "PLAYER", "type your name");
        drawRoundedPanel(window, sf::Vector2f(260, 370), sf::Vector2f(400, 76), sf::Color(24, 22, 61, 235), sf::Color(109, 220, 255), 3.0f);
        string displayName = playerNameInput.empty() ? "Player" : playerNameInput;
        window.draw(makeText(displayName, 34, sf::Color(245, 240, 255), 460, 408));
        window.draw(makeText("ENTER TO PLAY  |  BACKSPACE TO DELETE", 18, sf::Color(255, 232, 214), 460, 500));
        window.draw(makeText("ESC TO GO BACK", 18, sf::Color(218, 231, 255), 460, 535));
    }

    void navigate(sf::Keyboard::Key key) {
        if (interface == "NameEntry") {
            return;
        }
        if (interface == "Menu1") {
            if (key == sf::Keyboard::Key::Up || key == sf::Keyboard::Key::Down) {
                instruction = instruction == "Start" ? "Exit" : "Start";
                playScrollSound();
            }
        }
        else if (interface == "Menu2") {
            const string items[4] = { "Snake", "Hangman", "Wordle", "<---" };
            moveSelection(items, 4, key);
        }
        else if (interface == "SnakeGame" || interface == "HangmanGame" || interface == "WordleGame") {
            const string items[7] = { "Play", "Easy", "Medium", "Hard", "HighScore", "Instructions", "<---" };
            moveSelection(items, 7, key);
        }
        else if (interface == "HighScore" || interface == "Instructions") {
            instruction = "<---";
        }
    }

    void moveSelection(const string items[], int count, sf::Keyboard::Key key) {
        if (key != sf::Keyboard::Key::Up && key != sf::Keyboard::Key::Down) {
            return;
        }

        int index = 0;
        for (int i = 0; i < count; ++i) {
            if (instruction == items[i]) {
                index = i;
                break;
            }
        }

        if (key == sf::Keyboard::Key::Up) {
            index = (index + count - 1) % count;
        }
        else {
            index = (index + 1) % count;
        }
        instruction = items[index];
        playScrollSound();
    }

    void launchGame(sf::RenderWindow& window) {
        bgMusic.stop();

        name = playerNameInput.empty() ? "Player" : playerNameInput;
        gameDifficulty = difficulty;

        if (!playStartCountdown(window)) {
            if (window.isOpen()) {
                bgMusic.play();
            }
            return;
        }

        if (interface == "SnakeGame") {
            SnakeGame obj(window);
            Game* game = &obj;
            game->startGame();
        }
        else if (interface == "HangmanGame") {
            HangmanGame obj(window);
            Game* game = &obj;
            game->startGame();
        }
        else if (interface == "WordleGame") {
            WordleGame obj(window);
            Game* game = &obj;
            game->startGame();
        }

        if (window.isOpen()) {
            window.setView(sf::View(sf::FloatRect({ 0.0f, 0.0f }, { static_cast<float>(resolutionX), static_cast<float>(resolutionY) })));
            interface = "Menu2";
            if (currentGame == "HangmanGame") {
                instruction = "Hangman";
            }
            else if (currentGame == "WordleGame") {
                instruction = "Wordle";
            }
            else {
                instruction = "Snake";
            }
            bgMusic.play();
        }
    }

    string selectedGameName() const {
        if (currentGame == "HangmanGame") {
            return "Hangman";
        }
        if (currentGame == "WordleGame") {
            return "Wordle";
        }
        return "Snake";
    }

    void goBack(sf::RenderWindow& window) {
        if (interface == "Menu1") {
            window.close();
        }
        else if (interface == "Menu2") {
            interface = "Menu1";
            instruction = "Start";
        }
        else if (interface == "SnakeGame" || interface == "HangmanGame" || interface == "WordleGame") {
            interface = "Menu2";
            instruction = selectedGameName();
        }
        else if (interface == "HighScore" || interface == "Instructions") {
            interface = currentGame;
            instruction = "Play";
        }
        else if (interface == "NameEntry") {
            interface = pendingGame;
            instruction = "Play";
        }
    }

    void transition(sf::RenderWindow& window, sf::Keyboard::Key key) {
        if (key == sf::Keyboard::Key::Escape) {
            goBack(window);
            return;
        }

        if (key != sf::Keyboard::Key::Enter) {
            return;
        }

        if (interface == "Menu1") {
            if (instruction == "Start") {
                interface = "Menu2";
                instruction = "Snake";
            }
            else if (instruction == "Exit") {
                window.close();
            }
        }
        else if (interface == "Menu2") {
            if (instruction == "Snake") {
                interface = "SnakeGame";
                currentGame = interface;
                instruction = "Play";
            }
            else if (instruction == "Hangman") {
                interface = "HangmanGame";
                currentGame = interface;
                instruction = "Play";
            }
            else if (instruction == "Wordle") {
                interface = "WordleGame";
                currentGame = interface;
                instruction = "Play";
            }
            else if (instruction == "<---") {
                interface = "Menu1";
                instruction = "Start";
            }
        }
        else if (interface == "SnakeGame" || interface == "HangmanGame" || interface == "WordleGame") {
            if (instruction == "<---") {
                interface = "Menu2";
                instruction = selectedGameName();
            }
            else if (instruction == "Instructions") {
                currentGame = interface;
                interface = "Instructions";
                instruction = "<---";
            }
            else if (instruction == "HighScore") {
                currentGame = interface;
                interface = "HighScore";
                instruction = "<---";
            }
            else if (instruction == "Easy" || instruction == "Medium" || instruction == "Hard") {
                difficulty = instruction;
                instruction = "Play";
            }
            else if (instruction == "Play") {
                pendingGame = interface;
                playerNameInput = "";
                interface = "NameEntry";
            }
        }
        else if (interface == "NameEntry") {
            if (key == sf::Keyboard::Key::Enter) {
                interface = pendingGame;
                launchGame(window);
            }
        }
        else if (interface == "HighScore" || interface == "Instructions") {
            interface = currentGame;
            instruction = "Play";
        }
    }

    void draw(sf::RenderWindow& window) {
        if (interface == "Menu1") {
            drawMenu1(window);
        }
        else if (interface == "Menu2") {
            drawMenu2(window);
        }
        else if (interface == "SnakeGame" || interface == "HangmanGame" || interface == "WordleGame") {
            drawGameMenu(window);
        }
        else if (interface == "HighScore") {
            drawHighScore(window);
        }
        else if (interface == "Instructions") {
            drawInstructions(window);
        }
        else if (interface == "NameEntry") {
            drawNameEntry(window);
        }
    }

public:
    Menu()
        : interface("Menu1"), instruction("Start"), currentGame("SnakeGame"), difficulty("Medium"), pendingGame("SnakeGame") {
        if (!font.openFromFile("Fonts/G_ari_bd.TTF")) {
            font.openFromFile("Fonts/arial.ttf");
        }

        if (bgMusic.openFromFile("Music/menu_background_theme.mp3") || bgMusic.openFromFile("Music/soft_menu_theme.wav")) {
            bgMusic.setLooping(true);
            bgMusic.setVolume(36);
            bgMusic.play();
        }

        if (scrollMusic.openFromFile("Sound Effects/menu_scroll_pluck.mp3")) {
            scrollMusic.setVolume(55);
        }
    }

    void update(sf::RenderWindow& window) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (interface == "NameEntry") {
                if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    if (textEntered->unicode >= 32 && textEntered->unicode < 127 && playerNameInput.size() < 12) {
                        char ch = static_cast<char>(textEntered->unicode);
                        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_') {
                            playerNameInput += ch;
                        }
                    }
                }
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Backspace && !playerNameInput.empty()) {
                        playerNameInput.pop_back();
                    }
                }
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                navigate(keyPressed->code);
                transition(window, keyPressed->code);
            }
        }
    }

    void render(sf::RenderWindow& window) {
        draw(window);
        window.display();
    }

    void run() {
        sf::RenderWindow window(sf::VideoMode({ windowSizeX, windowSizeY }), "Game Boy Arcade");
        window.setView(sf::View(sf::FloatRect({ 0.0f, 0.0f }, { static_cast<float>(resolutionX), static_cast<float>(resolutionY) })));
        window.setFramerateLimit(60);

        while (window.isOpen()) {
            update(window);
            render(window);
        }
    }
};
#endif
