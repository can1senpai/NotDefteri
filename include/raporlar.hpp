#pragma once

#include <string>
#include <utility>
#include <vector>

#include "ogrenci.hpp"

namespace okul {

struct DersSonucu {
    const Ogrenci* ogrenci;  // gözlemci
    double ortalama;
};

struct DersOzeti {
    int ogrenciSayisi = 0;
    double ortalama = 0;
    double enYuksek = 0;
    double enDusuk = 0;
};

DersOzeti dersOzeti(const std::vector<DersSonucu>& sonuclar);

// En yüksekten en düşüğe
std::vector<DersSonucu> ortalamayaGoreSirali(std::vector<DersSonucu> sonuclar);

// FD ya da FF alanlar
std::vector<DersSonucu> kalanlar(const std::vector<DersSonucu>& sonuclar);

// Her harften kaç kişi var: (harf, sayı)
std::vector<std::pair<std::string, int>> harfHistogrami(const std::vector<DersSonucu>& sonuclar);

}  // namespace okul
