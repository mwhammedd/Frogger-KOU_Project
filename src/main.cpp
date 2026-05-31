#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h> 
#include <SDL2/SDL_ttf.h>   
#include <SDL2/SDL_mixer.h> 
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib> 
#include <ctime>   

using namespace std;

// Ekran boyutlarını sabit olarak tanımlamak ileride işini kolaylaştırır
const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;

int main(int argc, char* argv[]) {
    ///////// 1. TÜM SİSTEMLERİ BAŞLAT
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
    // Pencereyi oluştur /////TAM EKRAN OLARAK AÇILMA EKLENDI.
    SDL_Window* window = SDL_CreateWindow("Frogger", 
                                          SDL_WINDOWPOS_CENTERED, 
                                          SDL_WINDOWPOS_CENTERED, 
                                          SCREEN_WIDTH, 
                                          SCREEN_HEIGHT, 
                                          SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN_DESKTOP);
    
    // Çiziciyi oluştur
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    // ÖNEMLİ: Çözünürlüğü tam ekrana göre bozmadan otomatik ölçekle...
    SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);

    int yuksekSkor = 0;   //en yüksek skoru tutacak değişken
        ifstream oku("rekor.txt");
        if (oku.is_open()) {
            oku >> yuksekSkor;
            oku.close();
        }


    ///////// 2. OYUN NESNELERİNİ TANIMLA
    
    const int SATIR_YUKSEKLIGI = 60; // Her bir şeridin/satırın yüksekliği
    
    // Kurbağamızı (şimdilik yeşil bir kare) oluşturuyoruz
    SDL_Rect frog;
    frog.w = 55;
    frog.h = 55;
    //Kurbağanın başlangıç pozisyonu ekranın ortası ve en alt şeritte olacak şekilde ayarlla
    frog.y = 540 + 5; 
    frog.x = (SCREEN_WIDTH / 2) - (frog.w / 2); // Yatayda ortala

    SDL_Rect bomba = {0, 15, 40, 40}; // Y=15 (En üstteki yeşil şeridin ortası) bomba eklenecek kutu
    bool isBombaActive = false;
    Uint32 sonBombaZamani = SDL_GetTicks();

    // --- ARABALAR İÇİN MATEMATİKSEL LEVEL TASARIMI ---
    const int ARABA_SAYISI = 10; 
    SDL_Rect arabalar[ARABA_SAYISI];
    int arabaHizlari[ARABA_SAYISI];
    SDL_Color arabaRenkleri[ARABA_SAYISI]; // YENİ: Renkleri tutacağımız dizi

    // 1. Şerit (y=480) - 2 araba (Ekranı 2'ye böldük)
    arabalar[0] = {50, 480, 100, 40};  arabaHizlari[0] = 3; arabaRenkleri[0] = {255, 50, 50, 255};
    arabalar[1] = {(SCREEN_WIDTH / 2) + 50, 480, 100, 40}; arabaHizlari[1] = 3; arabaRenkleri[1] = {255, 255, 0, 255}; 

    // 2. Şerit (y=420) - 3 araba (Ekranı 3'e böldük)
    arabalar[2] = {50, 420, 100, 40}; arabaHizlari[2] = -2; arabaRenkleri[2] = {50, 255, 50, 255};
    arabalar[3] = {(SCREEN_WIDTH / 3) + 50, 420, 100, 40}; arabaHizlari[3] = -2; arabaRenkleri[3] = {255, 255, 0, 255};
    arabalar[4] = {2 * (SCREEN_WIDTH / 3) + 50, 420, 100, 40}; arabaHizlari[4] = -2; arabaRenkleri[4] = {255, 50, 50, 255};

    // 3. Şerit (y=360) - 2 araba
    arabalar[5] = {150, 360, 100, 40}; arabaHizlari[5] = 4; arabaRenkleri[5] = {50, 255, 50, 255};
    arabalar[6] = {(SCREEN_WIDTH / 2) + 150, 360, 100, 40}; arabaHizlari[6] = 4; arabaRenkleri[6] = {255, 50, 50, 255};

    // 4. Şerit (y=300) - 3 araba
    arabalar[7] = {0, 300, 100, 40};   arabaHizlari[7] = -3; arabaRenkleri[7] = {50, 255, 50, 255};
    arabalar[8] = {(SCREEN_WIDTH / 3), 300, 100, 40};  arabaHizlari[8] = -3; arabaRenkleri[8] = {50, 50, 255, 255};
    arabalar[9] = {2 * (SCREEN_WIDTH / 3), 300, 100, 40};  arabaHizlari[9] = -3; arabaRenkleri[9] = {255, 255, 0, 255};


    
// --- KÜTÜKLER İÇİN MATEMATİKSEL LEVEL TASARIMI ---
    const int KUTUK_SAYISI = 9; 
    SDL_Rect kutukler[KUTUK_SAYISI];
    int kutukHizlari[KUTUK_SAYISI];

    // 1. Şerit (y=190) - 3 kütük
    kutukler[0] = {0, 190, 150, 40};   kutukHizlari[0] = 2;
    kutukler[1] = {(SCREEN_WIDTH / 3), 190, 150, 40}; kutukHizlari[1] = 2;
    kutukler[2] = {2 * (SCREEN_WIDTH / 3), 190, 150, 40}; kutukHizlari[2] = 2;

    // 2. Şerit (y=130) - 3 UZUN kütük 
    kutukler[3] = {50, 130, 200, 40}; kutukHizlari[3] = -3;
    kutukler[4] = {(SCREEN_WIDTH / 3) + 50, 130, 200, 40}; kutukHizlari[4] = -3;
    kutukler[5] = {2 * (SCREEN_WIDTH / 3) + 50, 130, 200, 40}; kutukHizlari[5] = -3; 

    // 3. Şerit (y=70) - 3 KISA kütük
    kutukler[6] = {20, 70, 100, 40};   kutukHizlari[6] = 4;
    kutukler[7] = {(SCREEN_WIDTH / 3) + 20, 70, 100, 40};  kutukHizlari[7] = 4;
    kutukler[8] = {2 * (SCREEN_WIDTH / 3) + 20, 70, 100, 40};  kutukHizlari[8] = 4;

    
    bool running = true;
    SDL_Event event;

        // --- GÖRSEL YÜKLEME BÖLÜMÜ ---

    // 1. Kurbağa Görseli
    SDL_Surface* kurbagaYuzeyi = IMG_Load("assets/kurbaga.png");
    if (!kurbagaYuzeyi) {
        cout << "Kurbağa resmi yüklenemedi! Hata: " << IMG_GetError() << endl;
    }
    SDL_Texture* kurbagaDokusu = SDL_CreateTextureFromSurface(renderer, kurbagaYuzeyi);
    SDL_FreeSurface(kurbagaYuzeyi); // RAM'de yer kaplamasın diye yüzeyi hemen temizliyoruz

    // 2. Araba Görseli
    SDL_Surface* arabaYuzeyi = IMG_Load("assets/araba.png");
    if (!arabaYuzeyi) {
        cout << "Araba resmi yüklenemedi! Hata: " << IMG_GetError() << endl;
    }
    SDL_Texture* arabaDokusu = SDL_CreateTextureFromSurface(renderer, arabaYuzeyi);
    SDL_FreeSurface(arabaYuzeyi); // Yüzeyi temizle

    // 3. Kütük Görseli   
    SDL_Surface* kutukYuzeyi = IMG_Load("assets/kutuk.png");
    if (!kutukYuzeyi) {
        cout << "Kutuk resmi yuklenemedi! Hata: " << IMG_GetError() << endl;
    }
    SDL_Texture* kutukDokusu = SDL_CreateTextureFromSurface(renderer, kutukYuzeyi);
    SDL_FreeSurface(kutukYuzeyi);

    // 4. Bomba Görseli
    SDL_Surface* bombaYuzeyi = IMG_Load("assets/bomb.png");
    SDL_Texture* bombaDokusu = SDL_CreateTextureFromSurface(renderer, bombaYuzeyi);
    SDL_FreeSurface(bombaYuzeyi);
    
    //Başlangıç değerleri
    int can = 3; 
    int level = 1; // 1. seviyeden başla
    int skor = 0; 
    int maxSure = 30; 
    int kalanSure = maxSure; // YENİ: kalanSure'yi artık en tepede tanımlıyoruz hata vermesin.
    // --- ZAMAN DEĞİŞKENLERİ (Burada olmalı!) ---
    Uint32 baslangicZamani = SDL_GetTicks(); 
    Uint32 pauseBaslangicZamani = 0;
    bool isGameOver = false;
    bool isPaused = false; // Oyun başta duraklatılmamış olsun.
    double frogAngle = 0.0; //Kurbağa yukarı bakıyor 0 derece (başlangıç)



    // --- YAZI (TEXT) YÜKLEME BÖLÜMÜ ---
    TTF_Font* font = TTF_OpenFont("assets/font.ttf", 64); // 64 font boyutu
    if (!font) {
        cout << "Font yuklenemedi! Hata: " << TTF_GetError() << endl;
    }

    SDL_Color kirmiziRenk = {255, 0, 0, 255}; 
    SDL_Surface* yaziYuzeyi = TTF_RenderText_Solid(font, "GAME OVER", kirmiziRenk);
    SDL_Texture* yaziDokusu = SDL_CreateTextureFromSurface(renderer, yaziYuzeyi);
    SDL_FreeSurface(yaziYuzeyi);

    // Yazının ekrandaki boyutu ve konumu 
    SDL_Rect yaziKutusu;
    yaziKutusu.w = 500;
    yaziKutusu.h = 120;
    yaziKutusu.x = (SCREEN_WIDTH / 2) - (yaziKutusu.w / 2);
    yaziKutusu.y = (SCREEN_HEIGHT / 2) - (yaziKutusu.h / 2);

        //Bilgilendirme Alt Yazısı
    SDL_Color beyazRenk = {255, 255, 255, 255}; // Beyaz renk
    SDL_Surface* altYaziYuzeyi = TTF_RenderText_Solid(font, "R - Yeniden Oyna  |  ESC - Cikis", beyazRenk);
    SDL_Texture* altYaziDokusu = SDL_CreateTextureFromSurface(renderer, altYaziYuzeyi);
    SDL_FreeSurface(altYaziYuzeyi);

    // Alt yazının ekrandaki boyutu ve konumu
    SDL_Rect altYaziKutusu;
    altYaziKutusu.w = 400; // Genişliği GAME OVER'dan biraz daha dar
    altYaziKutusu.h = 40;  // Yüksekliği (Puntosu) daha küçük
    altYaziKutusu.x = (SCREEN_WIDTH / 2) - (altYaziKutusu.w / 2);
    // Y koordinatını GAME OVER kutusunun hemen altına (y + h + 20 px boşluk) sabitliyoruz
    altYaziKutusu.y = yaziKutusu.y + yaziKutusu.h + 20;
    
    
    
    
    // --- SES SİSTEMİ (SDL_MIXER) BAŞLATMA VE YÜKLEME ---
    // Frekans: 44100 (CD Kalitesi), Format: Default, Kanal: 2 (Stereo), Chunk Size: 2048
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        cout << "SDL_mixer baslatilamadi! Hata: " << Mix_GetError() << endl;
    }

    // Ses dosyalarını belleğe al (Mix_Chunk kısa efektler için kullanılır)
    Mix_Chunk* ziplamaSesi = Mix_LoadWAV("assets/jump.wav");
    Mix_Chunk* kazaSesi = Mix_LoadWAV("assets/crash.wav");
    Mix_Chunk* suSesi = Mix_LoadWAV("assets/splash.wav");
    Mix_Chunk* levelSesi = Mix_LoadWAV("assets/levelup.wav");
    Mix_Chunk* sureBittiSesi = Mix_LoadWAV("assets/timeout.wav");
    Mix_Chunk* patlamaSesi = Mix_LoadWAV("assets/bomb.wav");


    // Yükleme kontrolü
    if (!ziplamaSesi || !kazaSesi || !suSesi || !levelSesi) {
        cout << "Ses dosyalari bulunamadi! Hata: " << Mix_GetError() << endl;
    }
    if (!patlamaSesi) {
        cout << "Bomba sesi yuklenemedi! Hata: " << Mix_GetError() << endl;
    }

    srand(time(0)); // Rastgele sayı üreticisini başlat (bomba için).
    ///////// 3. ANA OYUN DÖNGÜSÜ
    while (running) {
        // --- INPUT (Girdileri İşle) ---
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            
           // Tuş basışlarını yakala
            if (event.type == SDL_KEYDOWN) {
                
                // 1. DURUM: OYUN DEVAM EDİYORSA
                if (!isGameOver) {
                    switch (event.key.keysym.sym) {
                        case SDLK_UP:    frog.y -= SATIR_YUKSEKLIGI; frogAngle = 0.0;Mix_PlayChannel(-1, ziplamaSesi, 0); break; //Yukarı 0 derece //ses efekti ekle.
                        case SDLK_DOWN:  frog.y += SATIR_YUKSEKLIGI; frogAngle = 180.0;Mix_PlayChannel(-1, ziplamaSesi, 0); break; //Aşağı 180 derece
                        case SDLK_LEFT:  frog.x -= 60; frogAngle = 270.0; Mix_PlayChannel(-1, ziplamaSesi, 0); break; //Sola 270 derece
                        case SDLK_RIGHT: frog.x += 60; frogAngle = 90.0; Mix_PlayChannel(-1, ziplamaSesi, 0); break; //Sağa 90 derece
                        case SDLK_ESCAPE: running = false; break; 
                        case SDLK_p: //DURAKLATMA TUŞU EKLENDİ (P harfi)
                        if (!isGameOver) { // Oyun bitmişse duraklatmanın anlamı yok
                            isPaused = !isPaused; // true ise false, false ise true yap (Toggle)
                            if (isPaused) {
                                cout << "Oyun Duraklatildi." << endl;
                                pauseBaslangicZamani = SDL_GetTicks(); // Duraklama başladığı zamanı kaydet
                            } else {
                                Uint32 pauseSuresi = SDL_GetTicks() - pauseBaslangicZamani;// Duraklama süresini hesapla
                                baslangicZamani += pauseSuresi; // Oyun devam ettiğinde süreyi kaydır
                                cout << "Oyun Devam Ediyor." << endl;
                            }
                        }
                        break;
                    }
                } 
                // 2. DURUM: OYUN BİTTİYSE (GAME OVER EKRANI)
                else {
                    // Sadece çıkışa (ESC) veya Yeniden Başlatmaya (R) izin ver
                    if (event.key.keysym.sym == SDLK_ESCAPE) {
                        running = false;
                    }
                    else if (event.key.keysym.sym == SDLK_r) {
                        // --- RESTART (YENİDEN BAŞLATMA) AYARLARI ---
                        isGameOver = false;
                        can = 3;
                        frog.x = (SCREEN_WIDTH / 2) - (frog.w / 2);
                        frog.y = 545;
                        frogAngle = 0.0;
                        level = 1; // Seviye sıfırla.
                        skor = 0;  // Skor sıfırla.
                        baslangicZamani = SDL_GetTicks(); // Sayacı sıfırla.
                        maxSure = 30; // Süreyi yeniden 30 saniye yap.
                    }
                }
            }
        } 

                            // --- UPDATE (Mantıksal Güncellemeler) ---
        
        // Eğer oyun bitmediyse (!isGameOver) hareket ve kontrollere izin ver
        if (!isGameOver) {
            
            // 1. Kurbağa Ekran Sınır Kontrolü (Boundary Check)
            if (frog.x < 0) frog.x = 0;
            if (frog.x + frog.w > SCREEN_WIDTH) frog.x = SCREEN_WIDTH - frog.w;
            if (frog.y < 5) frog.y = 5; 
            if (frog.y > 545) frog.y = 545; 
            
            if (!isGameOver && !isPaused) { // Sadece oyun bitmemişse VE duraklatılmamışsa hareket et
                            
            // --- SÜRE HESAPLAMASI ---
            // Buradaki süre mantığını da bu bloğun içine al ki durunca zaman da dursun!

            // --- SÜRE MANTIĞI ---
                    int gecenSaniye = (SDL_GetTicks() - baslangicZamani) / 1000;
                    kalanSure = maxSure - gecenSaniye;

                    if (kalanSure <= 0) {
                        Mix_PlayChannel(-1, sureBittiSesi, 0); // Süre bitti sesi çal.
                        can--; // Süre biterse 1 can gider
                        
                        if (can > 0) {
                            // Canı varsa başlangıca at ve süreyi sıfırla
                            frog.x = (SCREEN_WIDTH / 2) - (frog.w / 2);
                            frog.y = 545;
                            baslangicZamani = SDL_GetTicks(); // Süreyi yeniden başlat!
                            cout << "Zaman Tukendi! Kalan Can: " << can << endl;
                        } else {
                            cout << "--- GAME OVER! ZAMAN TUKENDI ---" << endl;
                            isGameOver = true;

                                
                        }
                    }
                    
            // ==========================================
            // 6. BOMBA MANTIĞI (Çıkış ve Kaybolma)
            // ==========================================
            Uint32 suankiZaman = SDL_GetTicks();
            
            if (!isBombaActive) {
                // Eğer bomba yoksa, 4 saniyede bir çıkma ihtimalini kontrol et
                if (suankiZaman - sonBombaZamani > 4000) { 
                    isBombaActive = true;
                    sonBombaZamani = suankiZaman;
                    
                    // Bombayı bitiş çizgisinde (Y=15) rastgele bir X konumuna yerleştir
                    // X konumu 0 ile (Ekran Genişliği - Bomba Genişliği) arasında olsun
                    bomba.x = rand() % (SCREEN_WIDTH - bomba.w); 
                }
            } else {
                // Eğer bomba aktifse, 3 saniye sonra kaybolsun
                if (suankiZaman - sonBombaZamani > 3000) {
                    isBombaActive = false;
                    sonBombaZamani = suankiZaman;
                }
            }

                // --- Bomba Çarpışma Kontrolü ---
                if (isBombaActive && SDL_HasIntersection(&frog, &bomba)) {
                    Mix_PlayChannel(-1, patlamaSesi, 0);                    
                    can--;
                    isBombaActive = false; // Çarpınca bomba patlar ve kaybolur
                    
                    if (can > 0) {
                        frog.x = (SCREEN_WIDTH / 2) - (frog.w / 2);
                        frog.y = 545;
                        baslangicZamani = SDL_GetTicks(); 
                        cout << "BOOOM! Bombaya bastin! Kalan Can: " << can << endl;
                    } else {
                        cout << "--- GAME OVER! BOMBAYLA PATLADIN ---" << endl;
                        isGameOver = true;
                    }
                }
                        
            // ==========================================
            // 2. ARABA HAREKETİ VE ÇARPIŞMA KONTROLÜ
            // ==========================================
            for(int i = 0; i < ARABA_SAYISI; i++) {
                // Hareket ettir
                arabalar[i].x += arabaHizlari[i];
                
                // SAĞA gidenler için kontrol
                if (arabaHizlari[i] > 0 && arabalar[i].x > SCREEN_WIDTH) {
                    arabalar[i].x = -arabalar[i].w; 
                }
                // SOLA gidenler için kontrol
                else if (arabaHizlari[i] < 0 && arabalar[i].x < -arabalar[i].w) {
                    arabalar[i].x = SCREEN_WIDTH;
                }

                // Kurbağa ile Çarpışma Kontrolü
                if (SDL_HasIntersection(&frog, &arabalar[i])) {
                    can--; // Canı 1 azalt
                    Mix_PlayChannel(-1, kazaSesi, 0); // Kaza efektini çal
                    
                    if (can > 0) {
                        frog.x = (SCREEN_WIDTH / 2) - (frog.w / 2);
                        frog.y = 545;
                        baslangicZamani = SDL_GetTicks(); // Sayacı sıfırla
                        cout << "Güm! Kalan Can: " << can << endl;
                    } 
                    else {
                        cout << "--- GAME OVER! ---" << endl;
                        isGameOver = true; 
                    }
                }
            } // <--- ARABA DÖNGÜSÜ BURADA BİTER!


            // ==========================================
            // 3. KÜTÜK HAREKETİ
            // ==========================================
            for(int i = 0; i < KUTUK_SAYISI; i++) {
                // Kütüğü hızı kadar kaydır 
                kutukler[i].x += kutukHizlari[i];
                
                // SAĞA giden kütükler ekranı geçerse sola ışınla
                if (kutukHizlari[i] > 0 && kutukler[i].x > SCREEN_WIDTH) {
                    kutukler[i].x = -kutukler[i].w; 
                }
                // SOLA giden kütükler ekranı geçerse sağa ışınla
                else if (kutukHizlari[i] < 0 && kutukler[i].x < -kutukler[i].w) {
                    kutukler[i].x = SCREEN_WIDTH;
                }
            } // <--- KÜTÜK DÖNGÜSÜ BURADA BİTER!


            // ==========================================
            // 4. NEHİR MANTIĞI (Sürüklenme ve Boğulma)
            // ==========================================
            if (frog.y < 240 && frog.y > 50) {
                bool kutugunUstunde = false;
                int suruklenmeHizi = 0;

                // Kurbağa herhangi bir kütüğe değiyor mu kontrol et
                for(int i = 0; i < KUTUK_SAYISI; i++) {
                    if (SDL_HasIntersection(&frog, &kutukler[i])) {
                        
                        int tolerans = 15; // 15 piksellik dışarı taşma payı 
                        bool soldanIceride = (frog.x + tolerans) >= kutukler[i].x;
                        bool sagdanIceride = (frog.x + frog.w - tolerans) <= (kutukler[i].x + kutukler[i].w);
                        
                        if (soldanIceride && sagdanIceride) {
                            kutugunUstunde = true;
                            suruklenmeHizi = kutukHizlari[i];
                            break; 
                        }
                    }
                }

                if (kutugunUstunde) {
                    // Kütüğün üstündeyse sürükle
                    frog.x += suruklenmeHizi;
                } 
                else {
                    // Boğulma
                    can--;
                    Mix_PlayChannel(-1, suSesi, 0); // Suya düşme efekti
                    if (can > 0) {
                        frog.x = (SCREEN_WIDTH / 2) - (frog.w / 2);
                        frog.y = 545;
                        cout << "Cumburlop! Suya dustun. Kalan Can: " << can << endl;
                    } else {
                        cout << "--- GAME OVER! ---" << endl;
                        isGameOver = true;
                    }
                }
            } // <--- NEHİR BLOĞU BURADA BİTER!


            // ==========================================
            // 5. KAZANMA DURUMU (Level Up)
            // ==========================================
            if (frog.y <= 60) {
                level++;
                skor += 100; // Her karşıya geçişte 100 puan ekle
                Mix_PlayChannel(-1, levelSesi, 0); // level atlama efekti
                baslangicZamani = SDL_GetTicks(); // Yeni level için sayacı sıfırla
                maxSure = 30; // Her level için süreyi yeniden 30 saniye yap
                cout << "*** TEBRIKLER! LEVEL " << level << " ***" << endl;
                
                // Kurbağayı başlangıca ışınla
                frog.x = (SCREEN_WIDTH / 2) - (frog.w / 2);
                frog.y = 545;
                frogAngle = 0.0;

                // Arabaları hızlandır
                for(int i = 0; i < ARABA_SAYISI; i++) {
                    if (arabaHizlari[i] > 0) arabaHizlari[i] += 1;
                    else arabaHizlari[i] -= 1;
                }
                
                // Kütükleri hızlandır
                for(int i = 0; i < KUTUK_SAYISI; i++) {
                    if (kutukHizlari[i] > 0) kutukHizlari[i] += 1;
                    else kutukHizlari[i] -= 1;
                }
                
                if (skor > yuksekSkor) {
                    yuksekSkor = skor;
                    ofstream yaz("rekor.txt");
                    if (yaz.is_open()) {
                        yaz << yuksekSkor;
                        yaz.close();
                    }
                }

            } // <--- KAZANMA BLOĞU BURADA BİTER!

        } // <--- (!isGameOver) BLOĞU BURADA BİTER
    } 
        
                    // --- DRAW (Çizim İşlemleri) ---
        
        // 1. Ekranı Temizle
        SDL_SetRenderDrawColor(renderer, 10, 10, 30, 255); // KOYU Lacivert arka plan
        SDL_RenderClear(renderer);
        
        //2. Yolları (şeritleri) ve güvenli bölgeleriçiz
        // En Üst Zafer Şeridi (Satır 0 -> Y: 0)
        SDL_Rect ustKaldirim = {0, 0, SCREEN_WIDTH, SATIR_YUKSEKLIGI};
        SDL_SetRenderDrawColor(renderer, 0, 100, 0, 255); // Koyu Yeşil
        SDL_RenderFillRect(renderer, &ustKaldirim);

        // İleride eklenecek olan Nehir Alanı (Satır 1, 2, 3 -> Y: 60 - 240 arası)
        SDL_Rect nehirAlani = {0, 60, SCREEN_WIDTH, SATIR_YUKSEKLIGI * 3};
        SDL_SetRenderDrawColor(renderer, 0, 0, 120, 255); // Mavi Nehir Yatağı
        SDL_RenderFillRect(renderer, &nehirAlani);

        // Orijinal Orta Kaldırım (Satır 4 -> Y: 240)
        SDL_Rect ortaKaldirim = {0, 240, SCREEN_WIDTH, SATIR_YUKSEKLIGI};
        SDL_SetRenderDrawColor(renderer, 100, 0, 100, 255); // Mor renkli güvenli kaldırım
        SDL_RenderFillRect(renderer, &ortaKaldirim);

        // Karayolu Şeritleri Arka Planı (Satır 5, 6, 7, 8 -> Y: 300 - 540 arası)
        SDL_Rect asfalt = {0, 300, SCREEN_WIDTH, SATIR_YUKSEKLIGI * 4};
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255); // Gri asfalt
        SDL_RenderFillRect(renderer, &asfalt);

        // Başlangıç Kaldırımı (Satır 9 -> Y: 540)
        SDL_Rect altKaldirim = {0, 540, SCREEN_WIDTH, SATIR_YUKSEKLIGI};
        SDL_SetRenderDrawColor(renderer, 100, 0, 100, 255); // Mor renkli başlangıç kaldırımı
        SDL_RenderFillRect(renderer, &altKaldirim);

        // 3. Arabaları Çiz (Eski SDL_RenderFillRect yerine)
            for(int i = 0; i < ARABA_SAYISI; i++) {
        SDL_SetTextureColorMod(arabaDokusu, arabaRenkleri[i].r, arabaRenkleri[i].g, arabaRenkleri[i].b);//ARABA renklerini dokulara uygulama
        if (arabaHizlari[i] < 0) {
            // Sola giden arabayı yatayda ters çevirerek çiz (Görsel sola baksın)
            SDL_RenderCopyEx(renderer, arabaDokusu, NULL, &arabalar[i], 0, NULL, SDL_FLIP_HORIZONTAL);
        } else {
            // Sağa giden arabayı düz çiz
            SDL_RenderCopy(renderer, arabaDokusu, NULL, &arabalar[i]);
        }
        SDL_SetTextureColorMod(arabaDokusu, 255, 255, 255);// Renk modunu sıfırla, diğer arabalar etkilenmesin
    }
        // 4. Kütükleri Çiz
            for(int i = 0; i < KUTUK_SAYISI; i++) {
            SDL_RenderCopy(renderer, kutukDokusu, NULL, &kutukler[i]);
        }
        
        // 5.Bombayı Çiz (Sadece aktifse)
        if (isBombaActive) {
            SDL_RenderCopy(renderer, bombaDokusu, NULL, &bomba);
        }

        // 6. Kurbağayı Çiz (Eski SDL_RenderFillRect yerine)(Eski kod::SDL_RenderCopy ile SDL_RenderCopyEx değiştirdik açı için)
        // NULL: Görselin tamamı
        // &frog: Çizileceği hedef kutu
        // frogAngle: Dönme açısı
        // NULL: Dönme merkezi (NULL ise tam ortasından döner)
        // SDL_FLIP_NONE: Ekstra aynalama yapma
        SDL_RenderCopyEx(renderer, kurbagaDokusu, NULL, &frog, frogAngle, NULL, SDL_FLIP_NONE);

        //// 7.UI (Kullanıcı Arayüzü): Kalan canları sol alt köşeye çiz
        for (int c = 0; c < can; c++) {
            SDL_Rect canIkoni = {20 + (c * 60), SCREEN_HEIGHT - 55, 50, 50}; 
            SDL_RenderCopy(renderer, kurbagaDokusu, NULL, &canIkoni);
        }
                    // --- SKOR TABELASI (Dinamik Yazı) ---
                                //sağ alta taşındı.
                    string skorMetni = "SKOR: " + to_string(skor);
                    SDL_Surface* skorYuzeyi = TTF_RenderText_Solid(font, skorMetni.c_str(), {255, 255, 255, 255});
                    SDL_Texture* skorDokusu = SDL_CreateTextureFromSurface(renderer, skorYuzeyi);
                    
                    // Sağ alt köşe, Rekorun hemen üstü veya yanı
                    // X: Ekran genişliğinden kutu genişliğini çıkarıyoruz, Y: Alt şerit hizası
                    SDL_Rect skorKutusu = {SCREEN_WIDTH - 150, SCREEN_HEIGHT - 85, 130, 35}; 
                    SDL_RenderCopy(renderer, skorDokusu, NULL, &skorKutusu);
                    
                    SDL_FreeSurface(skorYuzeyi);//ram şişmemesi için yüzeyi hemen serbest bırak.
                    SDL_DestroyTexture(skorDokusu);

                    // --- REKOR TABELASI (En Sağ Alt) ---
                            string rekorMetni = "REKOR: " + to_string(yuksekSkor);
                            SDL_Surface* rekorYuzeyi = TTF_RenderText_Solid(font, rekorMetni.c_str(), {255, 215, 0, 255}); // Altın Sarısı
                            SDL_Texture* rekorDokusu = SDL_CreateTextureFromSurface(renderer, rekorYuzeyi);
                            
                            // Skora paralel veya tam altına (Y koordinatını can ikonlarıyla aynı hizaya aldık)
                            SDL_Rect rekorKutusu = {SCREEN_WIDTH - 150, SCREEN_HEIGHT - 45, 130, 35}; 
                            SDL_RenderCopy(renderer, rekorDokusu, NULL, &rekorKutusu);
                            
                            SDL_FreeSurface(rekorYuzeyi);
                            SDL_DestroyTexture(rekorDokusu);
                    
                // --- ESC ÇIKIŞ BİLGİSİ (Arayüz) ---
                        string escMetni = "ESC - Cikis";
                        
                        // 1. Metni yüzeye ve dokuya çevir (Gözü çok almasın diye açık gri yapabiliriz: 200, 200, 200)
                        SDL_Surface* escYuzeyi = TTF_RenderText_Solid(font, escMetni.c_str(), {200, 200, 200, 255});
                        SDL_Texture* escDokusu = SDL_CreateTextureFromSurface(renderer, escYuzeyi);
                        
                        // 2. Sol üst köşeye yerleştir
                        SDL_Rect escKutusu = {20, 15, 120, 30}; // X: 20, Y: 15, Genişlik: 120, Yükseklik: 30
                        SDL_RenderCopy(renderer, escDokusu, NULL, &escKutusu);
                        
                        // 3. önemlii: RAM şişmesin diye hemen sil. (Bu bilgi sürekli ekranda kalacak ama RAM'de yer kaplamasın).
                        SDL_FreeSurface(escYuzeyi);
                        SDL_DestroyTexture(escDokusu); 
                            
                // --- LEVEL TABELASI (sağ üste taşı..) ---
            string levelMetni = "LEVEL: " + to_string(level);
            
            // Level yazısını tatlı bir sarı tonunda yapabiliriz (255, 255, 0)
            SDL_Surface* levelYuzeyi = TTF_RenderText_Solid(font, levelMetni.c_str(), {255, 255, 0, 255});
            SDL_Texture* levelDokusu = SDL_CreateTextureFromSurface(renderer, levelYuzeyi);
            
            // Eskiden sürenin olduğu tepe noktasına yerleştiriyoruz
            SDL_Rect levelKutusu = {SCREEN_WIDTH - 150, 15, 130, 40}; 
            SDL_RenderCopy(renderer, levelDokusu, NULL, &levelKutusu);
            
            SDL_FreeSurface(levelYuzeyi);
            SDL_DestroyTexture(levelDokusu);
            
                // --- SÜRE TABELASI (Dinamik Yazı) ---
            string sureMetni = "SURE: " + to_string(kalanSure);
            
            // Zaman azalınca yazıyı kırmızı yap. Normalde beyaz, son 5 saniye kırmızı)
            SDL_Color sureRengi = {255, 255, 255, 255}; // Normalde Beyaz
            if (kalanSure <= 5) sureRengi = {255, 0, 0, 255}; // Son 5 saniye Kırmızı!

            SDL_Surface* sureYuzeyi = TTF_RenderText_Solid(font, sureMetni.c_str(), sureRengi);
            SDL_Texture* sureDokusu = SDL_CreateTextureFromSurface(renderer, sureYuzeyi);
            
            // Ekranın altına altına ortalayarak yerleştir
            SDL_Rect sureKutusu = {(SCREEN_WIDTH / 2) - 60, SCREEN_HEIGHT - 45, 120, 40}; 
            SDL_RenderCopy(renderer, sureDokusu, NULL, &sureKutusu);
            
            SDL_FreeSurface(sureYuzeyi);
            SDL_DestroyTexture(sureDokusu);                   
 
        ///7. Eğer oyun bittiyse yazıyı ekrana bas
        if (isGameOver) {
            SDL_RenderCopy(renderer, yaziDokusu, NULL, &yaziKutusu); // GAME OVER yazısı
            SDL_RenderCopy(renderer, altYaziDokusu, NULL, &altYaziKutusu); // Alt yazı
        }
        
        if (isPaused) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150); // Siyah ama yarı saydam
        SDL_Rect karartmaKutusu = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
        SDL_RenderFillRect(renderer, &karartmaKutusu);

        // "PAUSED" Yazısı
        string pauseMetni = "DURAKLATILDI - DEVAM ETMEK ICIN 'P'";
        SDL_Surface* pauseYuzeyi = TTF_RenderText_Solid(font, pauseMetni.c_str(), {255, 255, 255, 255});
        SDL_Texture* pauseDokusu = SDL_CreateTextureFromSurface(renderer, pauseYuzeyi);
        
        SDL_Rect pauseRect = {(SCREEN_WIDTH / 2) - 400, (SCREEN_HEIGHT / 2) - 25, 800, 50}; // Geniş bir kutu, ortalanmış
        SDL_RenderCopy(renderer, pauseDokusu, NULL, &pauseRect);
        
        SDL_FreeSurface(pauseYuzeyi);
        SDL_DestroyTexture(pauseDokusu);
    }
        // 8. Ekrana Yansıt
        SDL_RenderPresent(renderer);
        
        // 9. İşlemciyi yormamak için çok kısa bekleme (FPS sabitleme başlangıcı)
        SDL_Delay(16); // Yaklaşık 60 FPS
    }


       

    //////// 4. TEMİZLİK VE KAPANIŞ
    
    SDL_DestroyTexture(kurbagaDokusu);
    SDL_DestroyTexture(arabaDokusu);
    SDL_DestroyTexture(kutukDokusu);
    SDL_DestroyTexture(yaziDokusu);
    SDL_DestroyTexture(altYaziDokusu);        
    SDL_DestroyTexture(bombaDokusu);

    TTF_CloseFont(font);
    Mix_FreeChunk(ziplamaSesi);
    Mix_FreeChunk(kazaSesi);
    Mix_FreeChunk(suSesi);
    Mix_FreeChunk(levelSesi);
    Mix_FreeChunk(sureBittiSesi);
    Mix_FreeChunk(patlamaSesi);
    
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