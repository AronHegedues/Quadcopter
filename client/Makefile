.PHONY: all clean

CXX ?= g++
CXXSTD ?= -std=c++20

HEADER_PATH ?= includes
SOURCE_PATH ?= src
TESTS_PATH ?= tests
MAIN_PATH ?= $(SOURCE_PATH)/main.cpp

GENERAL_FLAGS ?= $(CXXSTD) -O3 -Wall -Wextra -Wpedantic -lSDL3
SANITIZER_FLAGS ?= -fsanitize=address -fsanitize=undefined -fsanitize=leak -fanalyzer 
DEBUG_FLAGS ?= $(CXXSTD) -O0 -g -lSDL3

SRC := $(filter-out $(MAIN_PATH), $(wildcard $(SOURCE_PATH)/*.cpp))
INCLUDES := $(wildcard $(HEADER_PATH)/*.hpp)
OBJECTS = $(SRC) $(INCLUDES)

all: client_main

client_main: $(OBJECTS) $(MAIN_PATH)
	$(CXX) -I $(HEADER_PATH) -o $@ $^ $(GENERAL_FLAGS) 

client_sanitized: $(OBJECTS) $(MAIN_PATH)
	$(CXX) -I $(HEADER_PATH) -o $@ $^ $(GENERAL_FLAGS) $(SANITIZER_FLAGS) 

client_debug_sanitized: $(OBJECTS) $(MAIN_PATH)
	$(CXX) -I $(HEADER_PATH) -o $@ $^ $(SANITIZER_FLAGS) $(DEBUG_FLAGS) 

client_debug: $(OBJECTS) $(MAIN_PATH)
	$(CXX) -I $(HEADER_PATH) -o $@ $^ $(DEBUG_FLAGS)

clean:
	rm -f *.o client_main client_sanitized client_debug