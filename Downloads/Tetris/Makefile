# Nazwa pliku wyjściowego
TARGET = game

# Kompilator
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

# Automatyczne wykrywanie systemu operacyjnego
OS := $(shell uname -s)

# Domyślne ustawienia
INCLUDES =
LDFLAGS =
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Konfiguracja specyficzna dla macOS
ifeq ($(OS), Darwin)
    INCLUDES = -I/opt/homebrew/include
    LDFLAGS = -L/opt/homebrew/lib
    LIBS = -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
endif

# Konfiguracja dla Windowsa
ifneq (,$(findstring NT,$(OS)))
    LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
endif

# Wyszukiwanie wszystkich plików źródłowych w folderze src/
SRCS = $(wildcard src/*.cpp)

all: $(TARGET)

# GŁÓWNY TARGET (Kompilacja)
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) $(LDFLAGS) $(LIBS) -o $(TARGET)

clean:
	rm -f $(TARGET)