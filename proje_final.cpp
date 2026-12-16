#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char isim[50];
    int sure;
    int kalanSure;
    int bekleme;
    int tamamlanma;
} Islem;

Islem islemler[MAX];

void islemleriGoster(int n) {
    int i;

    printf("\n========== ISLEM LISTESI ==========\n");

    for (i = 0; i < n; i++) {
        printf("%d. %s - %d birim\n",
               islemler[i].id,
               islemler[i].isim,
               islemler[i].sure);
    }
}

void sonuclariGoster(int n) {
    int i;
    float toplamBekleme = 0;
    float toplamTamamlanma = 0;

    printf("\n========== ZAMANLAMA SONUCLARI ==========\n");

    printf("%-15s %-12s %-12s %-15s\n",
           "ISLEM", "CALISMA", "BEKLEME", "TAMAMLANMA");

    printf("------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-15s %-12d %-12d %-15d\n",
               islemler[i].isim,
               islemler[i].sure,
               islemler[i].bekleme,
               islemler[i].tamamlanma);

        toplamBekleme += islemler[i].bekleme;
        toplamTamamlanma += islemler[i].tamamlanma;
    }

    printf("\nOrtalama Bekleme Suresi: %.2f\n",
           toplamBekleme / n);

    printf("Ortalama Tamamlanma Suresi: %.2f\n",
           toplamTamamlanma / n);
}

void FCFS(int n) {
    int i;
    int zaman = 0;

    printf("\nFCFS ALGORITMASI SECILDI\n");

    for (i = 0; i < n; i++) {
        islemler[i].bekleme = zaman;

        zaman += islemler[i].sure;

        islemler[i].tamamlanma = zaman;
    }

    sonuclariGoster(n);
}

void SJF(int n) {
    int i, j;
    int zaman = 0;
    Islem gecici;

    printf("\nSJF ALGORITMASI SECILDI\n");

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (islemler[i].sure > islemler[j].sure) {
                gecici = islemler[i];
                islemler[i] = islemler[j];
                islemler[j] = gecici;
            }
        }
    }

    for (i = 0; i < n; i++) {
        islemler[i].bekleme = zaman;

        zaman += islemler[i].sure;

        islemler[i].tamamlanma = zaman;
    }

    sonuclariGoster(n);
}

void RoundRobin(int n, int quantum) {
    int i;
    int zaman = 0;
    int tamamlanan = 0;
    int degisti;

    printf("\nROUND ROBIN ALGORITMASI SECILDI\n");
    printf("Zaman Dilimi (Quantum): %d\n", quantum);

    for (i = 0; i < n; i++) {
        islemler[i].kalanSure = islemler[i].sure;
        islemler[i].tamamlanma = 0;
    }

    while (tamamlanan < n) {
        degisti = 0;

        for (i = 0; i < n; i++) {
            if (islemler[i].kalanSure > 0) {

                degisti = 1;

                if (islemler[i].kalanSure > quantum) {
                    zaman += quantum;
                    islemler[i].kalanSure -= quantum;
                } else {
                    zaman += islemler[i].kalanSure;
                    islemler[i].kalanSure = 0;
                    islemler[i].tamamlanma = zaman;
                    tamamlanan++;
                }
            }
        }

        if (!degisti) {
            break;
        }
    }

    for (i = 0; i < n; i++) {
        islemler[i].bekleme =
            islemler[i].tamamlanma - islemler[i].sure;
    }

    sonuclariGoster(n);
}

int main() {
    int n;
    int secim;
    int quantum;
    int i;

    printf("========================================\n");
    printf("       CPU ZAMANLAMA SIMULATORU\n");
    printf("========================================\n");

    printf("\nIslem sayisini giriniz: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Gecersiz islem sayisi!\n");
        return 1;
    }

    getchar();

    for (i = 0; i < n; i++) {
        islemler[i].id = i + 1;

        printf("\n%d. Islem adini giriniz: ", i + 1);
        fgets(islemler[i].isim, 50, stdin);

        islemler[i].isim[strcspn(islemler[i].isim, "\n")] = '\0';

        printf("Calisma suresini giriniz: ");

        if (scanf("%d", &islemler[i].sure) != 1 ||
            islemler[i].sure <= 0) {
            printf("Gecersiz calisma suresi!\n");
            return 1;
        }

        getchar();
    }

    islemleriGoster(n);

    printf("\n========================================\n");
    printf("       ZAMANLAMA ALGORITMASI\n");
    printf("========================================\n");
    printf("1. FCFS (Ilk Gelen Ilk Calisir)\n");
    printf("2. SJF (En Kisa Islem Once)\n");
    printf("3. Round Robin (Zaman Dilimli)\n");
    printf("========================================\n");

    printf("Algoritma seciniz: ");

    if (scanf("%d", &secim) != 1) {
        printf("Gecersiz secim!\n");
        return 1;
    }

    switch (secim) {
        case 1:
            FCFS(n);
            break;

        case 2:
            SJF(n);
            break;

        case 3:
            printf("\nZaman dilimini (Quantum) giriniz: ");

            if (scanf("%d", &quantum) != 1 || quantum <= 0) {
                printf("Gecersiz zaman dilimi!\n");
                return 1;
            }

            RoundRobin(n, quantum);
            break;

        default:
            printf("\nGecersiz algoritma secimi!\n");
            return 1;
    }

    printf("\nSimulasyon basariyla tamamlandi!\n");

    return 0;
}
