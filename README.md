# NotDefteri

Öğrencilerin derslerini ve notlarını tutan küçük bir konsol programı. Sınav, ödev ve proje notlarını girersin; program ortalamayı, harf notunu ve GANO'yu hesaplayıp karneyi yazar.

KTÜ Bilgisayar Bilimleri, BILB2001 Yazılım Geliştirme I dönem projesi (Proje 1).

**Hazırlayan:** Can Aydın, 453746. Proje tek kişilik.

Kodun yazımında Claude kullanıldı. Hangi kısımda nasıl kullanıldığı `docs/rapor.pdf` dosyasının 6. bölümünde.

## Nasıl çalıştırılır?

C++20 destekleyen bir derleyici ve CMake 3.20 ya da üstü gerekiyor.

**Windows (MSYS2, g++)**, PowerShell'de:

```
$env:Path += ";C:\msys64\usr\bin"
cmake -S . -B build -G "MSYS Makefiles"
cmake --build build
.\build\uygulama.exe
```

Projeyi `C:\projeler\NotDefteri` gibi kısa bir yola koy. Yol çok uzun olunca Windows derlemede hata veriyor.

**Windows (Visual Studio 2022)**

```
cmake -S . -B build
cmake --build build
.\build\Debug\uygulama.exe
```

**macOS / Linux**

```
cmake -S . -B build
cmake --build build
./build/uygulama
```

## İlk deneme

Elle veri girmeden denemek için menüden **7**'yi seç. Beş öğrenci, üç ders ve notları yüklenir. Sonra **5**'i seçip `202612345` yaz, Ayşe'nin karnesi gelir:

```
--- Karne: Ayşe Yılmaz (202612345) ---
BILB2001 Yazılım Geliştirme I (5 kredi)
  Sınav  Ara Sınav        %40   78.0
  Ödev   Lab Ödevleri     %20   80.0  (ham 90, 1 gün gecikme)
  Proje  Dönem Projesi    %40   88.0
  Ortalama: 82.4   Harf: BB
GANO: 3.00
```

Yanlış bir şey yazarsan program kapanmaz, neyin yanlış olduğunu söyleyip menüye döner.

## Notlar nasıl hesaplanıyor?

- Ödev geç teslim edildiyse her gün için 10 puan düşer. Puan sıfırın altına inmez.
- Projede raporun payı %40, sunumun payı %60.
- Bir dersteki ağırlıkların toplamı 100'ü geçemez. 100'den azsa karnede uyarı çıkar.
- Henüz notu girilmemiş ders GANO'yu etkilemez.
- FD ve FF alanlar kalmış sayılır.

## Testler

Derledikten sonra:

```
ctest --test-dir build --output-on-failure
```

Visual Studio kullanıyorsan komuta `-C Debug` ekle.

## Ek puan maddeleri

Altı maddenin hepsi yapıldı:

| Madde | Menüde | Kod |
|---|---|---|
| E1 Onur listesi (öbek) | 10 | `include/obek.hpp` |
| E2 Alfabetik liste (ikili arama ağacı) | 9 | `include/arama_agaci.hpp` |
| E3 Numarayla hızlı arama (hash tablosu) | 4, 5 | `include/hash_tablosu.hpp` |
| E4 Hata sınıfları | hepsi | `include/hatalar.hpp` |
| E5 Sıralı liste, kalanlar, histogram | 11 | `include/algoritmalar.hpp`, `src/raporlar.cpp` |
| E6 Dosyaya kaydetme ve yükleme | 12, 13 | `src/dosya.cpp` |

Kaydettiğin veriler, programı çalıştırdığın klasörde `notdefteri.txt` adıyla durur.
