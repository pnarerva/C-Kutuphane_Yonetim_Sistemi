# Kütüphane Yönetim Sistemi

[English README](README.md)

## Proje Hakkında
Bu proje, bir kütüphanenin kitap ve üye yönetimini gerçekleştiren C dilinde yazılmış bir konsol uygulamasıdır. Sistem, kitapların ödünç verilmesi, iadesinin alınması, kullanıcı yönetimi ve çeşitli arama işlemlerini desteklemektedir.

## Özellikler

### Admin Özellikleri
- **Yeni Kullanıcı Ekleme**: Sisteme yeni öğrenci veya personel kaydı oluşturma
- **Kitap Ekleme**: Kütüphaneye yeni kitap ekleme
- **Kitap Güncelleme**: Kitap bilgilerini (ad, yazar, tür, ödünç tarihi) düzenleme
- **Kitap Silme**: Kütüphaneden kitap silme
- **Geciken Kitapları Görüntüleme**: 15 günü aşan ödünçleri listeleme
- **Kitap Listesi**: Tüm kitapların komplet listesini görüntüleme
- **Kullanıcı Listesi**: Sistemdeki tüm kullanıcıları listeleme

### Kullanıcı Özellikleri
- **Kitap Arama**: 
  - Türe göre arama
  - Yazara göre arama
  - Kitap adına göre arama
- **Kitap Ödünç Alma**: Maksimum 3 kitap ödünç alabilme (15 gün süreli)
- **Kitap İade Etme**: Ödünç alınan kitapları kütüphaneye iade etme
- **Kitaplarını Görüntüleme**: Ödünç aldığı kitapları ve kaç gündür tuttuğunu görme
- **Kitap Listesi**: Kütüphanedeki tüm kitapları görüntüleme

## Teknik Özellikler

### Veri Yapıları
- **Kullanıcılar**: Kullanıcı adı, şifre, rol (admin/öğrenci/personel)
- **Kitaplar**: Kitap adı, yazar, tür, kimlik numarası
- **Ödünçler**: Kitap ID, ödünç tarihi, ödünç süresi, kullanıcı adı

### Veritabanı
Sistem, verileri binary formatında `.dat` dosyalarında depolar:
- `kullanicilar.dat` - Kullanıcı bilgileri
- `kitaplar.dat` - Kitap bilgileri
- `oduncler.dat` - Ödünç işlem bilgileri

### Sınırlamalar
- Maksimum 101 kullanıcı (1 admin + 100 diğer)
- Maksimum 500 kitap
- Maksimum 3 kitap per kullanıcı
- Maksimum 15 gün ödünç süresi

## Gereksinimler

- **C Derleyicisi**: GCC veya uyumlu bir C derleyicisi
- **MinGW** (Windows için) veya **GCC** (Linux/Mac için)
- **Kütüphaneler**: Standart C kütüphaneleri (stdio.h, stdlib.h, time.h, string.h, ctype.h)

## Derleme ve Çalıştırma

### Windows (GCC/MinGW ile)
```bash
gcc -o kutuphane_proje.exe kutuphane_proje.c
kutuphane_proje.exe
```

### Linux/Mac (GCC ile)
```bash
gcc -o kutuphane_proje kutuphane_proje.c
./kutuphane_proje
```

## Varsayılan Kimlik Bilgileri

### Admin Hesabı
- **Kullanıcı Adı**: admin
- **Şifre**: admin123

### Test Öğrenci Hesabı
- **Kullanıcı Adı**: ogrenci1
- **Şifre**: ogrenci1

## Varsayılan Kitap

Sistem başlangıçta bir varsayılan kitap ile başlar:
- **Kitap Adı**: nutuk
- **Yazar**: mustafa kemal ataturk
- **Tür**: soylev

## Kullanım Talimatları

1. **Programı Çalıştırma**: Derlenmiş dosyayı çalıştırın
2. **Giriş Yapma**: Kullanıcı adı ve şifre ile sisteme giriş yapın
3. **Menu Seçimi**: Rol (admin/kullanıcı) uyarınca menüdeki işlemlerden birini seçin
4. **İşlem Yapma**: İlgili seçeneği ve gerekli bilgileri girin
5. **Devam Etme**: İşlem bittikten sonra başka işlem yapmak isteyip istemediğini belirtiniz

## Dosya Yapısı

```
library-management-system/
├── kutuphane_proje.c       # Ana program dosyası
├── README.md               # Bu dosya
├── kullanicilar.dat        # Kullanıcı veritabanı (otomatik oluşturulur)
├── kitaplar.dat            # Kitap veritabanı (otomatik oluşturulur)
└── oduncler.dat            # Ödünç işlem veritabanı (otomatik oluşturulur)
```

## Önemli Notlar

- Sistem otomatik olarak veri dosyaları oluşturur (ilk çalıştırmada)
- Her program başlatıldığında ödünç süreleri güncellenir
- Girişlerde Türkçe karakter kullanılmamalıdır (ör. `öğrenci` yerine `ogrenci`)
- Veriler binary formatında depolandığı için doğrudan dosyaları açmak mümkün değildir

## Geliştirici Bilgisi

Pınar Erva Gündağ

## Lisans

Bu proje eğitim amaçlı geliştirilmiştir.
