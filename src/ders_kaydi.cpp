#include "ders_kaydi.hpp"

#include <cmath>
#include <ostream>
#include <utility>

#include "bicim.hpp"
#include "harf_notu.hpp"
#include "hatalar.hpp"

namespace okul {

namespace {
constexpr double TOLERANS = 1e-6;  // 33.3 + 33.3 + 33.4 bellekte tam 100 çıkmayabilir
}

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders) : ders_(std::move(ders)) {
    if (ders_ == nullptr) throw KayitHatasi("Ders kaydı için ders tanımı gerekli.");
}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> d) {
    if (d == nullptr) return *this;
    double yeniToplam = toplamAgirlik() + d->agirlik();
    if (yeniToplam > 100 + TOLERANS) {
        throw AgirlikHatasi("Ağırlık toplamı %100'ü aşıyor: %" + ondalik(yeniToplam));
    }
    bilesenler_.push_back(std::move(d));
    return *this;
}

double DersKaydi::ortalama() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) {
        toplam += d->puan() * d->agirlik() / 100.0;  // sanal çağrı
    }
    return toplam;
}

double DersKaydi::toplamAgirlik() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) toplam += d->agirlik();
    return toplam;
}

bool DersKaydi::agirlikTamMi() const { return std::abs(toplamAgirlik() - 100) < TOLERANS; }

std::ostream& operator<<(std::ostream& os, const DersKaydi& kayit) {
    const DersTanimi& ders = kayit.ders();
    os << ders.kod << ' ' << ders.ad << " (" << ders.kredi << " kredi)\n";
    if (!kayit.notVarMi()) return os << "  Henüz not girilmedi.\n";

    for (const auto& d : kayit.bilesenler()) {
        os << "  " << solaYasla(d->tur(), 7) << solaYasla(d->ad(), 17) << '%' << d->agirlik()
           << "   " << ondalik(d->puan());
        if (!d->ayrinti().empty()) os << "  " << d->ayrinti();
        os << '\n';
    }
    os << "  Ortalama: " << ondalik(kayit.ortalama())
       << "   Harf: " << harfNotu(kayit.ortalama()) << '\n';
    if (!kayit.agirlikTamMi()) {
        os << "  Uyarı: ağırlık toplamı %" << kayit.toplamAgirlik()
           << ", 100 olmalı; ortalama kesin değil.\n";
    }
    return os;
}

}  // namespace okul
