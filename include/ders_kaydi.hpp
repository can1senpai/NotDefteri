#pragma once

#include <iosfwd>
#include <memory>
#include <vector>

#include "degerlendirme.hpp"
#include "ders_tanimi.hpp"

namespace okul {

// Bir öğrencinin bir dersteki kaydı. Ders tanımı ortak, değerlendirmeler bu kayda ait.
class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

    // Ağırlık toplamı 100'ü aşacaksa eklemez, AgirlikHatasi fırlatır.
    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> d);

    double ortalama() const;
    double toplamAgirlik() const;
    bool agirlikTamMi() const;
    bool notVarMi() const { return !bilesenler_.empty(); }

    const DersTanimi& ders() const { return *ders_; }
    const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const { return bilesenler_; }

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
};

std::ostream& operator<<(std::ostream& os, const DersKaydi& kayit);

}  // namespace okul
