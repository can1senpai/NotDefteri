#include "karne.hpp"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <utility>

#include "harf_notu.hpp"
#include "hatalar.hpp"

namespace okul {

DersKaydi& Karne::derseKaydet(std::shared_ptr<const DersTanimi> ders) {
    DersKaydi yeni(std::move(ders));
    if (kayitBul(yeni.ders().kod) != nullptr) {
        throw KayitHatasi("Öğrenci bu derse zaten kayıtlı: " + yeni.ders().kod);
    }
    return kayitlar_.ekleSona(std::move(yeni));
}

DersKaydi* Karne::kayitBul(const std::string& dersKodu) {
    for (auto& kayit : kayitlar_) {
        if (kayit.ders().kod == dersKodu) return &kayit;
    }
    return nullptr;
}

const DersKaydi* Karne::kayitBul(const std::string& dersKodu) const {
    for (const auto& kayit : kayitlar_) {
        if (kayit.ders().kod == dersKodu) return &kayit;
    }
    return nullptr;
}

double Karne::gano() const {
    double agirlikliToplam = 0;
    int krediToplami = 0;
    for (const auto& kayit : kayitlar_) {
        if (!kayit.notVarMi()) continue;
        agirlikliToplam += harfKatsayisi(kayit.ortalama()) * kayit.ders().kredi;
        krediToplami += kayit.ders().kredi;
    }
    return krediToplami == 0 ? 0 : agirlikliToplam / krediToplami;
}

bool Karne::notVarMi() const {
    for (const auto& kayit : kayitlar_) {
        if (kayit.notVarMi()) return true;
    }
    return false;
}

std::ostream& operator<<(std::ostream& os, const Karne& karne) {
    os << "--- Karne: " << karne.ogrenci() << " ---\n";
    if (karne.kayitlar().bosMu()) return os << "Kayıtlı ders yok.\n";
    for (const auto& kayit : karne.kayitlar()) os << kayit;

    std::ostringstream gano;  // fixed ayarı os'ta kalmasın diye ayrı akış
    gano << std::fixed << std::setprecision(2) << karne.gano();
    return os << "GANO: " << (karne.notVarMi() ? gano.str() : "-") << '\n';
}

}  // namespace okul
