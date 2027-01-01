#pragma once

#include <string>
#include <vector>

namespace okul {

struct HarfAraligi {
    double alt;  // bu harf için gereken en düşük ortalama
    const char* harf;
    double katsayi;  // 4'lük sistemdeki karşılığı
};

const std::vector<HarfAraligi>& harfTablosu();  // AA'dan FF'ye

// Önce iki ondalığa yuvarlar, yoksa bellekte 89.99999 duran 90 BA olurdu.
std::string harfNotu(double ortalama);
double harfKatsayisi(double ortalama);

}  // namespace okul
