# Derleyici
CXX = g++

# Bayraklar: include klasörünü gör, tüm uyarıları göster
CXXFLAGS = -Iinclude -Wall

# Kütüphaneler: lib klasörünü gör ve SDL2 kütüphanelerini bağla
LDFLAGS = -Llib -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

all:
	$(CXX) $(CXXFLAGS) src/main.cpp -o bin/frogger $(LDFLAGS)

# Derleme işlemi
all:
	$(CXX) $(CXXFLAGS) src/main.cpp -o bin/frogger $(LDFLAGS)