#include "raporlar.hpp"

#include <algorithm>

#include "algoritmalar.hpp"
#include "harf_notu.hpp"

namespace okul {

DersOzeti dersOzeti(const std::vector<DersSonucu>& sonuclar) {
    DersOzeti ozet;
    if (sonuclar.empty()) return ozet;

    ozet.enYuksek = ozet.enDusuk = sonuclar.front().ortalama;
    double toplam = 0;
    for (const auto& s : sonuclar) {
        toplam += s.ortalama;
        ozet.enYuksek = std::max(ozet.enYuksek, s.ortalama);
        ozet.enDusuk = std::min(ozet.enDusuk, s.ortalama);
        ++ozet.ogrenciSayisi;
    }
    ozet.ortalama = toplam / ozet.ogrenciSayisi;
    return ozet;
}

std::vector<DersSonucu> ortalamayaGoreSirali(std::vector<DersSonucu> sonuclar) {
    sirala(sonuclar, [](const DersSonucu& a, const DersSonucu& b) {
        return a.ortalama > b.ortalama;
    });
    return sonuclar;
}

std::vector<DersSonucu> kalanlar(const std::vector<DersSonucu>& sonuclar) {
    return filtrele(sonuclar, [](const DersSonucu& s) {
        std::string harf = harfNotu(s.ortalama);
        return harf == "FD" || harf == "FF";
    });
}

std::vector<std::pair<std::string, int>> harfHistogrami(const std::vector<DersSonucu>& sonuclar) {
    std::vector<std::pair<std::string, int>> histogram;
    for (const auto& aralik : harfTablosu()) {
        int sayi = 0;
        for (const auto& s : sonuclar) {
            if (harfNotu(s.ortalama) == aralik.harf) ++sayi;
        }
        histogram.emplace_back(aralik.harf, sayi);
    }
    return histogram;
}

}  // namespace okul
