#include <stdio.h>

// MUSTAFA EMİR KİRAZ ARAÇ KİRALAMA PROGRAMI

const char *sehirler[50] = {
    "Adana", "Adiyaman", "Afyon", "Agri", "Amasya", "Ankara", "Antalya", "Artvin", "Aydin", "Balikesir",
    "Bilecik", "Bingol", "Bitlis", "Bolu", "Burdur", "Bursa", "Canakkale", "Cankiri", "Corum", "Denizli",
    "Diyarbakir", "Edirne", "Elazig", "Erzincan", "Erzurum", "Eskisehir", "Gaziantep", "Giresun", "Gumushane", "Hakkari",
    "Hatay", "Isparta", "Mersin", "Istanbul", "Izmir", "Kars", "Kastamonu", "Kayseri", "Kirklareli", "Kirsehir",
    "Kocaeli", "Konya", "Kutahya", "Malatya", "Manisa", "K.Maras", "Mardin", "Mugla", "Mus", "Nevsehir"
};

void islemYapVeKaydet(int sehirKodu, int segment, int sure, int gun, int ay, int yil);


int main() {
    int sehirSecim, segmentSecim, gunSure;
    int basGun, basAy, basYil;
    int i;

    printf("==========================================\n");
    printf("   TÜRKİYE GENELİ OTO KİRALAMA SİSTEMİ    \n");
    printf("==========================================\n");

    
    printf("\n--- Teslim Alinacak Sube ---\n");
    for(i = 0; i < 50; i++) {
        printf("%d-%-12s ", i + 1, sehirler[i]);
        if ((i + 1) % 5 == 0) printf("\n");
    }
    printf("\nSube No (1-50): ");
    scanf("%d", &sehirSecim);

    if (sehirSecim < 1 || sehirSecim > 50) {
        printf("HATA: Gecersiz sehir kodu!\n");
        return 1;
    }

   
    printf("\n--- Arac Segmenti Secimi ---\n");
    printf("1. Ekonomik (Egea, Clio, İ20)         - 2250 TL\n");
    printf("2. Orta Sinif (Corolla, Megane, Talısman)  - 3000 TL\n");
    printf("3. SUV / Arazi (Austrial, Tucson)  - 4350 TL\n");
    printf("4. Luks (Mercedes G, BMW 4, Audi A5)      - 6000 TL\n");
    printf("5. Spor (Mustang,Camaro, Porsche)       - 8000 TL\n");
    printf("6. Minivan / Aile (Vito, Caddy)  - 3980 TL\n");
    printf("7. Elektrikli (Tesla, Togg, Cherry)      - 2800 TL\n");
    printf("8. Karavan (Motokaravan)         - 4500 TL\n");
    printf("Seciminiz (1-8): ");
    scanf("%d", &segmentSecim);

    
    printf("\n--- Tarih Bilgileri ---\n");
    printf("Baslangic Tarihini Giriniz (Gun Ay Yil seklinde bosluklu): ");
    
    scanf("%d %d %d", &basGun, &basAy, &basYil);
    
    printf("Kac gun kiralanacak?: ");
    scanf("%d", &gunSure);

   
    islemYapVeKaydet(sehirSecim, segmentSecim, gunSure, basGun, basAy, basYil);

    return 0;
}

void islemYapVeKaydet(int sehirKodu, int segment, int sure, int gun, int ay, int yil) {
    int gunlukFiyat = 0;
    char *aracAdi = "";

    
    switch (segment) {
        case 1: gunlukFiyat = 2250; aracAdi = "Ekonomik"; break;
        case 2: gunlukFiyat = 3000; aracAdi = "Orta Sinif"; break;
        case 3: gunlukFiyat = 4350; aracAdi = "SUV"; break;
        case 4: gunlukFiyat = 6000; aracAdi = "Luks"; break;
        case 5: gunlukFiyat = 8000; aracAdi = "Spor"; break;
        case 6: gunlukFiyat = 3980; aracAdi = "Minivan"; break;
        case 7: gunlukFiyat = 2800; aracAdi = "Elektrikli"; break;
        case 8: gunlukFiyat = 4500; aracAdi = "Karavan"; break;
        default: printf("Hata: Gecersiz arac secimi!\n"); return;
    }

    int toplamTutar = gunlukFiyat * sure;

    
    printf("\n\n##################################\n");
    printf("       SİPARİŞ ÖZETİ\n");
    printf("##################################\n");
    printf("Tarih          : %02d/%02d/%d\n", gun, ay, yil);
    printf("Sehir          : %s\n", sehirler[sehirKodu - 1]);
    printf("Arac Tipi      : %s\n", aracAdi);
    printf("Sure           : %d Gun\n", sure);
    printf("Toplam Tutar   : %d TL\n", toplamTutar);
    printf("##################################\n");

    
    FILE *dosya = fopen("kiralama_gecmisi.txt", "a");

    if (dosya == NULL) {
        printf("\n(!) HATA: Dosya olusturulamadi veya acilamadi!\n");
    } else {
        
        fprintf(dosya, "--------------------------------\n");
        fprintf(dosya, "Tarih: %02d.%02d.%d\n", gun, ay, yil);
        fprintf(dosya, "Sehir: %s\n", sehirler[sehirKodu - 1]);
        fprintf(dosya, "Arac: %s - Sure: %d Gun\n", aracAdi, sure);
        fprintf(dosya, "Odeme: %d TL\n", toplamTutar);
        fprintf(dosya, "--------------------------------\n");
        
        printf("\n>> Bilgiler 'kiralama_gecmisi.txt' dosyasina kaydedildi.\n");
        
        fclose(dosya); 
    }
}
