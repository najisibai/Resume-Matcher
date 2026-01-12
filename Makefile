CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
SRC_DIR  = src
OBJ_DIR  = obj

SOURCES  = $(SRC_DIR)/main.cpp \
           $(SRC_DIR)/Parser.cpp \
           $(SRC_DIR)/Matcher.cpp \
           $(SRC_DIR)/Output.cpp

OBJECTS  = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

TARGET   = resume_matcher

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean