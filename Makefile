SRC_DIR = .
OBJ_DIR = obj
INC_DIR = .

EXEC = tp1.out
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Wformat-security -Wconversion -Werror -I$(INC_DIR)

all: $(EXEC)

$(EXEC): $(OBJECTS)
	$(CXX) $(OBJECTS) -o tp1.out
	@mkdir -p bin
	cp tp1.out bin/tp1.out
	
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)/*.o $(EXEC)

.PHONY: run
run: $(EXEC)
	@bash -c 'if [ -z "$(file)" ]; then echo "Usage: make run file=testCase01.txt"; exit 1; fi'
	@bash -c './$(EXEC) < "$(file)"'