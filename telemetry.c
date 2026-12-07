#include <stdio.h>
#include <stdlib.h>
#include "telemetry.h"

static float guncel_hiz = 0.0f;
static int batarya_yuzde = 0;
static float motor_sicakligi = 0.0f;
static float batarya_sicakligi = 0.0f;

static float hizlanma_kayitlari[MAX_KAYIT];
static int hizlanma_sayaci = 0;

static float rejen_kayitlari[MAX_KAYIT];
static int rejen_sayaci = 0;

static float yavaslama_kayitlari[MAX_KAYIT];
static int yavaslama_sayaci = 0;

void sistemi_kur(float baslangic_sicakligi, int baslangic_sarj){
    guncel_hiz = 0.0f;
    batarya_yuzde = baslangic_sarj;
    motor_sicakligi = baslangic_sicakligi;
    batarya_sicakligi = baslangic_sicakligi;

    hizlanma_sayaci = 0;
    rejen_sayaci = 0;
    yavaslama_sayaci = 0;
}
void gaza_bas(){
    if(batarya_yuzde <= 1){
        printf("Batarya tükendi\n");
        return;
    }
    float artis =(rand() % 81 + 20) / 10.0f;
    guncel_hiz += artis;
    if(guncel_hiz > 70.0f){
        guncel_hiz = 70.0f;
    }
    batarya_yuzde -= 2;
    if(batarya_yuzde < 1){
        batarya_yuzde = 1;
    }
    motor_sicakligi += 5.0f;
    batarya_sicakligi += 2.0f;

    if(hizlanma_sayaci < MAX_KAYIT){
    hizlanma_kayitlari[hizlanma_sayaci] = artis;
    hizlanma_sayaci++;
    }

    printf("[BİLGİ] Gaza basıldı. Araç %.1f km/s hızlandı. Motor: %.1f C, Batarya: %1f C/n", artis, motor_sicakligi, batarya_sicakligi);

    if(motor_sicakligi > 90.0f || batarya_sicakligi > 70.0f){
        printf("Aşırı Isınma");
        exit(1);
    }
}

void frene_bas() {
    if (guncel_hiz <= 0.0f) {
        printf("Araç zaten duruyor (0.0 km/s).\n");
        return;
    }

    float yavaslama = (rand() % 101 + 50) / 10.0f;
    guncel_hiz -= yavaslama;
    if (guncel_hiz < 0.0f) {
        guncel_hiz = 0.0f;
    }

    motor_sicakligi -= 3.0f;
    if (motor_sicakligi < 20.0f) {
        motor_sicakligi = 20.0f;
    }

    batarya_sicakligi -= 1.0f;
    if (batarya_sicakligi < 20.0f) {
        batarya_sicakligi = 20.0f;
    }

    if (yavaslama_sayaci < MAX_KAYIT) {
        yavaslama_kayitlari[yavaslama_sayaci] = yavaslama;
        yavaslama_sayaci++;
    }

    printf("[BILGI] Frene basildi. Arac %.1f km/s yavasladi. Motor: %.1f C, Batarya: %.1f C\n", yavaslama, motor_sicakligi, batarya_sicakligi);
}
void rejen_fren() {
    if (guncel_hiz <= 0.0f) {
        printf("Arac zaten duruyor (0.0 km/s).\n");
        return;
    }

    float yavaslama = (rand() % 81 + 20) / 10.0f;
    guncel_hiz -= yavaslama;
    if (guncel_hiz < 0.0f) {
        guncel_hiz = 0.0f;
    }

    batarya_yuzde += 1;
    if (batarya_yuzde > 100) {
        batarya_yuzde = 100;
    }

    motor_sicakligi -= 2.0f;
    if (motor_sicakligi < 20.0f) {
        motor_sicakligi = 20.0f;
    }

    batarya_sicakligi += 1.0f;

    if (rejen_sayaci < MAX_KAYIT) {
        rejen_kayitlari[rejen_sayaci] = yavaslama;
        rejen_sayaci++;
    }

    printf("[BILGI] Rejeneratif fren devrede. Arac %.1f km/s yavasladi. Batarya: %%%d, Motor: %.1f C, Batarya Sicakligi: %.1f C\n",
           yavaslama, batarya_yuzde, motor_sicakligi, batarya_sicakligi);

    if (motor_sicakligi > 90.0f || batarya_sicakligi > 70.0f) {
        printf("KRITIK HATA: Asiri Isinma!\n");
        exit(1);
    }
}
void telemetri_ve_istatistik_yazdir() {
    float hiz_toplam = 0.0f;
    float yavas_toplam = 0.0f;
    float rejen_toplam = 0.0f;

    for (int i = 0; i < hizlanma_sayaci; i++) {
        hiz_toplam += hizlanma_kayitlari[i];
    }
    for (int i = 0; i < yavaslama_sayaci; i++) {
        yavas_toplam += yavaslama_kayitlari[i];
    }
    for (int i = 0; i < rejen_sayaci; i++) {
        rejen_toplam += rejen_kayitlari[i];
    }

    float ort_hizlanma = (hizlanma_sayaci > 0) ? (hiz_toplam / hizlanma_sayaci) : 0.0f;
    float ort_yavaslama = (yavaslama_sayaci > 0) ? (yavas_toplam / yavaslama_sayaci) : 0.0f;
    float ort_rejen = (rejen_sayaci > 0) ? (rejen_toplam / rejen_sayaci) : 0.0f;

    printf("\n--- ANLIK TELEMETRI ---\n");
    printf("Guncel Hiz: %.1f km/s\n", guncel_hiz);
    printf("Batarya: %%%d\n", batarya_yuzde);
    printf("Motor Sicakligi: %.1f C\n", motor_sicakligi);
    printf("Batarya Sicakligi: %.1f C\n", batarya_sicakligi);

    printf("\n--- SURUS ISTATISTIKLERI ---\n");
    printf("Gaza Basma Sayisi: %d (Ortalama Artis: %.2f km/s)\n", hizlanma_sayaci, ort_hizlanma);
    printf("Frene Basma Sayisi: %d (Ortalama Dusus: %.2f km/s)\n", yavaslama_sayaci, ort_yavaslama);
    printf("Rejeneratif Frenleme Sayisi: %d (Ortalama Dusus: %.2f km/s)\n\n", rejen_sayaci, ort_rejen);
}

void sistemi_kapat(){
printf("[BİLGİ] Sistem kapatılıyor... Son sürüş istatistikleri:\n");
telemetri_ve_istatistik_yazdir();
printf("[BİLGİ]  Motor güvenli bir şekilde kapatıldı. İyi günler!\n");
}


