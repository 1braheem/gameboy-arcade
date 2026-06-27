# GameBoy Arcade

GameBoy Arcade is an object-oriented C++ and SFML desktop collection containing Snake, Hangman, and Wordle in one cohesive interface.

![GameBoy game selection](docs/game-selection.png)

## Games

- **Snake:** grid movement, food spawning, scoring, and pause support
- **Hangman:** category-based words, lives, visual figure states, and an on-screen keyboard
- **Wordle:** timed five-letter puzzles, attempt tracking, and keyboard feedback

## Shared Features

- GameBoy-inspired menus
- Difficulty settings
- Achievements and high scores
- Music and sound effects
- Reusable OOP game, grid, input, and player systems

## Run on macOS

Install SFML with Homebrew, then run:

```bash
chmod +x run_gameboy.sh
./run_gameboy.sh
```

Visual Studio build output, executables, and local high-score data are excluded from Git.

