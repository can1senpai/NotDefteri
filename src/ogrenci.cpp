#include "ogrenci.hpp"

#include <ostream>
#include <utility>

namespace okul {

Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad)
    : no_(std::move(no)), ad_(std::move(ad)), soyad_(std::move(soyad)) {}

bool Ogrenci::gecerliMi() const {
    if (no_.size() != 9) return false;
    for (char c : no_) {
        if (c < '0' || c > '9') return false;
    }
    return ad_.find_first_not_of(' ') != std::string::npos;
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    return os << o.ad_ << ' ' << o.soyad_ << " (" << o.no_ << ')';
}

}  // namespace okul
