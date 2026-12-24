#!/bin/bash
# builds the coin study program: build_night/coin
cd "$(dirname "$0")/.." && make -s -j3 BD=build_night BIN=bin/night STAGES="src/coin.cpp $( [ -f src/night.cpp ] && echo src/night.cpp )" 2>&1 | grep -E "error|Error"; g++ -std=c++20 -O3 -march=native -ffast-math -fopenmp -w tools/night_coin_test.cpp build_night/fude.o build_night/bird.o build_night/coin.o build_night/night.o -o build_night/coin -lz
