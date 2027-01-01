#include "bicim.hpp"

#include <iomanip>
#include <sstream>
#include <vector>

namespace okul {

std::size_t harfSayisi(const std::string& metin) {
    std::size_t sayi = 0;
    for (char c : metin) {
        unsigned char u = static_cast<unsigned char>(c);
        if ((u & 0xC0) != 0x80) ++sayi;  // UTF-8 devam baytlarını sayma
    }
    return sayi;
}

std::string solaYasla(const std::string& metin, std::size_t genislik) {
    std::size_t uzunluk = harfSayisi(metin);
    if (uzunluk >= genislik) return metin;
    return metin + std::string(genislik - uzunluk, ' ');
}

std::string ondalik(double sayi) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << sayi;
    std::string metin = os.str();
    if (metin.back() == '0') metin.pop_back();
    return metin;
}

namespace {

const std::vector<std::string> KUCUK = {
    "a", "b", "c", "ç", "d", "e", "f", "g", "ğ", "h", "ı", "i", "j", "k", "l", "m",
    "n", "o", "ö", "p", "q", "r", "s", "ş", "t", "u", "ü", "v", "w", "x", "y", "z"};
const std::vector<std::string> BUYUK = {
    "A", "B", "C", "Ç", "D", "E", "F", "G", "Ğ", "H", "I", "İ", "J", "K", "L", "M",
    "N", "O", "Ö", "P", "Q", "R", "S", "Ş", "T", "U", "Ü", "V", "W", "X", "Y", "Z"};

// Her harfi alfabedeki sıra numarasına çevirir: "Çağ" -> 3, 0, 8
std::vector<int> harfSiralari(const std::string& metin) {
    std::vector<int> siralar;
    std::size_t i = 0;
    while (i < metin.size()) {
        int sira = -1;  // boşluk, tire gibi harf olmayanlar en önde
        std::size_t uzunluk = 1;
        for (std::size_t h = 0; h < KUCUK.size(); ++h) {
            if (metin.compare(i, KUCUK[h].size(), KUCUK[h]) == 0) {
                sira = static_cast<int>(h);
                uzunluk = KUCUK[h].size();
            } else if (metin.compare(i, BUYUK[h].size(), BUYUK[h]) == 0) {
                sira = static_cast<int>(h);
                uzunluk = BUYUK[h].size();
            }
        }
        siralar.push_back(sira);
        i += uzunluk;
    }
    return siralar;
}

}  // namespace

bool turkceOnce(const std::string& a, const std::string& b) {
    return harfSiralari(a) < harfSiralari(b);
}

}  // namespace okul
