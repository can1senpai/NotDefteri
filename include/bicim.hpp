#pragma once

#include <cstddef>
#include <string>

namespace okul {

// size() bayt sayar: "Şule" 5 bayt ama 4 harf.
std::size_t harfSayisi(const std::string& metin);

// Metni boşlukla doldurur. setw Türkçe harflerde sütunu kaydırdığı için bunu yazdık.
std::string solaYasla(const std::string& metin, std::size_t genislik);

// 82.4, 78.0, 89.96 gibi: en az bir, en çok iki basamak.
std::string ondalik(double sayi);

// Türk alfabesinde a, b'den önce mi gelir?
bool turkceOnce(const std::string& a, const std::string& b);

}  // namespace okul
