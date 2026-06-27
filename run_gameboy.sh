#!/bin/zsh
set -e

cd "$(dirname "$0")"

clang++ -std=c++17 -w \
  -I/opt/homebrew/include \
  -I"Final Project" \
  "Final Project/main.cpp" \
  -L/opt/homebrew/lib \
  -lsfml-graphics \
  -lsfml-window \
  -lsfml-system \
  -lsfml-audio \
  -o gameboy

cd "Final Project"
../gameboy
