#ifndef HangmanGame_H
#define HangmanGame_H
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <optional>
#include <algorithm>
#include "Category.h"
#include "Game.h"
#include "HangmanFigure.h"

using namespace std;

class HangmanGame : public Game {
private:
    sf::RenderWindow &window;
    sf::Font font;
    HangmanFigure hangmanFigure;
    Category category;

    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    sf::Music bgMusic, correctMusic, wrongMusic;
    string word;
    string displayWord;
    int remaining;
    char incorrectGuesses[100];
    int numIncorrect;
    char correctGuesses[100];
    int numCorrect;
    bool gameOver;

    sf::Texture boxTexture, kbTexture;
    sf::Sprite boxSprite, kbSprite;
    sf::Text livesText;

    const string keyboardRows[3] = { "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM" };

    bool wasGuessed(char letter) {
        char lower = static_cast<char>(tolower(letter));
        for (int i = 0; i < numCorrect; i++) {
            if (correctGuesses[i] == lower) {
                return true;
            }
        }
        for (int i = 0; i < numIncorrect; i++) {
            if (incorrectGuesses[i] == lower) {
                return true;
            }
        }
        return false;
    }

    bool wasIncorrect(char letter) {
        char lower = static_cast<char>(tolower(letter));
        for (int i = 0; i < numIncorrect; i++) {
            if (incorrectGuesses[i] == lower) {
                return true;
            }
        }
        return false;
    }

    void drawCenteredText(const string& value, unsigned int size, sf::Color color, float x, float y, bool bold = false) {
        sf::Text text(font);
        text.setString(value);
        text.setCharacterSize(size);
        text.setFillColor(color);
        if (bold) {
            text.setStyle(sf::Text::Bold);
        }
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
        text.setPosition({ x, y });
        window.draw(text);
    }

    void drawAestheticBackdrop() {
        for (int y = 0; y < resolutionY; y += 6) {
            float t = static_cast<float>(y) / static_cast<float>(resolutionY);
            sf::Color top(42, 28, 82);
            sf::Color mid(173, 91, 159);
            sf::Color bottom(255, 190, 173);
            sf::Color a = t < 0.52f ? top : mid;
            sf::Color b = t < 0.52f ? mid : bottom;
            float local = t < 0.52f ? t / 0.52f : (t - 0.52f) / 0.48f;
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

        sf::CircleShape moon(70.0f);
        moon.setPosition({ 735.0f, 125.0f });
        moon.setFillColor(sf::Color(255, 241, 187, 210));
        window.draw(moon);

        for (int i = 0; i < 24; ++i) {
            sf::CircleShape sparkle(2.0f + (i % 2));
            sparkle.setPosition({ static_cast<float>((i * 97) % 860 + 50), static_cast<float>((i * 43) % 250 + 80) });
            sparkle.setFillColor(sf::Color(255, 244, 214, 150));
            window.draw(sparkle);
        }
    }

    void drawModernFigure() {
        sf::Color wood(255, 196, 128);
        sf::Color ink(245, 246, 255);
        float mistakes = static_cast<float>(numIncorrect);

        sf::RectangleShape base(sf::Vector2f(220, 10));
        base.setPosition({ 118, 438 });
        base.setFillColor(wood);
        window.draw(base);

        sf::RectangleShape pole(sf::Vector2f(10, 250));
        pole.setPosition({ 160, 188 });
        pole.setFillColor(wood);
        window.draw(pole);

        sf::RectangleShape beam(sf::Vector2f(150, 10));
        beam.setPosition({ 160, 188 });
        beam.setFillColor(wood);
        window.draw(beam);

        sf::RectangleShape rope(sf::Vector2f(5, 48));
        rope.setPosition({ 305, 198 });
        rope.setFillColor(sf::Color(218, 204, 158));
        window.draw(rope);

        if (mistakes >= 1) {
            sf::CircleShape head(28);
            head.setPosition({ 279, 245 });
            head.setFillColor(sf::Color::Transparent);
            head.setOutlineColor(ink);
            head.setOutlineThickness(6);
            window.draw(head);
        }
        if (mistakes >= 2) {
            sf::RectangleShape body(sf::Vector2f(6, 72));
            body.setPosition({ 305, 306 });
            body.setFillColor(ink);
            window.draw(body);
        }
        if (mistakes >= 3) {
            sf::RectangleShape arm(sf::Vector2f(58, 6));
            arm.setFillColor(ink);
            arm.setPosition({ 250, 322 });
            arm.setRotation(sf::degrees(-24));
            window.draw(arm);
        }
        if (mistakes >= 4) {
            sf::RectangleShape arm(sf::Vector2f(58, 6));
            arm.setFillColor(ink);
            arm.setPosition({ 310, 322 });
            arm.setRotation(sf::degrees(24));
            window.draw(arm);
        }
        if (mistakes >= 5) {
            sf::RectangleShape legA(sf::Vector2f(60, 6));
            legA.setFillColor(ink);
            legA.setPosition({ 308, 376 });
            legA.setRotation(sf::degrees(42));
            window.draw(legA);

            sf::RectangleShape legB(sf::Vector2f(60, 6));
            legB.setFillColor(ink);
            legB.setPosition({ 311, 376 });
            legB.setRotation(sf::degrees(138));
            window.draw(legB);
        }
    }

    void drawBox(float box[]) {
        boxSprite.setPosition({ box[0], box[1] });
        window.draw(boxSprite);
    }

    void drawKeyboardBox(float kb[]) {
        kbSprite.setPosition({ kb[0], kb[1] });
        window.draw(kbSprite);
    }

    void handleGameOver(bool check, string cw) {
        bgMusic.stop();
        sf::Music bgMusic;

        if (check) {
            bgMusic.openFromFile("Music/win.ogg");
        }
        else {
            bgMusic.openFromFile("Music/lose.ogg");
        }
        bgMusic.play();
        bgMusic.setVolume(55);

        sf::Clock returnClock;
        float holdSeconds = bgMusic.getDuration().asSeconds();
        if (holdSeconds < 5.0f) {
            holdSeconds = 5.0f;
        }
        if (holdSeconds > 9.0f) {
            holdSeconds = 9.0f;
        }

        while (window.isOpen()) {
            if (returnClock.getElapsedTime().asSeconds() > holdSeconds && bgMusic.getStatus() != sf::SoundSource::Status::Playing) {
                bgMusic.stop();
                return;
            }

            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                    return;
                }
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        bgMusic.stop();
                        return;
                    }
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        bgMusic.stop();
                        return;
                    }
                }
            }

            window.clear(sf::Color(42, 28, 82));
            drawAestheticBackdrop();

            sf::RectangleShape panel(sf::Vector2f(720, 430));
            panel.setPosition({ 120, 250 });
            panel.setFillColor(sf::Color(24, 20, 56, 235));
            panel.setOutlineColor(check ? sf::Color(109, 220, 255) : sf::Color(255, 126, 182));
            panel.setOutlineThickness(6);
            window.draw(panel);

            drawCenteredText(check ? "YOU WON" : "GAME OVER", 58, sf::Color(255, 224, 130), 480, 345, true);
            drawCenteredText("Correct word", 28, sf::Color(218, 231, 255), 480, 435);
            drawCenteredText(cw, 56, sf::Color(245, 240, 255), 480, 505, true);
            drawCenteredText("Returning to menu...", 24, sf::Color(255, 214, 235), 480, 610);

            window.display();
        }
    }

public:
    HangmanGame(sf::RenderWindow& win)
        : Game("Hangman Game"),
        window(win),
        backgroundSprite(backgroundTexture),
        boxSprite(boxTexture),
        kbSprite(kbTexture),
        livesText(font),
        remaining(numGuesses), numIncorrect(0), numCorrect(0), gameOver(false) {
        srand(static_cast<unsigned>(time(0)));
        if (gameDifficulty == "Easy") {
            remaining = 7;
        }
        else if (gameDifficulty == "Hard") {
            remaining = 4;
        }

        bgMusic.openFromFile("Music/soft_hangman_theme.wav");
        bgMusic.setLooping(true);
        bgMusic.play();
        bgMusic.setVolume(40);

        if (!correctMusic.openFromFile("Sound Effects/hangman_correct.mp3")) {
            correctMusic.openFromFile("Sound Effects/1up.wav");
        }
        correctMusic.setVolume(55);
        if (!wrongMusic.openFromFile("Sound Effects/hangman_wrong.wav")) {
            wrongMusic.openFromFile("Sound Effects/kill.wav");
        }
        wrongMusic.setVolume(45);

        if (!font.openFromFile("Fonts/G_ari_bd.TTF")) {
            font.openFromFile("Fonts/arial.ttf");
        }

        boxTexture.loadFromFile("Textures/box.png");
        boxSprite.setTexture(boxTexture);
        kbTexture.loadFromFile("Textures/box.png");
        kbSprite.setTexture(kbTexture);
        backgroundTexture.loadFromFile("Textures/p0.jpg");
        backgroundSprite.setTexture(backgroundTexture);
        backgroundSprite.setScale({
            static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x,
            static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y
        });

        word = category.getRandomWord();
        displayWord = std::string(word.length(), '_');

        livesText.setFont(font);
        livesText.setCharacterSize(24);
        livesText.setFillColor(sf::Color::Black);
        livesText.setPosition({ 10, 10 });
    }    void startGame() override {
        run();
    }

    void endGame() override {
        bgMusic.stop();
    }

    void render() override {
        window.clear(sf::Color(42, 28, 82));
        drawAestheticBackdrop();

        sf::RectangleShape panel(sf::Vector2f(860, 820));
        panel.setPosition({ 50, 70 });
        panel.setFillColor(sf::Color(28, 22, 62, 220));
        panel.setOutlineColor(sf::Color(255, 164, 214));
        panel.setOutlineThickness(4);
        window.draw(panel);

        sf::RectangleShape topBar(sf::Vector2f(860, 86));
        topBar.setPosition({ 50, 70 });
        topBar.setFillColor(sf::Color(25, 20, 56, 230));
        window.draw(topBar);

        drawCenteredText("HANGMAN", 46, sf::Color(255, 224, 130), 480, 112, true);

        sf::RectangleShape livesCard(sf::Vector2f(150, 44));
        livesCard.setPosition({ 725, 90 });
        livesCard.setFillColor(sf::Color(45, 34, 86, 230));
        livesCard.setOutlineColor(sf::Color(109, 220, 255));
        livesCard.setOutlineThickness(2);
        window.draw(livesCard);
        drawCenteredText("Lives: " + to_string(remaining), 22, sf::Color(236, 242, 222), 800, 112, true);

        sf::RectangleShape gallowsCard(sf::Vector2f(370, 330));
        gallowsCard.setPosition({ 70, 170 });
        gallowsCard.setFillColor(sf::Color(35, 29, 72, 220));
        gallowsCard.setOutlineColor(sf::Color(109, 220, 255));
        gallowsCard.setOutlineThickness(2);
        window.draw(gallowsCard);
        drawModernFigure();

        sf::RectangleShape wordCard(sf::Vector2f(780, 112));
        wordCard.setPosition({ 90, 505 });
        wordCard.setFillColor(sf::Color(35, 29, 72, 225));
        wordCard.setOutlineColor(sf::Color(255, 164, 214));
        wordCard.setOutlineThickness(2);
        window.draw(wordCard);

        const float maxWordWidth = 760.0f;
        const float gap = 10.0f;
        float slotWidth = 58.0f;
        if (word.length() > 1) {
            slotWidth = std::min(58.0f, (maxWordWidth - (word.length() - 1) * gap) / static_cast<float>(word.length()));
        }
        if (slotWidth < 28.0f) {
            slotWidth = 28.0f;
        }
        unsigned int letterSize = slotWidth < 40.0f ? 30 : 42;
        const float totalWidth = word.length() * slotWidth + (word.length() - 1) * gap;
        const float startX = (resolutionX - totalWidth) / 2.0f;
        const float y = 532.0f;

        for (int i = 0; i < static_cast<int>(word.length()); i++) {
            float x = startX + i * (slotWidth + gap);
            sf::RectangleShape slot(sf::Vector2f(slotWidth, 8));
            slot.setPosition({ x, y + 54 });
            slot.setFillColor(sf::Color(255, 224, 130));
            window.draw(slot);

            if (displayWord[i] != '_') {
                drawCenteredText(string(1, static_cast<char>(toupper(displayWord[i]))), letterSize, sf::Color(236, 242, 222), x + slotWidth / 2.0f, y + 25, true);
            }
        }

        string wrong = "Wrong: ";
        for (int i = 0; i < numIncorrect; ++i) {
            wrong += static_cast<char>(toupper(incorrectGuesses[i]));
            if (i < numIncorrect - 1) {
                wrong += " ";
            }
        }
        drawCenteredText(wrong, 21, sf::Color(231, 115, 126), 480, 638);

        sf::RectangleShape keyboardCard(sf::Vector2f(780, 205));
        keyboardCard.setPosition({ 90, 662 });
        keyboardCard.setFillColor(sf::Color(24, 20, 56, 230));
        keyboardCard.setOutlineColor(sf::Color(109, 220, 255));
        keyboardCard.setOutlineThickness(2);
        window.draw(keyboardCard);

        const float keyWidth = 58.0f;
        const float keyHeight = 46.0f;
        const float keyGap = 9.0f;
        const float keyboardY = 695.0f;

        for (int i = 0; i < 3; i++) {
            int keys = static_cast<int>(keyboardRows[i].size());
            float rowWidth = keys * keyWidth + (keys - 1) * keyGap;
            float rowX = (resolutionX - rowWidth) / 2.0f;

            for (int j = 0; j < keys; j++) {
                char key = keyboardRows[i][j];
                float x = rowX + j * (keyWidth + keyGap);
                float rowY = keyboardY + i * (keyHeight + 13.0f);
                bool guessed = wasGuessed(key);
                bool incorrect = wasIncorrect(key);

                sf::RectangleShape keyBox(sf::Vector2f(keyWidth, keyHeight));
                keyBox.setPosition({ x, rowY });
                keyBox.setFillColor(incorrect ? sf::Color(156, 72, 117) : guessed ? sf::Color(74, 159, 170) : sf::Color(245, 225, 255));
                keyBox.setOutlineColor(sf::Color(43, 30, 82));
                keyBox.setOutlineThickness(2.0f);
                window.draw(keyBox);

                drawCenteredText(string(1, key), 24, guessed ? sf::Color(255, 246, 230) : sf::Color(43, 30, 82), x + keyWidth / 2.0f, rowY + keyHeight / 2.0f, true);
            }
        }

        window.display();
    }

    void run() {
        while (window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }

                if (!gameOver) {
                    const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
                    if (keyPressed && keyPressed->code >= sf::Keyboard::Key::A && keyPressed->code <= sf::Keyboard::Key::Z) {
                        char ch = static_cast<char>('A' + static_cast<int>(keyPressed->code));
                        ch = tolower(ch);

                        bool alreadyGuessed = false;
                        for (int i = 0; i < numCorrect; i++) {
                            if (correctGuesses[i] == ch) {
                                alreadyGuessed = true;
                                break;
                            }
                        }
                        for (int i = 0; i < numIncorrect; i++) {
                            if (incorrectGuesses[i] == ch) {
                                alreadyGuessed = true;
                                break;
                            }
                        }

                        if (alreadyGuessed) {
                            continue;
                        }

                        bool check = false;
                        for (int i = 0; i < word.length(); ++i) {
                            if (word[i] == ch && displayWord[i] == '_') {
                                displayWord[i] = ch;
                                check = true;
                            }
                        }

                        if (check) {
                            correctMusic.stop();
                            correctMusic.play();
                            correctGuesses[numCorrect++] = ch;
                        }
                        else {
                            wrongMusic.stop();
                            wrongMusic.play();
                            incorrectGuesses[numIncorrect++] = ch;
                            remaining--;
                            hangmanFigure.loadFigure(remaining);
                        }

                        if (displayWord == word) {
                            gameOver = true;
                            handleGameOver(true, word);
                            return;
                        }
                        else if (remaining == 0) {
                            gameOver = true;
                            handleGameOver(false, word);
                            return;
                        }
                    }
                }
            }

            render();
        }
    }
};
#endif
