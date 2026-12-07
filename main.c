#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "telemetry.h"

static void buffer_temizle(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    float sicaklik = 0.0f;
    int sarj = 0;
    char kapi = 'A';
    int fren_pedali = 0;

    printf("ELEKTROMOBIL GUVENLIK KONTROLU\n");
    printf("Batarya Sıcaklığı (C): ");
    if (scanf("%f", &sicaklik) != 1) {
        printf("Geçersiz sıcaklık girişi.\n");
        return 1;
    }

    printf("Sarj Yuzdesi (%%): ");
    if (scanf("%d", &sarj) != 1) {
        printf("Geçersiz sarj girişi.\n");
        return 1;
    }

    printf("Kapi Durumu (A/K): ");
    if (scanf(" %c", &kapi) != 1) {
        printf("Geçersiz kapi girişi.\n");
        return 1;
    }

    printf("Fren Pedali (1: Basili, 0: Degil): ");
    if (scanf("%d", &fren_pedali) != 1) {
        printf("Geçersiz fren girişi.\n");
        return 1;
    }
    buffer_temizle();

    // 1. hafta güvenlik kontrolü (kendi 1. hafta kurallarına göre uyarlayabilirsin)
    if ((kapi != 'K' && kapi != 'k') || fren_pedali != 1 || sarj <= 0 || sicaklik > 70.0f) {
        printf("SONUC: GüVENLİK KONTROLÜ BAŞARISIZ. MOTOR BAŞLATILAMIYOR.\n");
        return 1;
    }

    printf("SONUC: BASARILI SİSTEM HAZIR. MOTOR BAŞLATILIYOR...\n");
    srand((unsigned int)time(NULL));
    sistemi_kur(sicaklik, sarj);

    int secim = 0;
    while (1) {
        printf("\nTUFAN ELEKTROMOBIL SURUS SIMULASYONU\n");
        printf("1. Gaza Bas\n");
        printf("2. Frene Bas\n");
        printf("3. Rejeneratif Frenleme Yap\n");
        printf("4. Anlık Telemetri ve Istatistikleri Oku\n");
        printf("5. Sistemi Kapat\n");
        printf("Seçiminiz: ");

        if (scanf("%d", &secim) != 1) {
            printf("Hatalı giriş! Lütfen 1-5 arasında bir sayı girin.\n");
            buffer_temizle();
            continue;
        }
        buffer_temizle();

        switch (secim) {
            case 1:
                gaza_bas();
                break;
            case 2:
                frene_bas();
                break;
            case 3:
                rejen_fren();
                break;
            case 4:
                telemetri_ve_istatistik_yazdir();
                break;
            case 5:
                sistemi_kapat();
                return 0;
            default:
                printf("Geçersiz seçim! 1-5 arasında bir değer girin.\n");
                break;
        }
    }
}