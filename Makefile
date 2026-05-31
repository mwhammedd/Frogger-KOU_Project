CXX = g++
CXXFLAGS = -Iinclude -Wall
LDFLAGS = -Llib -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

# Ana oyun hedefi (Terminalde 'make' yazınca çalışır)
all:
	$(CXX) $(CXXFLAGS) src/main.cpp -o bin/frogger $(LDFLAGS)

# Sandbox hedefi (Terminalde 'make sandbox' yazınca çalışır)
sandbox:
	$(CXX) $(CXXFLAGS) src/sandbox.cpp -o bin/sandbox_test $(LDFLAGS)

# Temizlik kuralı
clean:
	del /q bin\*.exe

# ... (Üst kısımdaki eski kodların aynı kalacak) ...

# Sandbox'ı hem derleyip hem çalıştırmak için
play-sandbox: sandbox
	./bin/sandbox_test

# Ana oyunu hem derleyip hem çalıştırmak için
play: all
	./bin/frogger	
	# ... 
	