CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
LDFLAGS = -lncurses -latomic
SRC = editor_model.cpp editor_view.cpp editor_controller.cpp char_transformer.cpp main.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = term_editor

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
    