#pragma once

#include <iosfwd>
#include <memory>
#include <string>

#include "ders_kaydi.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

namespace okul {

// Bir öğrencinin bütün ders kayıtları.
class Karne {
public:
    explicit Karne(const Ogrenci& ogrenci) : ogrenci_(&ogrenci) {}

    DersKaydi& derseKaydet(std::shared_ptr<const DersTanimi> ders);

    // Kayıt yoksa nullptr döner.
    DersKaydi* kayitBul(const std::string& dersKodu);
    const DersKaydi* kayitBul(const std::string& dersKodu) const;

    // Kredi ağırlıklı, 4'lük sistem. Notu girilmemiş dersler sayılmaz.
    double gano() const;
    bool notVarMi() const;

    const Ogrenci& ogrenci() const { return *ogrenci_; }
    const Liste<DersKaydi>& kayitlar() const { return kayitlar_; }

private:
    const Ogrenci* ogrenci_;  // gözlemci
    Liste<DersKaydi> kayitlar_;
};

std::ostream& operator<<(std::ostream& os, const Karne& karne);

}  // namespace okul
