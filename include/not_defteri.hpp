#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ders_tanimi.hpp"
#include "hash_tablosu.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"
#include "raporlar.hpp"

namespace okul {

// Öğrencilerin, derslerin ve karnelerin sahibi.
// Hatalı bir işlemde NotDefteriHatasi türünden istisna fırlatır, veri değişmez.
class NotDefteri {
public:
    void ogrenciEkle(Ogrenci ogrenci);
    std::shared_ptr<const DersTanimi> dersEkle(const std::string& kod, const std::string& ad,
                                               int kredi);
    DersKaydi& derseKaydet(const std::string& no, std::shared_ptr<const DersTanimi> ders);

    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;
    const Karne& karne(const std::string& no) const;
    DersKaydi& kayit(const std::string& no, const std::string& dersKodu);

    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
    const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const { return dersler_; }
    const Liste<Karne>& karneler() const { return karneler_; }

    // GANO'su en yüksek n öğrenci: (GANO, numara)
    std::vector<std::pair<double, std::string>> onurListesi(std::size_t n) const;

    // Soyada göre sıralı
    std::vector<const Ogrenci*> alfabetikListe() const;

    // Derste notu olan öğrencilerin ortalamaları
    std::vector<DersSonucu> dersSonuclari(const std::string& dersKodu) const;

    void ornekVeriEkle();

private:
    Karne& karneBul(const std::string& no) const;

    Liste<Ogrenci> ogrenciler_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    Liste<Karne> karneler_;
    HashTablosu<Karne*> numaraDizini_;  // gözlemci, karnelerin sahibi karneler_
};

}  // namespace okul
