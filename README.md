# NotDefteri

Öğrenci not yönetim sistemi. KTÜ Bilgisayar Bilimleri, BILB2001 Yazılım Geliştirme I dönem projesi (Proje 1).

Dersleri, öğrencileri ve notları tutan bir konsol programı. Sınav, ödev ve proje notlarını kendi kurallarıyla puanlar; ağırlıklı ortalamayı, harf notunu ve GANO'yu hesaplar.

## Hazırlayan

Can Aydın, 453746 (tek kişilik proje)

Kodun yazımında Claude kullanıldı, ayrıntısı `docs/rapor.pdf` bölüm 6'da.

Demo videosu: _bağlantı eklenecek_

## Derleme ve çalıştırma

C++20 destekli bir derleyici ve CMake 3.20+ gerekir.

**macOS / Linux**

```
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure
```

**Windows, Visual Studio 2022**

```
cmake -S . -B build
cmake --build build
.\build\Debug\uygulama.exe
ctest --test-dir build -C Debug --output-on-failure
```

**Windows, MSYS2 (g++), PowerShell**

```
$env:Path += ";C:\msys64\usr\bin"
cmake -S . -B build -G "MSYS Makefiles"
cmake --build build
.\build\uygulama.exe
ctest --test-dir build --output-on-failure
```

Projeyi kısa bir klasör yoluna koyun (ör. `C:\projeler\NotDefteri`). Çok uzun yollarda Windows'un yol sınırı derlemeyi bozuyor.

## Örnek veri

Menüden 7'yi seçince 5 öğrenci, 3 ders ve notları yüklenir. Sonra 5'i seçip `202612345` yazınca:

```
--- Karne: Ayşe Yılmaz (202612345) ---
BILB2001 Yazılım Geliştirme I (5 kredi)
  Sınav  Ara Sınav        %40   78.0
  Ödev   Lab Ödevleri     %20   80.0  (ham 90, 1 gün gecikme)
  Proje  Dönem Projesi    %40   88.0
  Ortalama: 82.4   Harf: BB
GANO: 3.00
```

## Kurallar

- Ödevde her gecikme günü 10 puan düşürür, puan sıfırın altına inmez.
- Proje puanı raporun %40'ı ile sunumun %60'ının toplamıdır.
- Bir dersteki ağırlıkların toplamı 100'ü aşamaz. 100'den azsa karnede uyarı çıkar.
- Notu girilmemiş ders GANO'ya katılmaz.
- FD ve FF alanlar "kalanlar" listesine girer.

## Ek puan maddeleri

| Madde | Nerede | Menü |
|---|---|---|
| E1 Onur listesi (öbek) | `include/obek.hpp` | 10 |
| E2 Alfabetik liste (ikili arama ağacı) | `include/arama_agaci.hpp` | 9 |
| E3 Numaraya göre arama (hash tablosu) | `include/hash_tablosu.hpp` | 4, 5 |
| E4 Hata sınıfları | `include/hatalar.hpp` | hepsi |
| E5 Sıralı liste, kalanlar, histogram | `include/algoritmalar.hpp`, `src/raporlar.cpp` | 11 |
| E6 Dosyaya kaydetme ve yükleme | `src/dosya.cpp` | 12, 13 |

Kayıt dosyası, programın çalıştığı klasördeki `notdefteri.txt` dosyasıdır.
