#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void menuGoster();
float urunSec(int kategori, char secilenUrun[]);
void dosyayaKaydet(char ad[], char soyad[], char adres[], char siparisler[], float tutar, char odemeTipi[]);

int main() {
    char ad[50], soyad[50], adres[100], tumSiparisler[500] = ""; 
    char secilenUrun[50];
    char secim, odemeSecim;
    char kartNo[20], cvv[5];
    float toplamTutar = 0.0;
    int kategoriSecim;

    printf("****************************************\n");
    printf("* MSKU YEMEK SIPARIS OTOMASYONU      *\n");
    printf("****************************************\n");

    printf("Adiniz: "); scanf("%s", ad);
    printf("Soyadiniz: "); scanf("%s", soyad);
    printf("Adresiniz: "); scanf(" %[^\n]s", adres);

    do {
        menuGoster();
        printf("Seciminiz: ");
        scanf(" %c", &secim);

        if (secim == 'A' || secim == 'a') {
            printf("\n1. Yemekler\n2. Icecekler\nKategori secin: ");
            scanf("%d", &kategoriSecim);
            
            float fiyat = urunSec(kategoriSecim, secilenUrun);
            toplamTutar += fiyat;
            
            strcat(tumSiparisler, secilenUrun);
            strcat(tumSiparisler, ", ");
            
            printf("\n[%s] sepete eklendi! Guncel Toplam: %.2f TL\n", secilenUrun, toplamTutar);
        }
        else if (secim == 'B' || secim == 'b') {
            if (toplamTutar <= 0) {
                printf("\nSepetiniz bos! Once siparis verin.\n");
                continue;
            }

            printf("\n--- ODEME EKRANI ---\n");
            printf("1. Nakit (%%10 Indirimli)\n2. Kredi Karti\nSecim: ");
            scanf(" %c", &odemeSecim);

            char odemeYontemi[20];
            if (odemeSecim == '1') {
                toplamTutar = toplamTutar * 0.90; 
                strcpy(odemeYontemi, "Nakit");
                printf("\nNakit indirimi uygulandi! Odenecek: %.2f TL\n", toplamTutar);
            } 
            else {
                strcpy(odemeYontemi, "Kredi Karti");
                do {
                    printf("16 Haneli Kart No: "); scanf("%s", kartNo);
                    if(strlen(kartNo) != 16) printf("Hata! Kart no 16 hane olmalidir.\n");
                } while(strlen(kartNo) != 16);

                do {
                    printf("3 Haneli CVV: "); scanf("%s", cvv);
                    if(strlen(cvv) != 3) printf("Hata! CVV 3 hane olmalidir.\n");
                } while(strlen(cvv) != 3);
            }
            
            dosyayaKaydet(ad, soyad, adres, tumSiparisler, toplamTutar, odemeYontemi);
            printf("\nSiparis Basarili! Fisiniz 'siparis_fis.txt' olarak kaydedildi.\n");
            break;
        }
        else if (secim == 'D' || secim == 'd') {
            int puan;
            printf("Firmayi puanlayin (1-5): ");
            scanf("%d", &puan);
            if(puan >= 1 && puan <= 5) printf("Tesekkurler!\n");
            else printf("Gecersiz puan!\n");
        }
    } while (1);

    return 0;
}

float urunSec(int kategori, char secilenUrun[]) {
    int s;
    char yemekler[3][20] = {"Pizza", "Pide", "Corba"};
    float yFiyatlar[3] = {200.0, 150.0, 80.0};
    char icecekler[3][20] = {"Kola", "Ayran", "Su"};
    float iFiyatlar[3] = {50.0, 30.0, 15.0};

    if (kategori == 1) {
        do {
            printf("\n--- YEMEKLER ---\n1. Pizza (200TL)\n2. Pide (150TL)\n3. Corba (80TL)\nSecim: ");
            scanf("%d", &s);
        } while(s < 1 || s > 3);
        strcpy(secilenUrun, yemekler[s-1]);
        return yFiyatlar[s-1];
    } else {
        do {
            printf("\n--- ICECEKLER ---\n1. Kola (50TL)\n2. Ayran (30TL)\n3. Su (15TL)\nSecim: ");
            scanf("%d", &s);
        } while(s < 1 || s > 3);
        strcpy(secilenUrun, icecekler[s-1]);
        return iFiyatlar[s-1];
    }
}

void dosyayaKaydet(char ad[], char soyad[], char adres[], char siparisler[], float tutar, char odemeTipi[]) {
    FILE *dosya = fopen("siparis_fis.txt", "w");
    if (dosya == NULL) return;

    fprintf(dosya, "--- MSKU YEMEK SIPARIS FISI ---\n");
    fprintf(dosya, "Musteri: %s %s\n", ad, soyad);
    fprintf(dosya, "Adres: %s\n", adres);
    fprintf(dosya, "Alinanlar: %s\n", siparisler);
    fprintf(dosya, "Odeme Tipi: %s\n", odemeTipi);
    fprintf(dosya, "-------------------------------\n");
    fprintf(dosya, "TOPLAM TUTAR: %.2f TL\n", tutar);
    fprintf(dosya, "Afiyet Olsun!\n");
    fclose(dosya);
}

void menuGoster() {
    printf("\n--- ANA MENU ---\n");
    printf("A) Siparis Ekle\n");
    printf("B) Odeme Yap ve Cikis\n");
    printf("D) Firmayi Puanla\n");
}
