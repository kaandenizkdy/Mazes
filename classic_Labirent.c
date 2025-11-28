#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define BOYUT 33 // Labirent boyutu (tek sayý olmalý)

// Yönler: Yukarý, Aþaðý, Sol, Sað
int dx[4] = {-2, 2, 0, 0};
int dy[4] = {0, 0, -2, 2};

typedef struct {
    int x, y;
} Nokta;

typedef struct {
    Nokta kuyruk[BOYUT * BOYUT];
    int boyut;
} Kuyruk;

void kuyruk_baslat(Kuyruk* k) {
    k->boyut = 0;
}

void kuyruk_ekle(Kuyruk* k, int x, int y) {
    k->kuyruk[k->boyut].x = x;
    k->kuyruk[k->boyut].y = y;
    k->boyut++;
}

Nokta kuyruk_sec(Kuyruk* k) {
    int index = rand() % k->boyut;
    Nokta secilen = k->kuyruk[index];
    k->kuyruk[index] = k->kuyruk[k->boyut - 1]; // Kuyruktan çýkar
    k->boyut--;
    return secilen;
}

bool gecerli_hamle(int x, int y, int labirent[BOYUT][BOYUT]) {
    return x > 0 && x < BOYUT - 1 && y > 0 && y < BOYUT - 1 && labirent[x][y] == 1;
}

void labirenti_olustur(int labirent[BOYUT][BOYUT]) {
    int i,j;
	for (i = 0; i < BOYUT; i++) {
        for (j = 0; j < BOYUT; j++) {
            labirent[i][j] = 1; // Tüm hücreler baþlangýçta "duvar"
        }
    }

    Kuyruk kuyruk;
    kuyruk_baslat(&kuyruk);

    srand(time(NULL));
    int baslangic_x = 1, baslangic_y = 1; // Baþlangýç noktasýný seç
    labirent[baslangic_x][baslangic_y] = 0; // Baþlangýç noktasý "yol"

    kuyruk_ekle(&kuyruk, baslangic_x, baslangic_y);

    while (kuyruk.boyut > 0) {
        Nokta mevcut = kuyruk_sec(&kuyruk);

        for (i = 0; i < 4; i++) {
            int yeni_x = mevcut.x + dx[i];
            int yeni_y = mevcut.y + dy[i];

            if (gecerli_hamle(yeni_x, yeni_y, labirent)) {
                labirent[yeni_x][yeni_y] = 0; // Yeni hücreyi "yol" yap
                labirent[mevcut.x + dx[i] / 2][mevcut.y + dy[i] / 2] = 0; // Aradaki hücreyi de "yol" yap
                kuyruk_ekle(&kuyruk, yeni_x, yeni_y);
            }
        }
    }
}

void ekrani_goster(int labirent[BOYUT][BOYUT], int oyuncu_x, int oyuncu_y, int bitis_x, int bitis_y, int can) {
    int i,j;// Önce üst çerçeveyi yaz
    for (i = 0; i < BOYUT * 2 + 3; i++) printf("-");
    printf("\n");

    for (i = 0; i < BOYUT; i++) {
        printf("|"); // Sol çerçeve
        for (j = 0; j < BOYUT; j++) {
            if (i == oyuncu_x && j == oyuncu_y)
                printf("\033[1;31mP \033[0m"); // Oyuncu (kýrmýzý)
            else if (i == bitis_x && j == bitis_y)
                printf("\033[1;32mB \033[0m"); // Bitiþ (yeþil)
            else if (labirent[i][j] == 1)
                printf("# "); // Duvar
            else if (labirent[i][j] == 2)
                printf("\033[1;34m. \033[0m"); // Geçilen yol (mavi)
            else
                printf(". "); // Yol
        }
        printf("|\n"); // Sað çerçeve
    }

    // Alt çerçeveyi yaz
    for (i = 0; i < BOYUT * 2 + 3; i++) printf("-");
    printf("\n");

    printf("Kalan Can: %d\n", can);
}

bool hamle_yap(int labirent[BOYUT][BOYUT], int* oyuncu_x, int* oyuncu_y, char hareket, int* can) {
    int yeni_x = *oyuncu_x;
    int yeni_y = *oyuncu_y;

    switch (hareket) {
        case 'W': 
        case 'w': yeni_x--; break;
        case 'A': 
        case 'a': yeni_y--; break;
        case 'S': 
        case 's': yeni_x++; break;
        case 'D': 
        case 'd': yeni_y++; break;
        default: 
            printf("Geçersiz hareket! W, A, S veya D tuþlarýný kullanýn.\n");
            return false;
    }

    if (yeni_x < 0 || yeni_x >= BOYUT || yeni_y < 0 || yeni_y >= BOYUT || labirent[yeni_x][yeni_y] == 1) {
        printf("Bu tarafa hareket edemezsiniz!\n");
        (*can)--; // Can azalt
        if (*can <= 0) {
            printf("Maalesef, tüm canlarýnýzý kaybettiniz. Oyun bitti!\n");
            exit(0);
        }
        return false;
    }

    labirent[*oyuncu_x][*oyuncu_y] = 2; // Geçilen yolu iþaretle
    *oyuncu_x = yeni_x;
    *oyuncu_y = yeni_y;
    return true;
}

int main() {
    int labirent[BOYUT][BOYUT];
    labirenti_olustur(labirent);

    int oyuncu_x = 1, oyuncu_y = 1;
    int bitis_x = BOYUT - 2, bitis_y = BOYUT - 2;
    int hamle_sayisi = 0; // Hamle sayýcý
    int can = 5; // Oyuncunun caný

    labirent[oyuncu_x][oyuncu_y] = 0; // Oyuncu baþlangýç noktasý
    labirent[bitis_x][bitis_y] = 0;  // Bitiþ noktasý

    printf("Labirent Kaçýþ Oyunu Baþlýyor!\n");

    while (1) {
        ekrani_goster(labirent, oyuncu_x, oyuncu_y, bitis_x, bitis_y, can);

        if (oyuncu_x == bitis_x && oyuncu_y == bitis_y) {
            printf("Tebrikler! Bitiþ noktasýna ulaþtýn.\n");
            printf("Toplam hamle sayýnýz: %d\n", hamle_sayisi);
            break;
        }

        printf("Hareket (W/A/S/D): ");
        char hareket;
        scanf(" %c", &hareket);

        if (hamle_yap(labirent, &oyuncu_x, &oyuncu_y, hareket, &can)) {
            hamle_sayisi++; // Geçerli bir hamle yapýldýysa sayýyý arttýr
        }
    }

    return 0;
}

