#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "bicim.hpp"
#include "dosya.hpp"
#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "raporlar.hpp"
#include "sinav.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

using namespace okul;

const std::string DOSYA_ADI = "notdefteri.txt";

// Giriş kapanınca (Ctrl+Z) fırlatılır, yoksa okuma döngüsü hiç bitmez.
struct GirisBitti {};

std::string satirOku(const std::string& soru) {
    std::cout << soru;
    std::string satir;
    if (!std::getline(std::cin, satir)) throw GirisBitti{};
    // baştaki ve sondaki boşlukları at
    std::size_t bas = satir.find_first_not_of(" \t\r");
    if (bas == std::string::npos) return "";
    std::size_t son = satir.find_last_not_of(" \t\r");
    return satir.substr(bas, son - bas + 1);
}

// Geçerli bir sayı girilene kadar sorar. "12abc" de kabul edilmez.
template <typename Sayi>
Sayi sayiOku(const std::string& soru) {
    std::string satir = satirOku(soru);
    while (true) {
        for (char& c : satir) {
            if (c == ',') c = '.';  // 78,5 yazılabilsin
        }
        std::istringstream is(satir);
        Sayi sayi{};
        char fazlalik;
        if (is >> sayi && !(is >> fazlalik)) return sayi;
        satir = satirOku("Lütfen bir sayı girin: ");
    }
}

void ogrenciEkle(NotDefteri& defter) {
    std::string no = satirOku("Öğrenci no (9 rakam): ");
    std::string ad = satirOku("Ad: ");
    std::string soyad = satirOku("Soyad: ");
    Ogrenci ogrenci(no, ad, soyad);
    defter.ogrenciEkle(ogrenci);
    std::cout << "Eklendi: " << ogrenci << '\n';
}

void dersTanimla(NotDefteri& defter) {
    std::string kod = satirOku("Ders kodu: ");
    std::string ad = satirOku("Ders adı: ");
    int kredi = sayiOku<int>("Kredi: ");
    defter.dersEkle(kod, ad, kredi);
    std::cout << "Ders tanımlandı: " << kod << ' ' << ad << '\n';
}

std::string dersKoduOku(const NotDefteri& defter) {
    std::cout << "Dersler:";
    for (const auto& ders : defter.dersler()) std::cout << ' ' << ders->kod;
    std::cout << '\n';
    std::string kod = satirOku("Ders kodu: ");
    defter.dersBul(kod);  // ders yoksa burada hata verir
    return kod;
}

void derseKaydet(NotDefteri& defter) {
    std::string no = satirOku("Öğrenci no: ");
    const Ogrenci& ogrenci = defter.karne(no).ogrenci();
    std::string kod = dersKoduOku(defter);
    defter.derseKaydet(no, defter.dersBul(kod));
    std::cout << ogrenci << " -> " << kod << " kaydı yapıldı.\n";
}

void notGir(NotDefteri& defter) {
    std::string no = satirOku("Öğrenci no: ");
    std::cout << defter.karne(no).ogrenci() << '\n';
    DersKaydi& kayit = defter.kayit(no, dersKoduOku(defter));

    int tur = sayiOku<int>("Tür (1: Sınav, 2: Ödev, 3: Proje): ");
    if (tur < 1 || tur > 3) {
        std::cout << "Geçersiz tür.\n";
        return;
    }
    std::string ad = satirOku("Değerlendirmenin adı: ");
    double agirlik = sayiOku<double>("Ağırlık (%): ");

    if (tur == 1) {
        double puan = sayiOku<double>("Puan: ");
        kayit += std::make_unique<Sinav>(ad, agirlik, puan);
    } else if (tur == 2) {
        double ham = sayiOku<double>("Ham puan: ");
        int gecikme = sayiOku<int>("Kaç gün gecikti: ");
        kayit += std::make_unique<Odev>(ad, agirlik, ham, gecikme);
    } else {
        double rapor = sayiOku<double>("Rapor puanı: ");
        double sunum = sayiOku<double>("Sunum puanı: ");
        kayit += std::make_unique<Proje>(ad, agirlik, rapor, sunum);
    }
    std::cout << "Not girildi.\n" << kayit;
}

void karneGoster(const NotDefteri& defter) {
    std::cout << defter.karne(satirOku("Öğrenci no: "));
}

void dersRaporu(const NotDefteri& defter) {
    std::string kod = dersKoduOku(defter);
    DersOzeti ozet = dersOzeti(defter.dersSonuclari(kod));
    std::cout << "--- " << kod << ' ' << defter.dersBul(kod)->ad << " ---\n";
    if (ozet.ogrenciSayisi == 0) {
        std::cout << "Bu derste notu girilmiş öğrenci yok.\n";
        return;
    }
    std::cout << "Notu girilen öğrenci: " << ozet.ogrenciSayisi << '\n'
              << "Ortalama : " << ondalik(ozet.ortalama) << '\n'
              << "En yüksek: " << ondalik(ozet.enYuksek) << '\n'
              << "En düşük : " << ondalik(ozet.enDusuk) << '\n';
}

void ornekVeriYukle(NotDefteri& defter) {
    defter.ornekVeriEkle();
    std::cout << defter.ogrenciler().boyut() << " öğrenci ve " << defter.dersler().size()
              << " ders yüklendi. Örnek numara: 202612345\n";
}

void ogrencileriListele(const NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) std::cout << "Kayıtlı öğrenci yok.\n";
    for (const auto& o : defter.ogrenciler()) std::cout << o << '\n';
}

void alfabetikListele(const NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) std::cout << "Kayıtlı öğrenci yok.\n";
    for (const Ogrenci* o : defter.alfabetikListe()) {
        std::cout << solaYasla(o->soyad(), 15) << solaYasla(o->ad(), 15) << o->no() << '\n';
    }
}

void onurListesi(const NotDefteri& defter) {
    int n = sayiOku<int>("Kaç öğrenci: ");
    if (n <= 0) {
        std::cout << "Sayı pozitif olmalı.\n";
        return;
    }
    int sira = 1;
    for (const auto& [gano, no] : defter.onurListesi(static_cast<std::size_t>(n))) {
        std::ostringstream ganoMetni;
        ganoMetni << std::fixed << std::setprecision(2) << gano;
        std::cout << sira++ << ". " << ganoMetni.str() << "  " << defter.karne(no).ogrenci()
                  << '\n';
    }
    if (sira == 1) std::cout << "Notu girilmiş öğrenci yok.\n";
}

void sonuclariYaz(const std::vector<DersSonucu>& sonuclar) {
    if (sonuclar.empty()) std::cout << "  (yok)\n";
    for (const auto& s : sonuclar) {
        std::cout << "  " << solaYasla(ondalik(s.ortalama), 7) << harfNotu(s.ortalama) << "  "
                  << *s.ogrenci << '\n';
    }
}

void sinifRaporu(const NotDefteri& defter) {
    std::vector<DersSonucu> sonuclar = defter.dersSonuclari(dersKoduOku(defter));
    std::cout << "Ortalamaya göre:\n";
    sonuclariYaz(ortalamayaGoreSirali(sonuclar));
    std::cout << "Kalanlar (FD, FF):\n";
    sonuclariYaz(kalanlar(sonuclar));
    std::cout << "Harf notu dağılımı:\n";
    for (const auto& [harf, sayi] : harfHistogrami(sonuclar)) {
        std::cout << "  " << harf << " | " << std::string(static_cast<std::size_t>(sayi), '#')
                  << ' ' << sayi << '\n';
    }
}

void dosyayaYaz(const NotDefteri& defter) {
    dosyayaKaydet(defter, DOSYA_ADI);
    std::cout << defter.ogrenciler().boyut() << " öğrenci " << DOSYA_ADI
              << " dosyasına kaydedildi.\n";
}

void dosyadanOku(NotDefteri& defter) {
    // Ayrı bir deftere yüklüyoruz ki dosya bozuksa eldeki veri kaybolmasın.
    NotDefteri yeni = dosyadanYukle(DOSYA_ADI);
    if (!defter.ogrenciler().bosMu() || !defter.dersler().empty()) {
        std::string yanit = satirOku("Bellekteki veriler silinip dosyadakiler gelecek. (e/h): ");
        if (yanit != "e" && yanit != "E") {
            std::cout << "Vazgeçildi.\n";
            return;
        }
    }
    defter = std::move(yeni);
    std::cout << defter.ogrenciler().boyut() << " öğrenci yüklendi.\n";
}

void menuYaz() {
    std::cout << "\n====== NotDefteri ======\n"
                 " 1) Öğrenci ekle        2) Ders tanımla       3) Derse kaydet\n"
                 " 4) Not gir             5) Karne göster       6) Ders raporu\n"
                 " 7) Örnek veri yükle    8) Öğrenci listesi    9) Alfabetik liste\n"
                 "10) Onur listesi       11) Sınıf raporu      12) Dosyaya kaydet\n"
                 "13) Dosyadan yükle      0) Çıkış\n";
}

void secimiUygula(int secim, NotDefteri& defter) {
    switch (secim) {
        case 1: ogrenciEkle(defter); break;
        case 2: dersTanimla(defter); break;
        case 3: derseKaydet(defter); break;
        case 4: notGir(defter); break;
        case 5: karneGoster(defter); break;
        case 6: dersRaporu(defter); break;
        case 7: ornekVeriYukle(defter); break;
        case 8: ogrencileriListele(defter); break;
        case 9: alfabetikListele(defter); break;
        case 10: onurListesi(defter); break;
        case 11: sinifRaporu(defter); break;
        case 12: dosyayaYaz(defter); break;
        case 13: dosyadanOku(defter); break;
        default: std::cout << "Böyle bir seçenek yok.\n";
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // Türkçe harfler için
    SetConsoleCP(CP_UTF8);
#endif

    NotDefteri defter;
    try {
        while (true) {
            menuYaz();
            int secim = sayiOku<int>("Seçiminiz: ");
            if (secim == 0) break;
            try {
                secimiUygula(secim, defter);
            } catch (const NotDefteriHatasi& hata) {
                std::cout << "Hata: " << hata.what() << '\n';
            }
        }
    } catch (const GirisBitti&) {
        std::cout << '\n';
    }
    std::cout << "Görüşmek üzere.\n";
}
