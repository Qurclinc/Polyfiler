ifeq ($(OS),Windows_NT)
    MKDIR=mkdir
    RMDIR=rmdir /S /Q
	BINARY_NAME=polyfiler-cli.exe
else
    MKDIR=mkdir -p
    RMDIR=rm -rf
	BINARY_NAME=polyfiler-cli
endif

CC=g++
CFLAGS=-c -Wall -std=c++20
LDFLAGS=
BUILD_DIR=build
DIST_DIR=../bin
SOURCES=main.cpp polyfiler.cpp settings.cpp stb_impl.cpp
OBJECTS=$(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
EXECUTABLE=$(BUILD_DIR)/$(BINARY_NAME)

all: $(EXECUTABLE)

$(BUILD_DIR):
	$(MKDIR) $(BUILD_DIR)


$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(EXECUTABLE): $(OBJECTS) 
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@

clean:
	$(RMDIR) $(BUILD_DIR)
