#ifndef SnakeGame_H
#define SnakeGame_H 

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <optional>
#include "SnakeSegment.h"
#include "Food.h"
#include "Grid.h"
#include "Game.h"
#include "LeaderBoard.h"

string name;
string gameDifficulty = "Medium";

class SnakeGame : public Game {
private:
    sf::RenderWindow& window; // Reference to an existing RenderWindow
    sf::Music bgMusic, deathMusic, eatMusic;
    sf::Texture backgroundTexture, deathTexture;
    sf::Sprite backgroundSprite, deathSprite;
    Grid grid;
    Food food;
    SnakeSegment snake;
    sf::Keyboard::Key currentDirection;
    sf::Clock clock;
    bool isGameOver;
    bool isPaused;
    bool returnToMenu;
    float playerSpeed;
    float moveDelay;

public:
    SnakeGame(sf::RenderWindow& win)
        : Game("Snake Game"),
        window(win),
        bgMusic(),
        deathMusic(),
        eatMusic(),
        backgroundTexture(),
        deathTexture(),
        backgroundSprite(backgroundTexture),
        deathSprite(deathTexture),
        grid(gameRows, gameColumns, boxPixelsX, boxPixelsY),
        food(), snake(), currentDirection(sf::Keyboard::Key::Right),
        isGameOver(false), isPaused(false), returnToMenu(false),
        playerSpeed(32.0f),
        moveDelay(0.2f) {
        if (gameDifficulty == "Easy") {
            moveDelay = 0.26f;
        }
        else if (gameDifficulty == "Hard") {
            moveDelay = 0.14f;
        }

        bgMusic.stop();
        if (!bgMusic.openFromFile("Music/snake_arcade_theme.mp3")) {
            bgMusic.openFromFile("Music/snake_web_theme.wav");
        }
        bgMusic.setLooping(true);
        bgMusic.setVolume(32);
        bgMusic.play();

        eatMusic.openFromFile("Sound Effects/snake_pickup.wav");
        eatMusic.setVolume(48);

        if (backgroundTexture.loadFromFile("Textures/background3.jpeg")) {
            backgroundSprite.setTexture(backgroundTexture);
            backgroundSprite.setScale({
                static_cast<float>(resolutionX) / backgroundTexture.getSize().x,
                static_cast<float>(resolutionY) / backgroundTexture.getSize().y
            });
        }

        deathTexture.loadFromFile("Textures/explosion.png");
        deathSprite.setTexture(deathTexture);

        food.spawn(grid);
    }

    void startGame() override {
        run();
    }

    void endGame() override {
        window.close();
    }

    void render() override {
        window.clear(sf::Color(18, 17, 37));
        drawAestheticBackdrop();
        drawPlayfield();
        food.draw(window);
        snake.draw(window);
        drawScore();
        if (isPaused) {
            drawPauseOverlay();
        }
        window.display();
    }

    void run() {
        while (window.isOpen()) {
            handleEvents();
            if (returnToMenu) {
                bgMusic.stop();
                return;
            }

            if (isGameOver) {
                handleGameOver();
                return;
            }

            if (clock.getElapsedTime().asSeconds() > moveDelay) {
                clock.restart();
                if (!isPaused) {
                    handleInput();
                    snake.move(playerSpeed, currentDirection, isGameOver);
                    checkCollision();
                }
            }

            render();
        }
    }

private:
    void handleEvents() {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::P) {
                    isPaused = !isPaused;
                    pauseGame(isPaused);
                }
                else if (isPaused && (keyPressed->code == sf::Keyboard::Key::Enter || keyPressed->code == sf::Keyboard::Key::M)) {
                    returnToMenu = true;
                }
                else if (isPaused && keyPressed->code == sf::Keyboard::Key::Escape) {
                    isPaused = false;
                    pauseGame(false);
                }
            }
        }
    }

    void handleInput() {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && currentDirection != sf::Keyboard::Key::Right) {
            currentDirection = sf::Keyboard::Key::Left;
            snake.setTextureDirection("left");
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && currentDirection != sf::Keyboard::Key::Left) {
            currentDirection = sf::Keyboard::Key::Right;
            snake.setTextureDirection("right");
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && currentDirection != sf::Keyboard::Key::Down) {
            currentDirection = sf::Keyboard::Key::Up;
            snake.setTextureDirection("up");
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && currentDirection != sf::Keyboard::Key::Up) {
            currentDirection = sf::Keyboard::Key::Down;
            snake.setTextureDirection("down");
        }
    }
    void pauseGame(bool check) {

        if (check) {
            bgMusic.pause();
        }
        else {
            bgMusic.play();
        }
    }
    void checkCollision() {
        float* headPosition = snake.getHeadPosition();
        if (headPosition[0] == food.getPosition()[0] && headPosition[1] == food.getPosition()[1]) {
            score += 10;
            eatMusic.stop();
            eatMusic.play();
            snake.grow();
            food.spawn(grid);
        }
    }

    void drawAestheticBackdrop() {
        for (int y = 0; y < resolutionY; y += 6) {
            float t = static_cast<float>(y) / static_cast<float>(resolutionY);
            sf::Color top(25, 23, 64);
            sf::Color mid(101, 45, 132);
            sf::Color bottom(246, 126, 150);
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

        sf::CircleShape sun(92.0f);
        sun.setPosition({ 690.0f, 108.0f });
        sun.setFillColor(sf::Color(255, 207, 104, 220));
        window.draw(sun);

        for (int i = 0; i < 9; ++i) {
            sf::RectangleShape line(sf::Vector2f(180.0f, 3.0f));
            line.setPosition({ 692.0f, 145.0f + i * 15.0f });
            line.setFillColor(sf::Color(101, 45, 132, 180));
            window.draw(line);
        }

        for (int i = 0; i < 28; ++i) {
            sf::CircleShape star(2.0f + (i % 3));
            star.setPosition({ static_cast<float>((i * 83) % 900 + 30), static_cast<float>((i * 47) % 250 + 30) });
            star.setFillColor(sf::Color(255, 232, 178, 150));
            window.draw(star);
        }
    }

    void drawScore() {
        sf::Font font;
        if (!font.openFromFile("Fonts/G_ari_bd.TTF")) {
            font.openFromFile("Fonts/arial.ttf");
        }
        sf::Text title(font);
        title.setString("SNAKE");
        title.setCharacterSize(34);
        title.setStyle(sf::Text::Bold);
        title.setFillColor(sf::Color(255, 224, 130));
        title.setPosition({ 410, 26 });
        window.draw(title);

        sf::RectangleShape scoreCard(sf::Vector2f(210, 58));
        scoreCard.setPosition({ 52, 24 });
        scoreCard.setFillColor(sf::Color(34, 28, 68, 210));
        scoreCard.setOutlineColor(sf::Color(255, 126, 182));
        scoreCard.setOutlineThickness(2);
        window.draw(scoreCard);

        sf::Text scoreText(font);
        scoreText.setFont(font);
        scoreText.setCharacterSize(26);
        scoreText.setStyle(sf::Text::Bold);
        scoreText.setFillColor(sf::Color(232, 242, 218));
        scoreText.setPosition({ 72, 37 });
        scoreText.setString("Score: " + to_string(score));

        window.draw(scoreText);

        sf::RectangleShape hintCard(sf::Vector2f(290, 42));
        hintCard.setPosition({ 620, 32 });
        hintCard.setFillColor(sf::Color(34, 28, 68, 210));
        hintCard.setOutlineColor(sf::Color(109, 220, 255));
        hintCard.setOutlineThickness(2);
        window.draw(hintCard);

        sf::Text hintText(font);
        hintText.setCharacterSize(17);
        hintText.setFillColor(sf::Color(218, 231, 255));
        hintText.setPosition({ 640, 43 });
        hintText.setString("Arrows move  |  P pauses");
        window.draw(hintText);
    }

    void drawPauseOverlay() {
        sf::RectangleShape dim(sf::Vector2f(static_cast<float>(resolutionX), static_cast<float>(resolutionY)));
        dim.setFillColor(sf::Color(8, 8, 22, 170));
        window.draw(dim);

        sf::RectangleShape panel(sf::Vector2f(560, 300));
        panel.setPosition({ 200, 330 });
        panel.setFillColor(sf::Color(24, 22, 61, 240));
        panel.setOutlineColor(sf::Color(109, 220, 255));
        panel.setOutlineThickness(5);
        window.draw(panel);

        sf::Font font;
        if (!font.openFromFile("Fonts/G_ari_bd.TTF")) {
            font.openFromFile("Fonts/arial.ttf");
        }

        sf::Text title(font);
        title.setString("PAUSED");
        title.setCharacterSize(54);
        title.setStyle(sf::Text::Bold);
        title.setFillColor(sf::Color(255, 224, 130));
        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setOrigin({ titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f });
        title.setPosition({ 480, 405 });
        window.draw(title);

        sf::Text menuText(font);
        menuText.setString("Enter / M  -  Main Menu");
        menuText.setCharacterSize(26);
        menuText.setFillColor(sf::Color(245, 240, 255));
        sf::FloatRect menuBounds = menuText.getLocalBounds();
        menuText.setOrigin({ menuBounds.position.x + menuBounds.size.x / 2.0f, menuBounds.position.y + menuBounds.size.y / 2.0f });
        menuText.setPosition({ 480, 495 });
        window.draw(menuText);

        sf::Text resumeText(font);
        resumeText.setString("P / Esc  -  Resume");
        resumeText.setCharacterSize(24);
        resumeText.setFillColor(sf::Color(218, 231, 255));
        sf::FloatRect resumeBounds = resumeText.getLocalBounds();
        resumeText.setOrigin({ resumeBounds.position.x + resumeBounds.size.x / 2.0f, resumeBounds.position.y + resumeBounds.size.y / 2.0f });
        resumeText.setPosition({ 480, 550 });
        window.draw(resumeText);
    }

    void drawPlayfield() {
        const float boardX = static_cast<float>(playableLeftColumns * boxPixelsX - 12);
        const float boardY = static_cast<float>(playableTopRows * boxPixelsY - 12);
        const float boardWidth = static_cast<float>((playableRightColumns - playableLeftColumns) * boxPixelsX + 24);
        const float boardHeight = static_cast<float>((playableBottomRows - playableTopRows) * boxPixelsY + 24);

        sf::RectangleShape header(sf::Vector2f(static_cast<float>(resolutionX), 96.0f));
        header.setPosition({ 0.0f, 0.0f });
        header.setFillColor(sf::Color(18, 18, 46, 215));
        window.draw(header);

        sf::RectangleShape headerLine(sf::Vector2f(static_cast<float>(resolutionX), 4.0f));
        headerLine.setPosition({ 0.0f, 94.0f });
        headerLine.setFillColor(sf::Color(255, 126, 182));
        window.draw(headerLine);

        sf::RectangleShape board(sf::Vector2f(boardWidth, boardHeight));
        board.setPosition({ boardX, boardY });
        board.setFillColor(sf::Color(24, 35, 59, 225));
        board.setOutlineColor(sf::Color(109, 220, 255));
        board.setOutlineThickness(5.0f);
        window.draw(board);

        for (int x = playableLeftColumns * boxPixelsX; x <= playableRightColumns * boxPixelsX; x += boxPixelsX) {
            sf::RectangleShape line(sf::Vector2f(1.0f, boardHeight - 26.0f));
            line.setPosition({ static_cast<float>(x), boardY + 13.0f });
            line.setFillColor(sf::Color(85, 116, 145, 120));
            window.draw(line);
        }

        for (int y = playableTopRows * boxPixelsY; y <= playableBottomRows * boxPixelsY; y += boxPixelsY) {
            sf::RectangleShape line(sf::Vector2f(boardWidth - 26.0f, 1.0f));
            line.setPosition({ boardX + 13.0f, static_cast<float>(y) });
            line.setFillColor(sf::Color(85, 116, 145, 120));
            window.draw(line);
        }

        sf::RectangleShape inner(sf::Vector2f(boardWidth - 24.0f, boardHeight - 24.0f));
        inner.setPosition({ boardX + 12.0f, boardY + 12.0f });
        inner.setFillColor(sf::Color::Transparent);
        inner.setOutlineColor(sf::Color(255, 126, 182));
        inner.setOutlineThickness(3.0f);
        window.draw(inner);
    }

    void handleGameOver() {
        bgMusic.stop();
        bool deathSoundReady = deathMusic.openFromFile("Sound Effects/death.wav");
        if (deathSoundReady) {
            deathMusic.setVolume(55);
            deathMusic.play();
        }

        Leaderboard obj;
        obj.setScore(score);
        obj.setname(name);
        obj.updateHighScore();

        sf::Clock returnClock;
        while (window.isOpen()) {
            if (returnClock.getElapsedTime().asSeconds() > 3.2f) {
                if (deathSoundReady) {
                    deathMusic.stop();
                }
                return;
            }

            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                    return;
                }

                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        if (deathSoundReady) {
                            deathMusic.stop();
                        }
                        return;
                    }
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        if (deathSoundReady) {
                            deathMusic.stop();
                        }
                        return;
                    }
                }
            }

            window.clear(sf::Color(18, 17, 37));
            drawAestheticBackdrop();

            sf::RectangleShape panel(sf::Vector2f(680, 390));
            panel.setPosition({ 140, 285 });
            panel.setFillColor(sf::Color(24, 22, 61, 235));
            panel.setOutlineColor(sf::Color(255, 126, 182));
            panel.setOutlineThickness(6.0f);
            window.draw(panel);

            sf::Font font;
            if (!font.openFromFile("Fonts/G_ari_bd.TTF")) {
                font.openFromFile("Fonts/arial.ttf");
            }

            sf::Text title(font);
            title.setString("GAME OVER");
            title.setCharacterSize(58);
            title.setStyle(sf::Text::Bold);
            title.setFillColor(sf::Color(255, 224, 130));
            sf::FloatRect titleBounds = title.getLocalBounds();
            title.setOrigin({ titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f });
            title.setPosition({ 480, 385 });
            window.draw(title);

            sf::Text scoreLabel(font);
            scoreLabel.setString("Score: " + to_string(score));
            scoreLabel.setCharacterSize(38);
            scoreLabel.setStyle(sf::Text::Bold);
            scoreLabel.setFillColor(sf::Color(245, 240, 255));
            sf::FloatRect scoreBounds = scoreLabel.getLocalBounds();
            scoreLabel.setOrigin({ scoreBounds.position.x + scoreBounds.size.x / 2.0f, scoreBounds.position.y + scoreBounds.size.y / 2.0f });
            scoreLabel.setPosition({ 480, 475 });
            window.draw(scoreLabel);

            sf::Text hint(font);
            hint.setString("Returning to menu...");
            hint.setCharacterSize(24);
            hint.setFillColor(sf::Color(218, 231, 255));
            sf::FloatRect hintBounds = hint.getLocalBounds();
            hint.setOrigin({ hintBounds.position.x + hintBounds.size.x / 2.0f, hintBounds.position.y + hintBounds.size.y / 2.0f });
            hint.setPosition({ 480, 585 });
            window.draw(hint);

            window.display();
        }
    }
};
#endif
