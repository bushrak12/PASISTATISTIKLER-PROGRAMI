/*
#include <stdio.h>

//paslar.txt dosyası
int main() {
    // paslar.txt icin dosya pointeri
    FILE *pasDosya;

    //Dosyayı sıfırdan oluşturmak için yazma modunda aç
    pasDosya = fopen("paslar.txt", "w");

    if (pasDosya == NULL) {
        //Dosya oluşturulamazsa NULL döner
        printf("paslar.txt dosyasi olusturulamadi.\n");
        return 1; //Hata kodu
    }
    //Dosyayı kapat
    fclose(pasDosya);
    printf("paslar.txt dosyasi olusturuldu.\n");

    return 0;
}*/


//Pas verilerini okuma ve toplam.txt dosyasına yazma
#include <stdio.h>
#include <string.h>

//Maksimum oyuncu sayısı 20
#define MAX_OYUNCU 20

//Oyuncuların bilgilerini toplu tutar
struct oyuncular {
    char ad[50];
    char soyad[50];
    int oynanan_mac;
    int hatali_pas;
    int isabetli_pas;
};

//Oyuncuyu dizide varsa günceller yoksa yeni kayıt olarak ekler
void ekle(struct oyuncular dizi[], int *oyuncu_sayisi, char ad[], char soyad[], int hatali, int isabetli) {
    //kişi varsa bulundu= 1
    int i, bulundu = 0;
    //Aynı ad soyad varsa bilgilerini günceller
    for (i = 0; i < *oyuncu_sayisi; i++) {
        if (strcmp(dizi[i].ad, ad) == 0 && strcmp(dizi[i].soyad, soyad) == 0) {
            dizi[i].oynanan_mac += 1;
            dizi[i].hatali_pas += hatali;
            dizi[i].isabetli_pas += isabetli;
            bulundu = 1;
            break;
        }
    }

    //Oyuncu listede yoksa ve yer varsa yeni kayıt açılır
    if (!bulundu && *oyuncu_sayisi < MAX_OYUNCU) {
        strcpy(dizi[*oyuncu_sayisi].ad, ad);
        strcpy(dizi[*oyuncu_sayisi].soyad, soyad);
        //İlk kayıtta maç sayısı 1 olur
        dizi[*oyuncu_sayisi].oynanan_mac = 1;
        dizi[*oyuncu_sayisi].hatali_pas = hatali;
        dizi[*oyuncu_sayisi].isabetli_pas = isabetli;
        (*oyuncu_sayisi)++;
    }
}

//Dizi içindeki toplam kayıtları toplam.txt dosyasına yazan fonksiyon
void yazdir(struct oyuncular dizi[], int oyuncu_sayisi) {
    //toplam.txt için dosya pointeri
    FILE *toplamDosya;
    int i;

    //Dosyayı yazmak için açar(varsa sıfırlar)
    toplamDosya = fopen("toplam.txt", "w");
    if (toplamDosya == NULL) {
        //Dosya oluşturulamazsa NULL döner
        printf("toplam.txt dosyasi olusturulamadi.\n");
        return;
    }

    for (i = 0; i < oyuncu_sayisi; i++) {
        fprintf(toplamDosya, "%s %s %d %d %d\n",
                dizi[i].ad,
                dizi[i].soyad,
                dizi[i].oynanan_mac,
                dizi[i].hatali_pas,
                dizi[i].isabetli_pas);
    }
    //Dosyayı kapatma
    fclose(toplamDosya);
}
int main() {
    //Dosya işaretçisi
    FILE *pasDosya;
    //Oyuncu bilgilerini tutacak dizi
    struct oyuncular takim[MAX_OYUNCU];
    int n = 0; // n:oyuncu sayacı
    char ad[50], soyad[50];
    int hatali, isabetli;

    //Giriş dosyasını okumak için açıyoruz
    pasDosya = fopen("paslar.txt", "r");
    if (pasDosya == NULL) {
        //paslar.txt yoksa NULL döner
        printf("paslar.txt dosyasi acilamadi.\n");
        return 1; //Hata kodu
    }

    //paslar.txt den dosya sonuna kadar satır satır oku ekle fonksiyonuna gönder
    while (fscanf(pasDosya, "%s %s %d %d", ad, soyad, &hatali, &isabetli) != EOF) {
        //EOF(end of file):dosyanın sonuna gelindiğini gösterir
        ekle(takim, &n, ad, soyad, hatali, isabetli);
    }
    fclose(pasDosya);

    //Toplam sonuçları dosyaya yazma
    yazdir(takim, n);
    printf("toplam.txt dosyasi basariyla olusturuldu.\n");

    return 0;
}