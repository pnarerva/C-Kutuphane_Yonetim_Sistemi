#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
// struct ya da sabit tanımlamaları kısmı
#define MAX_KULLANICI 101 // 101 kullanıcı var çünkü kullanıcı[0]=admin oluyor ve biz admin dışında 100 kullanıcının olmasını istiyoruz.
#define MAX_KITAP 500
#define MAX_ODUNC 3
#define MAX_SURE 15
#define MAX_ODUNC_KITAP (MAX_KULLANICI - 1) * MAX_ODUNC//ödünçler dizisinin boyutu

int kitapSayac = 0;

typedef struct kullanicilar
{
    char kullaniciAdi[30];
    char sifre[10];
    char rol[10];
} kullanicilar;

typedef struct kitaplar
{
    char kitapAdi[50];
    char yazarAdi[30];
    char tur[20];
    int ID;
} kitaplar;

typedef struct oduncler
{
    int kitapID;
    time_t oduncTarihi;
    int kacGundurOdunc;
    char kullaniciAdi[30];
} oduncler;
// Fonksiyon bildirileri kısmı
void varsayilanKullanicilariEkle(kullanicilar *kullanici);
void varsayilanKitaplariEkle(kitaplar *kitap);
void dosyayaKitapEkle(kitaplar yeniKitap, int i);
void dosyayaKullaniciEkle(kullanicilar yeniKullanici, int i);
void dosyayaOduncEkle(oduncler yeniOdunc, int i);
int kitapIDUret();
void adminMenusu(kullanicilar *kullanici, kitaplar *kitap, oduncler *odunc);
void kullaniciMenusu(kullanicilar *kullanici, kitaplar *kitap, char girilen[], oduncler odunc[]);
void kullaniciEkleme(kullanicilar *kullanici);
void kitapEkleme(kitaplar kitap[]);
void kitapGuncelleme(kitaplar *kitap, oduncler *odunc);
void kitapSilme(kitaplar *kitap);
void gecikenKitaplar(oduncler *odunc, kitaplar *kitap);
void kitapListesiniGoruntule(kitaplar *kitap);
void kullaniciListesiniGoruntule(kullanicilar *kullanici);
void tureGoreAra(kitaplar *kitap);
void yazaraGoreAra(kitaplar *kitap);
void kitapAdinaGoreAra(kitaplar *kitap);
void kitapOduncAl(kitaplar *kitap, oduncler odunc[], char kullaniciAdi[]);
void oduncKontrolEtme(int kitapID, oduncler odunc[], char kullaniciAdi[]);
void kacGundurOduncHesapla(oduncler *odunc, time_t suan);
void kitapIadeEt(char *kullaniciAdi, oduncler *odunc, kitaplar *kitap);
void kitaplariniGoruntule(char *kullaniciAdi, oduncler *odunc, kitaplar *kitap);
int baskaIslem();
void kucukHarfeDonustur(char *str);
void yeniSatirDegistir(char *str);
void tamponTemizle();
// Ana İşlem Kısmı
int main()
{
    kullanicilar girilen;
    kullanicilar kullanici[MAX_KULLANICI] = {0};
    kitaplar kitap[MAX_KITAP] = {0};
    oduncler odunc[MAX_KITAP] = {0};
    time_t suan = time(NULL);
    FILE *kullaniciDosyasi = fopen("kullanicilar.dat", "rb"); // kullanıcı dosyası varsa kullanıcı dosyasından bilgileri kullanıcı dizisine okuyor yoksa varsayılan kullanıcıları ekle ile oluşturup varsayılanları ekliyor.
    if (kullaniciDosyasi != NULL)
    {
        int i = 0;
        while (fread(&kullanici[i], sizeof(kullanicilar), 1, kullaniciDosyasi) == 1 && i < MAX_KULLANICI)
        {
            i++;
        }
        fclose(kullaniciDosyasi);
    }
    else
    {
        varsayilanKullanicilariEkle(kullanici);
    }

    FILE *kitapDosyasi = fopen("kitaplar.dat", "rb"); // dosya varsa dosyadakileri diziye okuyup kitapSayac'ı arttırıyor yoksa yeni oluşturmak üzere varsayılanları ekleye gidiyor.
    if (kitapDosyasi != NULL)
    {
        int i = 0;
        while (fread(&kitap[i], sizeof(kitaplar), 1, kitapDosyasi) == 1 && i < MAX_KITAP)
        {
            kitapSayac++;
            i++;
        }

        fclose(kitapDosyasi);
    }
    else
    {
        varsayilanKitaplariEkle(kitap);
    }

    FILE *oduncDosyasi = fopen("oduncler.dat", "rb"); // ödünç dosyası varsa ödünç dizisine dosyadan okuma yapıyor. yoksa zaten ödünç alınma işlemi yapılmamıştır bu yüzden işlem yapmıyor.
    if (oduncDosyasi != NULL)
    {
        int i = 0;
        while (fread(&odunc[i], sizeof(oduncler), 1, oduncDosyasi) == 1 && i < MAX_KITAP)
        {
            i++;
        }
        fclose(oduncDosyasi);
    }
    kacGundurOduncHesapla(odunc, suan); // herhangi bir dosyada tutmadığımız için programın her yeniden başlatılmasında tekrar hesaplanması gerekiyor.
    int girisBasarili = 0;
    do // giriş başarılı olana kadar giriş ekranını getiriyor.
    {
        printf("%39s\n%32s\n", "Kutuphane Sistemine Hos Geldiniz!", "Lutfen Giris Yapiniz.");
        printf("%17s", "Kullanici Adi:");
        scanf("%29s", girilen.kullaniciAdi);
        tamponTemizle();

        printf("%9s", "Sifre:");
        scanf("%9s", girilen.sifre);
        tamponTemizle();

        for (int i = 0; i < MAX_KULLANICI; i++)
        {
            if (kullanici[i].kullaniciAdi[0] == '\0')
                break;

            if (strcmp(girilen.kullaniciAdi, kullanici[i].kullaniciAdi) == 0 && strcmp(girilen.sifre, kullanici[i].sifre) == 0)
            {
                strcpy(girilen.rol, kullanici[i].rol);
                printf("%26s\n", "Giris Basarili!");
                girisBasarili = 1;
                break;
            }
        }

        if (girisBasarili == 0)
        {
            printf("\n%61s\n\n", "Kullanici Adi Ya Da Sifre Yanlis! Lutfen Tekrar Deneyiniz.");
        }
    } while (girisBasarili == 0);

    if (strcmp(girilen.rol, "admin") == 0) // rolere göre ayrı menülere yönlendiriyor.
    {
        printf("%22s %s!\n", "Hos geldiniz", girilen.kullaniciAdi);
        adminMenusu(kullanici, kitap, odunc);
    }
    else
    {
        printf("%22s %s!\n", "Hos geldiniz", girilen.kullaniciAdi);
        kullaniciMenusu(kullanici, kitap, girilen.kullaniciAdi, odunc);
    }

    while (baskaIslem() != 0) // başka işlem yapmak isterse tekrar rollere göre menü gösteriyor.
    {
        if (strcmp(girilen.rol, "admin") == 0)
            adminMenusu(kullanici, kitap, odunc);
        else
            kullaniciMenusu(kullanici, kitap, girilen.kullaniciAdi, odunc);
    }
    return 0;
}

// Fonksiyonlar
void varsayilanKullanicilariEkle(kullanicilar *kullanici)
{
    FILE *kullaniciDosyasi = fopen("kullanicilar.dat", "rb+");
    kullanicilar kontrol;
    int adminVar = 0, ogrenciVar = 0;
    if (kullaniciDosyasi == NULL)
    {
        kullaniciDosyasi = fopen("kullanicilar.dat", "wb+");
        if (kullaniciDosyasi == NULL)
        {
            printf("Dosya olusturulamiyor.");
            return;
        }
    }

    if (kullaniciDosyasi != NULL) // kullanıcı dosyası açıldıktan sonra varsayılan kullanıcıların olup olmadığını belirleyerek eğer yoksa dosyaya bu kullanıcıları ekliyor.
    {
        while (fread(&kontrol, sizeof(kullanicilar), 1, kullaniciDosyasi) == 1)
        {
            if (strcmp(kontrol.kullaniciAdi, "admin") == 0)
                adminVar = 1;
            if (strcmp(kontrol.kullaniciAdi, "ogrenci1") == 0)
                ogrenciVar = 1;
        }

        if (adminVar == 0 || ogrenciVar == 0)
        {
            fseek(kullaniciDosyasi, 0, SEEK_END);
            if (adminVar == 0)
            {
                strcpy(kullanici[0].kullaniciAdi, "admin");
                strcpy(kullanici[0].sifre, "admin123");
                strcpy(kullanici[0].rol, "admin");
                fwrite(&kullanici[0], sizeof(kullanicilar), 1, kullaniciDosyasi);
            }

            if (ogrenciVar == 0)
            {
                strcpy(kullanici[1].kullaniciAdi, "ogrenci1");
                strcpy(kullanici[1].sifre, "ogrenci1");
                strcpy(kullanici[1].rol, "ogrenci");
                fwrite(&kullanici[1], sizeof(kullanicilar), 1, kullaniciDosyasi);
            }
        }
    }
    fclose(kullaniciDosyasi);
}

void varsayilanKitaplariEkle(kitaplar *kitap)
{
    FILE *kitapDosyasi = fopen("kitaplar.dat", "rb+");
    int kitapVar = 0;

    if (kitapDosyasi == NULL)
    {
        kitapDosyasi = fopen("kitaplar.dat", "wb+");
        if (kitapDosyasi == NULL)
        {
            printf("Dosya acilamadi.");
            return;
        }
    }
    else // kitaplar dosyası varsa kitaplar içindeki varsayılan kitabı kontrol ediyor ve dosyada kitap yoksa hem yeni oluşturmada ya da kayıtta bulunmama durumunda kitabı ekliyor.
    {
        while (fread(kitap, sizeof(kitaplar), 1, kitapDosyasi) == 1)
        {
            if (strcmp(kitap[0].kitapAdi, "nutuk") == 0)
            {
                kitapVar = 1;
                break;
            }
        }
    }
    if (kitapVar == 0)
    {
        fseek(kitapDosyasi, 0, SEEK_END);
        strcpy(kitap[0].kitapAdi, "nutuk");
        strcpy(kitap[0].yazarAdi, "mustafa kemal ataturk");
        strcpy(kitap[0].tur, "soylev");
        kitap[0].ID = kitapIDUret();
        fwrite(&kitap[0], sizeof(kitaplar), 1, kitapDosyasi);
    }
    fclose(kitapDosyasi);
}
void dosyayaKitapEkle(kitaplar yeniKitap, int i) // yeni kitap eklendiğinde ya da kitaplarda güncelleme yapıldığında aynı değişikliği dosyaya da uyguluyoruz.
{
    FILE *kitapDosyasi = fopen("kitaplar.dat", "rb+");
    if (kitapDosyasi == NULL)
    {
        kitapDosyasi = fopen("kitaplar.dat", "wb+");
    }
    fseek(kitapDosyasi, i * sizeof(kitaplar), SEEK_SET);
    fwrite(&yeniKitap, sizeof(kitaplar), 1, kitapDosyasi);
    fclose(kitapDosyasi);
}
void dosyayaKullaniciEkle(kullanicilar yeniKullanici, int i) // bunu da yine yeni kullanıcı eklediğimizde dosyaya da ekleyebilmek için kullanıyoruz.
{
    FILE *kullaniciDosyasi = fopen("kullanicilar.dat", "rb+");
    if (kullaniciDosyasi == NULL)
    {
        kullaniciDosyasi = fopen("kullanicilar.dat", "wb+");
    }
    fseek(kullaniciDosyasi, i * sizeof(kullanicilar), SEEK_SET);
    fwrite(&yeniKullanici, sizeof(kullanicilar), 1, kullaniciDosyasi);
    fclose(kullaniciDosyasi);
}

void dosyayaOduncEkle(oduncler yeniOdunc, int i) // Dosyaya yeni ödünç eklemek ya da ödünçteki değişikiği kaydetmek için kullanıyoruz.
{
    FILE *oduncDosyasi = fopen("oduncler.dat", "rb+"); // rb+ ile açarak hem dosyadan okuma hem de dosyaya yazdırma yapabiliyoruz.
    if (oduncDosyasi == NULL)                          // dosya yoksa da wb ile açarak dosyayı ilk defa oluşturmuş oluyoruz.
    {
        oduncDosyasi = fopen("oduncler.dat", "wb+");
    }
    fseek(oduncDosyasi, i * sizeof(oduncler), SEEK_SET); // yeni kaydımızı doğru şekilde dosyaya yazdırmak için SEEK_SET ile başa alıp i*sizeof(oduncler) ile yazacağımız yeri belirliyoruz.
    fwrite(&yeniOdunc, sizeof(oduncler), 1, oduncDosyasi);
    fclose(oduncDosyasi);
}

int kitapIDUret()
{
    return 1000 + kitapSayac++; // 1000'den başlayarak kitap sayısına göre ID ataması yapıyor.
}
// menü kısımları
void adminMenusu(kullanicilar *kullanici, kitaplar *kitap, oduncler *odunc)
{
    int secim;
    printf("\n%28s\n%30s\n", "Yapabileceginiz Islemler", "-----------------------------");
    printf("%26s\n%17s\n%21s\n%16s\n%34s\n%18s\n%22s\n", "1.Yeni Kullanici Ekleme", "2.Kitap Ekleme", "3.Kitap Guncelleme", "4.Kitap Silme", "5.Geciken Kitaplari Goruntuleme", "6.Kitap Listesi", "7.Kullanici Listesi");
    printf("\n%37s", "Yapmak istediginiz islemi seciniz:");
    scanf("%d", &secim);

    switch (secim)
    {
    case 1:
        printf("\n%51s\n", "Yeni Kullanici Eklemek Istediginizi Belirttiniz.\n");
        kullaniciEkleme(kullanici);
        break;
    case 2:
        printf("\n%41s\n", "Kitap Eklemek Istediginizi Belirttiniz.");
        kitapEkleme(kitap);
        break;
    case 3:
        printf("\n%45s", "Kitap Guncellemek Istediginizi Belirttiniz.");
        kitapGuncelleme(kitap, odunc);
        break;
    case 4:
        printf("\n%40s", "Kitap Silmek Istediginizi Belirttiniz.");
        kitapSilme(kitap);
        break;
    case 5:
        printf("\n%58s\n", "Geciken Kitaplari Goruntulemek Istediginizi Belirttiniz.");
        gecikenKitaplar(odunc, kitap);
        break;
    case 6:
        printf("\n%56s\n", "Kitap Listesini Goruntulemek Istediginizi Belirttiniz.");
        kitapListesiniGoruntule(kitap);
        break;
    case 7:
        printf("\n%60s\n", "Kullanici Listesini Goruntulemek Istediginizi Belirttiniz.");
        kullaniciListesiniGoruntule(kullanici);
        break;
    default:
        printf("\n%19s", "Gecersiz Islem!");
        break;
    }
}

void kullaniciMenusu(kullanicilar *kullanici, kitaplar *kitap, char girilen[], oduncler odunc[])
{
    int secim, secim1;
    printf("\n%28s\n%30s\n", "Yapabileceginiz Islemler", "-----------------------------");
    printf("%16s\n%21s\n%20s\n%28s\n%32s\n", "1.Kitap Arama", "2.Kitap Odunc Alma", "3.Kitap Iade Etme", "4.Kitaplarini Goruntuleme", "5.Kitap Listesini Goruntuleme");
    printf("\n%37s", "Yapmak istediginiz islemi seciniz:");
    scanf("%d", &secim);
    tamponTemizle(); // scanf'den sonra tamponda kalabilecek karakterleri temizlemek için kullanıyoruz.
    switch (secim)
    {
    case 1:
        printf("\n%40s\n", "Kitap Aramak Istediginizi Belirttiniz.");
        printf("%34s\n", "Nasil Arama Yapmak Istetsiniz?");
        printf("%14s\n%16s\n%23s", "1-Ture Gore", "2-Yazara Gore", "3-Kitap Adina Gore: ");
        scanf("%d", &secim1);
        if (secim1 == 1)
            tureGoreAra(kitap);
        else if (secim1 == 2)
            yazaraGoreAra(kitap);
        else
            kitapAdinaGoreAra(kitap);
        break;
    case 2:
        printf("\n%45s\n", "Kitap Odunc Almak Istediginizi Belirttiniz.");
        kitapOduncAl(kitap, odunc, girilen);
        break;
    case 3:
        printf("\n%44s", "Kitap Iade Etmek Istediginizi Belirttiniz.");
        kitapIadeEt(girilen, odunc, kitap);
        break;
    case 4:
        printf("\n%54s", "Kitaplarinizi Goruntulemek Istediginizi Belirttiniz.");
        kitaplariniGoruntule(girilen, odunc, kitap);
        break;
    case 5:
        printf("\n%56s\n", "Kitap Listesini Goruntulemek Istediginizi Belirttiniz.");
        kitapListesiniGoruntule(kitap);
        break;
    default:
        printf("\n%19s\n", "Gecersiz Islem!");
        break;
    }
}

void kullaniciEkleme(kullanicilar *kullanici)
{
    int i = 0;
    while (kullanici[i].kullaniciAdi[0] != '\0')
    {
        i++;
    } // kullanıcıyı eklemeden önce dizi içerisinde geziniyor ve boş olan elemanı bulana kadar devam ediyoruz.
    printf("%24s", "Kullanici Adi Giriniz:");
    scanf("%29s", kullanici[i].kullaniciAdi);
    tamponTemizle();

    printf("%47s", "Sifre Giriniz (en fazla 9 karakter olabilir):");
    scanf("%9s", kullanici[i].sifre);
    tamponTemizle();

    printf("%34s", "Rolu Giriniz (ogrenci/personel):");
    scanf("%9s", kullanici[i].rol);
    tamponTemizle();
    dosyayaKullaniciEkle(kullanici[i], i);
}

void kitapEkleme(kitaplar kitap[])
{
    for (int i = 0; i < MAX_KITAP; i++)
    {
        if (kitap[i].kitapAdi[0] == '\0')
        {
            printf("%24s", "Kitabin Adini Giriniz:");
            tamponTemizle();
            fgets(kitap[i].kitapAdi, sizeof(kitap[i].kitapAdi), stdin);
            yeniSatirDegistir(kitap[i].kitapAdi);
            kucukHarfeDonustur(kitap[i].kitapAdi);

            printf("%27s", "Kitabin Yazarini Giriniz:");
            fgets(kitap[i].yazarAdi, sizeof(kitap[i].yazarAdi), stdin);
            yeniSatirDegistir(kitap[i].yazarAdi);
            kucukHarfeDonustur(kitap[i].yazarAdi);

            printf("%25s", "Kitabin Turunu Giriniz:");
            fgets(kitap[i].tur, sizeof(kitap[i].tur), stdin);
            yeniSatirDegistir(kitap[i].tur);
            kucukHarfeDonustur(kitap[i].tur);

            kitap[i].ID = kitapIDUret();
            dosyayaKitapEkle(kitap[i], i);
            printf("%30s", "Kitap Basariyla Eklendi!");
            break;
        }
    }
}

void kitapGuncelleme(kitaplar *kitap, oduncler *odunc)
{
    char guncellenecekKitap[50];
    int sec, bul = 0, duzenleme = 1;
    tamponTemizle();
    printf("\n%48s", "Guncellemek Istediginiz Kitabin Adini Giriniz:");
    fgets(guncellenecekKitap, sizeof(guncellenecekKitap), stdin);
    yeniSatirDegistir(guncellenecekKitap);
    kucukHarfeDonustur(guncellenecekKitap);

    for (int i = 0; i < MAX_KITAP && kitap[i].kitapAdi[0] != '\0'; i++)
    {
        if (strstr(guncellenecekKitap, kitap[i].kitapAdi) != NULL)
        {
            printf("\n%34s\n%10s\n%13s\n%11s\n%20s", "Neyi Guncellemek Istiyorsunuz?", "1-Adini", "2-Yazarini", "3-Turunu", "4-Odunc Tarihini:");
            scanf("%d", &sec);
            tamponTemizle();
            bul = 1;

            switch (sec)
            {
            case 1:
                printf("\n%25s", "Yeni Kitap Adi Giriniz:");
                fgets(kitap[i].kitapAdi, sizeof(kitap[i].kitapAdi), stdin);
                yeniSatirDegistir(kitap[i].kitapAdi);
                kucukHarfeDonustur(kitap[i].kitapAdi);
                break;
            case 2:
                printf("\n%25s", "Yeni Yazar Adi Giriniz:");
                fgets(kitap[i].yazarAdi, sizeof(kitap[i].yazarAdi), stdin);
                yeniSatirDegistir(kitap[i].yazarAdi);
                kucukHarfeDonustur(kitap[i].yazarAdi);
                break;
            case 3:
                printf("\n%19s", "Yeni Tur Giriniz:");
                fgets(kitap[i].tur, sizeof(kitap[i].tur), stdin);
                yeniSatirDegistir(kitap[i].tur);
                kucukHarfeDonustur(kitap[i].tur);
                break;
            case 4:
                printf("\n%47s", "Odunc Tarihini Giriniz (gg/aa/yyyy seklinde):");
                char tarih[11];
                int gun = 0, ay = 0, yil = 0, bulunan = 0;
                scanf("%10s", tarih);
                tamponTemizle();
                sscanf(tarih, "%d/%d/%d", &gun, &ay, &yil); // sscanf ile scanf ile almış olduğumuz stringi '/' işaretlerini görene kadar ayırıp gün ay ve yılı tuttuğumuz int değerlere atıyoruz.
                struct tm t = {0};                          // time.h kütüphanesinde bulunan tm structini tanımlıyoruz.
                time_t zaman;

                t.tm_mday = gun;
                t.tm_mon = ay - 1;      // tm structında mon değişkeni 0-11 arası olduğu için 1 eksilterek ay değişkenimizi atıyoruz.
                t.tm_year = yil - 1900; // tm structında year değişkeni 1900'den itibaren kaç yıl geçtiğini tutması gerek o yüzden 1900 çıkarıyoruz.

                zaman = mktime(&t); // time.h kütüphanesinin içindeki mktime fonksiyonuna t structini vererek time_t haline dönüştürüyoruz.

                for (int j = 0; j < MAX_ODUNC_KITAP && odunc[j].kitapID != 0; j++)
                {
                    if (odunc[j].kitapID == kitap[i].ID)
                    {
                        odunc[j].oduncTarihi = zaman;             // time_t formatına dönüştürdüğümüz yeni tarihi ödünç listesinde de güncelliyoruz.
                        kacGundurOduncHesapla(odunc, time(NULL)); // ödünç tarihi güncellendiğinden burada da tekrar kaç gündür ödünç olduklarını hesaplamak gerekiyor.
                        dosyayaOduncEkle(odunc[j], j);            // ödünç dosyasına güncellememizi yazdırarak kalıcı hale getiriyoruz.
                        bulunan = 1;
                        break;
                    }
                }
                if (!bulunan)
                {
                    printf("\n%38s", "Bu kitap henuz odunc alinmamistir.");
                    duzenleme = 0; // bir düzenleme yapılamadığı için düzenleme değişkenini sıfırlıyoruz.
                }
                break;

            default:
                printf("\n%20s", "Gecersiz Secim!!");
                duzenleme = 0;
            }

            if (duzenleme == 1) // kullanıcıya işleminin yapılıp yapılmadığını gösteriyoruz.
            {
                dosyayaKitapEkle(kitap[i], i);
                printf("\n%30s", "Kitap Bilgisi Guncellendi.");
            }
            else
            {
                printf("\n%33s", "Kitap Bilgisi Guncellenemedi.");
            }
            break;
        }
    }
    if (bul == 0)
        printf("\n%21s", "Kitap Bulunamadi.");
}

void kitapSilme(kitaplar *kitap)
{
    char silAd[50] = "", silYazar[50] = "";
    int kitapVarMi = 0;
    printf("\n%43s", "Silmek istediginiz kitabin adini giriniz:");
    tamponTemizle();
    fgets(silAd, sizeof(silAd), stdin);
    yeniSatirDegistir(silAd);
    kucukHarfeDonustur(silAd);

    printf("%53s", "Silmek istediginiz kitabin yazarinin adini giriniz:");
    fgets(silYazar, sizeof(silYazar), stdin);
    yeniSatirDegistir(silYazar);
    kucukHarfeDonustur(silYazar);

    for (int i = 0; i < MAX_KITAP; i++)
    {
        if (strstr(kitap[i].kitapAdi, silAd) != NULL && strstr(kitap[i].yazarAdi, silYazar) != NULL)
        {
            kitapVarMi = 1;
            for (int j = i; j < MAX_KITAP - 1; j++) // silinmek istenen bulunduktan sonra dizideki en son elemandan bir önceki elemana kadar geziliyor.
            {
                kitap[j] = kitap[j + 1]; // silinecek elemandan sonraki her eleman bir sonrakine atanarak istenen eleman siliniyor.
            }

            memset(&kitap[MAX_KITAP - 1], 0, sizeof(kitaplar)); // dizinin en son elemanı iki kere tekrarlanmış olacağından en sonuncuyu siliyoruz.

            kitapSayac = 0; // idleri yeniden üretmek için ilk başta kitapSayac değişkenini sıfırlıyoruz.
            for (int k = 0; k < MAX_KITAP && kitap[k].ID != 0; k++)
            {
                kitap[k].ID = kitapIDUret(); // kaydırdığımız diziye artık yeni idlerini üretiyoruz ve id üretirken sayacı da arttırıyoruz.
            }

            FILE *kitapDosyasi = fopen("kitaplar.dat", "wb");
            if (kitapDosyasi == NULL)
            {
                printf("%28s\n", "Kitap dosyasi acilamadi!");
                return;
            }
            for (int k = 0; k < MAX_KITAP; k++)
            {
                if (kitap[k].kitapAdi[0] != '\0')
                    fwrite(&kitap[k], sizeof(kitaplar), 1, kitapDosyasi); // kitaplardaki sıralamayı ve idleri güncellediğimiz için yeniden dosyaya yazdırıyoruz.
            }
            fclose(kitapDosyasi);

            printf("%18s\n", "Kitap silindi.");
            break;
        }
    }
    if (kitapVarMi == 0)
        printf("%21s\n", "Kitap Bulunamadi.");
}

void gecikenKitaplar(oduncler *odunc, kitaplar *kitap)
{
    int gecikenVar = 0;
    for (int i = 0; i < MAX_ODUNC_KITAP; i++) // odunc dizisinde gezerek kitapların belirlenen maksimum süreyi aşıp aşmadıklarına bakıyor, aşanların ne kadar aştıklarını da yazdırıyor.
    {
        if (odunc[i].kitapID != 0 && odunc[i].kacGundurOdunc > MAX_SURE)
        {
            char *kitapAdi = NULL;
            for (int j = 0; j < MAX_KITAP; j++)
            {
                if (odunc[i].kitapID == kitap[j].ID)
                {
                    kitapAdi = kitap[j].kitapAdi;
                    break;
                }
            }
            if (kitapAdi != NULL)
            {
                int geciktirme = 0;
                geciktirme = odunc[i].kacGundurOdunc - MAX_SURE;
                printf("\n--%s kullanicisi %s kitabini %d gun geciktirdi.--", odunc[i].kullaniciAdi, kitapAdi, geciktirme);
                gecikenVar = 1;
            }
        }
    }

    if (gecikenVar == 0)
        printf("\n%34s", "Geciken kitap bulunmamaktadir.");
}

void kitapListesiniGoruntule(kitaplar *kitap)
{
    printf("\n%-6s%17s%48s%30s\n", "ID", "Tur", "Kitap Adi", "Yazar Adi");
    for (int i = 0; i < MAX_KITAP && kitap[i].ID != 0; i++)
    {
        printf("%d %19s %46s %+29s\n", kitap[i].ID, kitap[i].tur, kitap[i].kitapAdi, kitap[i].yazarAdi);
    }
}
void kullaniciListesiniGoruntule(kullanicilar *kullanici)
{
    printf("\n%29s%9s\n", "Kullanici Adi", "Rol");
    for (int i = 0; i < MAX_KULLANICI && kullanici[i].kullaniciAdi[0] != '\0'; i++)
    {
        printf("%29s%9s\n", kullanici[i].kullaniciAdi, kullanici[i].rol);
    }
}
void tureGoreAra(kitaplar *kitap)
{
    char arananTur[15];
    int bulundu = 0;
    printf("\n%34s", "Aramak istediginiz turu giriniz:");
    scanf("%s", arananTur);
    kucukHarfeDonustur(arananTur);
    for (int i = 0; i < MAX_KITAP && kitap[i].kitapAdi[0] != '\0'; i++)
    {
        if (strcmp(arananTur, kitap[i].tur) == 0)
        {
            printf("%8d--%s--%s\n", kitap[i].ID, kitap[i].kitapAdi, kitap[i].yazarAdi);
            bulundu = 1;
        } // kitap dizisinin içerisinde gezerek aynı türde olan kitapları arıyor ve yazdırıyor.
    }
    if (bulundu == 0)
        printf("\n%39s\n", "Bu turde hic kitap bulunmamaktadir.");
}

void yazaraGoreAra(kitaplar *kitap)
{
    char arananYazar[30];
    int bulundu = 0;
    printf("\n%36s", "Aramak istediginiz yazari giriniz:");
    tamponTemizle();
    fgets(arananYazar, sizeof(arananYazar), stdin);
    yeniSatirDegistir(arananYazar);
    kucukHarfeDonustur(arananYazar);
    for (int i = 0; i < MAX_KITAP && kitap[i].yazarAdi[0] != '\0'; i++)
    {
        if (strstr(arananYazar, kitap[i].yazarAdi) != NULL)
        {
            printf("%8d--%s--%s\n", kitap[i].ID, kitap[i].kitapAdi, kitap[i].yazarAdi);
            bulundu = 1;
        }
    }
    if (bulundu == 0)
        printf("\n%64s", "Aradiginiz yazara ait kitap kutuphanemizde bulunmamaktadir.");
}

void kitapAdinaGoreAra(kitaplar *kitap)
{
    char arananKitap[50];
    int bulunan = 0;
    printf("\n%43s", "Aramak istediginiz kitabin adini giriniz:");
    tamponTemizle();
    fgets(arananKitap, sizeof(arananKitap), stdin);
    yeniSatirDegistir(arananKitap);
    kucukHarfeDonustur(arananKitap);

    for (int i = 0; i < MAX_KITAP && kitap[i].kitapAdi[0] != '\0'; i++)
    {
        if (strstr(arananKitap, kitap[i].kitapAdi) != NULL)
        {
            printf("%8d--%s--%s\n", kitap[i].ID, kitap[i].kitapAdi, kitap[i].yazarAdi);
            bulunan = 1;
        }
    }
    if (bulunan == 0)
        printf("\n%62s", "Kutuphanemizde aradiginiz adda bir kitap bulunmamaktadir.");
}
void kitapOduncAl(kitaplar *kitap, oduncler odunc[], char kullaniciAdi[])
{
    char istenenKitapAdi[50];
    char istenenYazarAdi[30];
    int bulundu = 0;

    printf("%48s", "Odunc almak istediginiz kitabin adini giriniz:");
    fgets(istenenKitapAdi, sizeof(istenenKitapAdi), stdin);
    yeniSatirDegistir(istenenKitapAdi);
    printf("%51s", "Odunc almak istediginiz kitabin yazarini giriniz:");
    fgets(istenenYazarAdi, sizeof(istenenYazarAdi), stdin);
    yeniSatirDegistir(istenenYazarAdi);
    for (int i = 0; i < MAX_KITAP && kitap[i].kitapAdi[0] != '\0'; i++)
    {
        if (strstr(istenenKitapAdi, kitap[i].kitapAdi) != NULL && strstr(istenenYazarAdi, kitap[i].yazarAdi) != NULL) // türkçe karakter farklılığı olmaması için strstr kullanıyoruz.
        {
            oduncKontrolEtme(kitap[i].ID, odunc, kullaniciAdi); // kitap id ve kullanıcı adına göre kitabın alınabilir mi olduğunu kontrol ediyor ve şartlar sağlanıyorsa verme işlemini yapıyor.
            bulundu = 1;
            break;
        }
    }
    if (!bulundu)
        printf("\n%52s", "Kutuphanemizde boyle bir kitap bulunmamaktadir.");
}

void oduncKontrolEtme(int kitapID, oduncler odunc[], char kullaniciAdi[])
{
    int kacKitabiVar = 0, j = 0;
    for (int i = 0; i < MAX_ODUNC_KITAP; i++) // burada ödünçler dizisinin içerisinde gezerek kitabın ödünç durumunu kontrol ediyoruz, ödünç verildiyse fonksiyon return ile sonlanıyor.
    {
        if (odunc[i].kitapID == kitapID && odunc[i].kullaniciAdi[0] != '\0')
        {
            printf("\n%47s", "Uzgunuz, bu kitap zaten odunc verilmistir.");
            return;
        }
    }
    for (int i = 0; i < MAX_ODUNC_KITAP; i++)
    {
        if (strcmp(kullaniciAdi, odunc[i].kullaniciAdi) == 0)
            kacKitabiVar++; // kullanıcının kaç tane kitabı ödünç aldığı hesaplanıyor.
    }
    if (kacKitabiVar >= MAX_ODUNC)
        printf("\nMaksimum odunc kitap alma sayisina ulastiginizdan daha fazla kitap alamazsiniz.");
    else
    {
        while (j < MAX_ODUNC_KITAP && odunc[j].kullaniciAdi[0] != '\0')
        {
            j++;
        } // ödünçleri tutan dizideki boş eleman aranıyor.
        strcpy(odunc[j].kullaniciAdi, kullaniciAdi);
        odunc[j].kitapID = kitapID;
        odunc[j].oduncTarihi = time(NULL);
        odunc[j].kacGundurOdunc = 0;
        dosyayaOduncEkle(odunc[j], j); // ödünç işlemi kalıcı olması için dosyaya yazdırılıyor.
        printf("%37s", "Kitap basariyla odunc alinmistir.");
    }
}

void kacGundurOduncHesapla(oduncler *odunc, time_t suan) // double türünden bir değişkende ne kadar süredir ödünç olduğunu bulup sonra bunu güne çeviriyoruz, odunc dizisindeki ilgili kısma atıyoruz.
{
    double fark_saniye = 0;
    for (int i = 0; i < MAX_ODUNC_KITAP; i++)
    {
        if (odunc[i].oduncTarihi != 0)
        {
            fark_saniye = difftime(suan, odunc[i].oduncTarihi);
            odunc[i].kacGundurOdunc = (int)(fark_saniye / (60 * 60 * 24));
        }
        else // ödünç tarihi zaten 0 ise daha ödünç alınmamıştır bu yüzden kacGundurOdunc kısmını da çöp değer olmasın diye sıfırlıyoruz.
        {
            odunc[i].kacGundurOdunc = 0;
        }
    }
}

void kitapIadeEt(char *kullaniciAdi, oduncler *odunc, kitaplar *kitap)
{
    char iadeEdilecek[50];
    int iadeEdilecekID = 0, bulunan = 0;
    printf("\n%47s", "Iade etmek istediginiz kitabin adini giriniz:");
    fgets(iadeEdilecek, sizeof(iadeEdilecek), stdin);
    yeniSatirDegistir(iadeEdilecek);
    kucukHarfeDonustur(iadeEdilecek);
    for (int i = 0; i < MAX_KITAP; i++) // girilen kitap adından id'sini buluyoruz.
    {
        if (strstr(iadeEdilecek, kitap[i].kitapAdi) != NULL) // türkçe karakter farklılığı olmasın diye strstr ile kontrol yapıyoruz.
        {
            iadeEdilecekID = kitap[i].ID;
            break;
        }
    }
    if (iadeEdilecekID == 0)
    {
        printf("\n%36s", "Boyle bir kitap bulunmamaktadir.");
        return;
    }
    for (int j = 0; j < MAX_ODUNC_KITAP; j++)
    {
        if (odunc[j].kitapID == iadeEdilecekID && strcmp(odunc[j].kullaniciAdi, kullaniciAdi) == 0) // kitap adı ve ödünçlerdeki kullanıcı adı eşleşmesine bakıyoruz.
        {
            odunc[j].kacGundurOdunc = 0;
            odunc[j].kitapID = 0;
            odunc[j].kullaniciAdi[0] = '\0';
            odunc[j].oduncTarihi = 0;
            printf("\n%36s", "Kitap basariyla iade edilmistir.");
            dosyayaOduncEkle(odunc[j], j); // iademizin kalıcı olması için dosyaya yazdırıyoruz.
            bulunan = 1;
            break;
        }
    }

    if (bulunan == 0)
        printf("\n%39s", "Boyle bir kitap odunc almamissiniz.");
}
void kitaplariniGoruntule(char *kullaniciAdi, oduncler *odunc, kitaplar *kitap)
{
    int kitapVar = 0;
    printf("\n%18s\n", "Kitaplariniz:");
    for (int i = 0; i < MAX_ODUNC_KITAP; i++)
    {
        if (strcmp(kullaniciAdi, odunc[i].kullaniciAdi) == 0)
        {
            for (int j = 0; j < MAX_KITAP; j++)
            {
                if (odunc[i].kitapID == kitap[j].ID)
                {
                    printf("%6d-%s-%d gundur sizdedir.\n", odunc[i].kitapID, kitap[j].kitapAdi, odunc[i].kacGundurOdunc);
                    kitapVar = 1;
                    break;
                }
            }
        }
    }
    if (kitapVar == 0)
        printf("%30s\n", "Kitabiniz bulunmamaktadir.");
}
int baskaIslem()
{
    char cevap[6];
    printf("\n%37s\n%40s", "Baska Islem Yapmak Ister Misiniz?", "(evet veya hayir ile Yanit Veriniz.):");
    scanf("%5s", cevap);
    kucukHarfeDonustur(cevap);

    while (strcmp(cevap, "evet") != 0 && strcmp(cevap, "hayir") != 0) // cevap istenen biçimde olana kadar döngü devam ediyor.
    {
        printf("\n%21s", "Gecersiz cevap!!");
        printf("\n%37s\n%40s", "Baska Islem Yapmak Ister Misiniz?", "(evet veya hayir ile Yanit Veriniz.):");
        scanf("%5s", cevap);
        kucukHarfeDonustur(cevap);
    }

    if (strcmp(cevap, "hayir") == 0)
    {
        printf("\n%36s", "Sistemimizden Ayriliyorsunuz...");
        return 0;
    }
    else
        return 1;
}
void kucukHarfeDonustur(char *str) // girişlerde büyük-küçük harf duyarlılığı olmasın diye kullanıyoruz.
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = tolower(str[i]);
    }
}
void yeniSatirDegistir(char *str) // fgets'in eklediği '\n' karakterini '\0' karakterine dönüştürmek için kullanıyoruz.
{
    str[strcspn(str, "\n")] = '\0';
}
void tamponTemizle() // scanf sonrası kalan karakterlerin temizliği için kullanıyoruz.
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}