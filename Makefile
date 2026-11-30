CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinc

SRCS     := src/rpg.cpp \
            src/ui.cpp \
            src/equips.cpp \
            src/mobs.cpp \
            src/biomas.cpp \
            src/player.cpp \
            src/combat.cpp \
            src/save.cpp \
            src/game.cpp

BUILD_DIR := build

ifeq ($(OS),Windows_NT)
    TARGET   := $(BUILD_DIR)/rpg.exe
    LDFLAGS  := -static
    MKDIR    := if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
    RM       := if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
else
    TARGET   := $(BUILD_DIR)/rpg
    LDFLAGS  :=
    MKDIR    := mkdir -p $(BUILD_DIR)
    RM       := rm -rf $(BUILD_DIR)
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(MKDIR)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM)
