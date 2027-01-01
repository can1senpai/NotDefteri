#include "degerlendirme.hpp"

#include <utility>

#include "bicim.hpp"
#include "hatalar.hpp"

namespace okul {

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(std::move(ad)), agirlik_(agirlik) {
    if (agirlik_ <= 0 || agirlik_ > 100) {
        throw AgirlikHatasi("Ağırlık 0'dan büyük, en çok 100 olmalı: " + ondalik(agirlik_));
    }
}

double Degerlendirme::puanDogrula(double puan) {
    if (puan < 0 || puan > 100) {
        throw GecersizNot("Puan 0-100 arasında olmalı: " + ondalik(puan));
    }
    return puan;
}

}  // namespace okul
