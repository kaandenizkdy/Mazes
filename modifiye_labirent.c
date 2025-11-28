#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <windows.h>
#define SARI "\033[33m"
#define KIRMIZI "\033[31m"
#define YESIL "\033[32m"

#define SIFIRLA "\033[0m"

int dx[4] = {-2, 2, 0, 0};
int dy[4] = {0, 0, -2, 2};

typedef struct{
    int x, y;
    
}Nokta;

typedef struct{
    Nokta kuyruk[10000];
    int boyut;
}Kuyruk;

void kuyruk_baslat(Kuyruk* k){
    k->boyut = 0;
}

void kuyruk_ekle(Kuyruk* k, int x, int y){
    k->kuyruk[k->boyut].x = x;
    k->kuyruk[k->boyut].y = y;
    k->boyut++;
}

Nokta kuyruk_sec(Kuyruk* k){
    int index = rand() % k->boyut;
    Nokta secilen = k->kuyruk[index];
    k->kuyruk[index] = k->kuyruk[k->boyut - 1];
    k->boyut--;
    return secilen;
}

bool gecerli_hamle(int x, int y, int** labirent, int boyut){
    return x > 0 && x < boyut - 1 && y > 0 && y < boyut - 1 && labirent[x][y] == 1;
}

void labirenti_olustur(int** labirent, int boyut){
    int i, j;
    for (i = 0; i < boyut; i++) {
        for (j = 0; j < boyut; j++) {
            labirent[i][j] = 1;
        }
    }
    Kuyruk kuyruk;
    kuyruk_baslat(&kuyruk);
    srand(time(NULL));
    int baslangic_x = 1, baslangic_y = 1;
    labirent[baslangic_x][baslangic_y] = 0;
    kuyruk_ekle(&kuyruk, baslangic_x, baslangic_y);
    
    while (kuyruk.boyut > 0){
        Nokta mevcut = kuyruk_sec(&kuyruk);
        for (i = 0; i < 4; i++) {
            int yeni_x = mevcut.x + dx[i];
            int yeni_y = mevcut.y + dy[i];
            if (gecerli_hamle(yeni_x, yeni_y, labirent, boyut)) {
                labirent[yeni_x][yeni_y] = 0;
                labirent[mevcut.x + dx[i] / 2][mevcut.y + dy[i] / 2] = 0;
                kuyruk_ekle(&kuyruk, yeni_x, yeni_y);
            }
        }
    }
}
void ekrani_goster(int** labirent, int boyut, int oyuncu_x, int oyuncu_y, int bitis_x, int bitis_y, int can) {
    int i, j;
    for (i = 0; i < boyut * 2 + 3; i++) 
	printf("-");
    printf("\n");
    for (i = 0; i < boyut; i++){
        printf("|");
        for (j = 0; j < boyut; j++){
            if (labirent[i][j] == 1) {
                printf("%s#\033[0m ", SARI);
            } else if (i == oyuncu_x && j == oyuncu_y){
                printf("%sP\033[0m ", KIRMIZI);
            } else if (i == bitis_x && j == bitis_y){
                printf("%sB\033[0m ", YESIL);
            } else {
                printf("  ");
            }
        }
        printf("|\n");
    }
    for (i = 0; i < boyut * 2 + 3; i++) printf("-");
    printf("\n");
    printf("Kalan Can: %d\n", can);
}

bool hamle_yap(int** labirent, int boyut, int* oyuncu_x, int* oyuncu_y, char hareket, int* can, int* hamle_sayisi){
    int yeni_x = *oyuncu_x;
    int yeni_y = *oyuncu_y;
    
    switch (hareket){
        case 'W':
        case 'w': yeni_x--; break;
        case 'A':
        case 'a': yeni_y--; break;
        case 'S':
        case 's': yeni_x++; break;
        case 'D':
        case 'd': yeni_y++; break;
        default:
            printf("Gecersiz hareket! W, A, S veya D tuslarini kullanin.\n");
            return false;
    }
    if (yeni_x < 0 || yeni_x >= boyut || yeni_y < 0 || yeni_y >= boyut || labirent[yeni_x][yeni_y] == 1){
        printf("Bu tarafa hareket edemezsiniz!\n");
        (*can)--;
        if (*can <= 0){
            printf("Maalesef, tum canlarinizi kaybettiniz. Oyun bitti!\n");
            exit(0);
        }
        return false;
    }
    labirent[*oyuncu_x][*oyuncu_y] = 0;
    *oyuncu_x = yeni_x;
    *oyuncu_y = yeni_y;
    (*hamle_sayisi)++;
    
    if (*hamle_sayisi %(boyut / 2) == 0){
        (*can)--;
        printf("Labirentte fazla dolastiniz 1 can kaybettiniz :( \n");
        if (*can <= 0){
            printf("Maalesef, tum canlarinizi kaybettiniz. Oyun bitti!\n");
            exit(0);
        }
    }
    return true;
}
int main(){
    int i, boyut;
        printf("!!LABIRENTTEN KACIS!!\n");
        printf("Sureniz kisitli ve belli hamle sayisinda can kaybediyorsunuz\no yuzden dikkatli olun :)\n");
    while (1) { 
        printf("Labirentin boyutunu girin (minimum 5  ve tek sayi olmali): ");
        scanf("%d", &boyut);
        if (boyut >= 5 && boyut % 2 == 1) {
            break; 
        } else {
            printf("Gecersiz boyut! Labirent boyutu minimum 5 ve tek sayi olmali. Tekrar deneyin.\n");
        }
    }
    int** labirent = (int**)malloc(boyut * sizeof(int*));
    for (i = 0; i < boyut; i++){
        labirent[i] = (int*)malloc(boyut * sizeof(int));
    }
    labirenti_olustur(labirent, boyut);

    int oyuncu_x = 1, oyuncu_y = 1;
    int bitis_x = boyut - 2, bitis_y = boyut - 2;
    int hamle_sayisi = 0;
    int can = 5;
    int sure = boyut *2; 

    labirent[oyuncu_x][oyuncu_y] = 0;
    labirent[bitis_x][bitis_y] = 0;
    printf("Labirentten Kacis !!!\n");
    time_t baslangic = time(NULL);
    while (1){
        system("cls");
        int kalan_sure = sure - (int)(time(NULL) - baslangic);
        if (kalan_sure <= 0){
            printf("Sure doldu! Oyun bitti. :( \n");
            break;
        }
        printf("Kalan Sure: %d saniye\n", kalan_sure);
        ekrani_goster(labirent, boyut, oyuncu_x, oyuncu_y, bitis_x, bitis_y, can);
        if (oyuncu_x == bitis_x && oyuncu_y == bitis_y){
            printf("Tebriklerr! Labirenti basariyla tamamladiniz.\n");
            printf("Yapilan hamle sayisi: %d\n", hamle_sayisi);
            break;
        }
        printf("Hareket (W/A/S/D): ");
        char hareket;
        scanf(" %c", &hareket);
        if (hamle_yap(labirent, boyut, &oyuncu_x, &oyuncu_y, hareket, &can, &hamle_sayisi)){
            continue;
        }
    }
    for (i = 0; i < boyut; i++){
        free(labirent[i]);
    }
    free(labirent);
    return 0;
}

