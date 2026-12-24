CXX=g++
CXXFLAGS=-std=c++20 -O3 -march=native -ffast-math -fopenmp -w
SCENES?=$(wildcard src/scenes/*.cpp)
SRC=$(wildcard src/engine/*.cpp) $(SCENES) src/main.cpp
BD?=build
OBJ=$(SRC:src/%.cpp=$(BD)/%.o)
BIN?=bin/miracles
$(BIN): $(OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $@ -lz
$(BD)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@
-include $(OBJ:.o=.d)
clean:
	rm -rf $(BD) bin
