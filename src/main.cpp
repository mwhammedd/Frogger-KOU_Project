#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h> 
#include <SDL2/SDL_ttf.h>   
#include <SDL2/SDL_mixer.h> 
#include <iostream>

using namespace std;

// Ekran boyutlarını sabit olarak tanımla
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

int main(int argc, char* argv[]) {
    // 1. TÜM SİSTEMLERİ BAŞLAT
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        cout << "SDL baslatilamadi: " << SDL_GetError() << endl;
        return -1;
    }

    // Ek kütüphaneleri başlat
    IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);
    TTF_Init();
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        cout << "SDL_mixer baslatilamadi!" << endl;
    }

    // Pencere ve Renderer oluştur
    SDL_Window* window = SDL_CreateWindow("Frogger Clone - Muhammed Emin Aksu", 
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
                                          SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // 2. OYUN NESNELERİNİ TANIMLA
    // Kurbağamızı oluşturuyoruz
    SDL_Rect frog;
    frog.w = 50;
    frog.h = 50;
    frog.x = SCREEN_WIDTH / 2 - frog.w / 2; // Yatayda ortala
    frog.y = SCREEN_HEIGHT - 70;            // En alt şeride koy
    
    const int ARABA_SAYISI = 3;
    SDL_Rect arabalar[ARABA_SAYISI];
    int arabaHizlari[ARABA_SAYISI] = {5 ,-4 ,6}; // Her araba farklı hızda olsun
    
    for(int i = 0; i < ARABA_SAYISI; i++) {
        arabalar[i].w = 100;
        arabalar[i].h = 50;
        // Her arabayı farklı bir şeride koyalım (Örn: 100px arayla)
        // i=0 -> 200, i=1 -> 300, i=2 -> 400 gibi
        arabalar[i].y = 200 + (i * 100); 

        // Birbirinin içinden geçmemeleri için başlangıçta araya mesafe koyuyoruz
        arabalar[i].x = -(i * 300); // Biri ekranın dışında beklesin, biri girsin
    }

    bool running = true;
    SDL_Event event;

    // 3. ANA OYUN DÖNGÜSÜ
    while (running) {
        // --- INPUT (Girdileri İşle) ---
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            
            // Tuş basışlarını yakala
            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:    frog.y -= 50; break;
                    case SDLK_DOWN:  frog.y += 50; break;
                    case SDLK_LEFT:  frog.x -= 50; break;
                    case SDLK_RIGHT: frog.x += 50; break;
                    case SDLK_ESCAPE: running = false; break; // ESC ile çıkış
                }
            }
        }

        // --- UPDATE (Mantıksal Güncellemeler) ---
        // Kurbağanın ekrandan dışarı çıkmasını engelle (Boundary Check)
        if (frog.x < 0) frog.x = 0;
        if (frog.x + frog.w > SCREEN_WIDTH) frog.x = SCREEN_WIDTH - frog.w;
        if (frog.y < 0) frog.y = 0;
        if (frog.y + frog.h > SCREEN_HEIGHT) frog.y = SCREEN_HEIGHT - frog.h;

       
       
        // Araba hareketi
       for(int i = 0; i < ARABA_SAYISI; i++) {
        // Hareket ettir
        arabalar[i].x += arabaHizlari[i];

        // Ekrandan çıkınca başa sar
        if (arabalar[i].x > SCREEN_WIDTH) {
            arabalar[i].x = -200;
        // Opsiyonel: Her seferinde hızı rastgele değişsin istersen (srand eklemeyi unutma)
            arabaHizlari[i] = (rand() % 5) + 3;
        }

            if (arabaHizlari[i] < 0 && arabalar[i].x < -arabalar[i].w) {
            arabalar[i].x = SCREEN_WIDTH; // Sola giden araba bitince sağdan başlasın
        }

        // Her bir araba için çarpışma kontrolü
        if (SDL_HasIntersection(&frog, &arabalar[i])) {
            frog.x = SCREEN_WIDTH / 2 - frog.w / 2;
            frog.y = SCREEN_HEIGHT - 70;
            cout << i + 1 << ". arabaya carptin!" << endl;
        }
    }

 

        // --- DRAW (Çizim İşlemleri) ---
        
        // 1. Ekranı Temizle
        SDL_SetRenderDrawColor(renderer, 0, 0, 50, 255); // Lacivert arka plan
        SDL_RenderClear(renderer);

        // 2. Kurbağayı Çiz
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // Yeşil renk
        SDL_RenderFillRect(renderer, &frog);

         //3. Arabaları çiz
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Kırmızı
    for(int i = 0; i < ARABA_SAYISI; i++) {
        SDL_RenderFillRect(renderer, &arabalar[i]);
    }
        // 4. Ekrana Yansıt
        SDL_RenderPresent(renderer);
        
        // İşlemciyi yormamak için çok kısa bekleme (FPS sabitleme başlangıcı)
        SDL_Delay(16); // Yaklaşık 60 FPS
    }

    // 4. TEMİZLİK VE KAPANIŞ
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    
    // Tüm eklentileri kapat
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}