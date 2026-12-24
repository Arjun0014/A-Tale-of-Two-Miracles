CXX=g++
CXXFLAGS=-std=c++20 -O3 -march=native -ffast-math -fopenmp -w
CORE=src/fude.cpp src/bird.cpp src/film.cpp src/main.cpp
STAGES?=$(filter-out $(CORE) src/swatch.cpp,$(wildcard src/*.cpp))
BD?=build
BIN?=bin/fable
OBJ=$(patsubst src/%.cpp,$(BD)/%.o,$(CORE) $(STAGES))
$(BIN): $(OBJ)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(OBJ) -o $@ -lz
bin/swatch: $(BD)/swatch.o $(BD)/fude.o $(BD)/bird.o
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $^ -o $@ -lz
$(BD)/%.o: src/%.cpp
	@mkdir -p $(BD)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@
-include $(wildcard $(BD)/*.d)
