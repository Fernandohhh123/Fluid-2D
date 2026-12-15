CXX = g++
CXXFLAGS = -Wall -Wextra
CXXSFFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

SRC = $(shell find src -name "*.cpp")
OBJ = $(patsubst src/%.cpp, obj/%.o, $(SRC))

TARGET = fluid2D

all: $(TARGET)

# Enlazado
$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(CXXSFFLAGS)

# Compilacion nativa al cpu
native: $(TARGET)
native: CXXFLAGS := -Wall -Wextra -O3 -march=native -mtune=native

# opciones de depuracion
debug: $(TARGET)
debug: CXXFLAGS := -Wall -Wextra -g -D_DEBUG_

# Regla de compilacion
obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) -c $(CXXFLAGS) $< -o $@

clean:
	rm -rf obj/ $(TARGET)

.PHONY: clean

# compilacion nativa al cpu
# g++ -O3 -march=native -mtune=native tu_programa.cpp -o tu_programa
