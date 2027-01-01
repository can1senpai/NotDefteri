#include "harf_notu.hpp"

#include <cmath>

namespace okul {

const std::vector<HarfAraligi>& harfTablosu() {
    static const std::vector<HarfAraligi> tablo = {
        {90, "AA", 4.0}, {85, "BA", 3.5}, {80, "BB", 3.0}, {75, "CB", 2.5}, {70, "CC", 2.0},
        {65, "DC", 1.5}, {60, "DD", 1.0}, {50, "FD", 0.5}, {0, "FF", 0.0}};
    return tablo;
}

namespace {

const HarfAraligi& aralikBul(double ortalama) {
    double yuvarlanmis = std::round(ortalama * 100) / 100;
    for (const auto& aralik : harfTablosu()) {
        if (yuvarlanmis >= aralik.alt) return aralik;
    }
    return harfTablosu().back();
}

}  // namespace

std::string harfNotu(double ortalama) { return aralikBul(ortalama).harf; }

double harfKatsayisi(double ortalama) { return aralikBul(ortalama).katsayi; }

}  // namespace okul
