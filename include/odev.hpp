#pragma once

#include <string>

#include "degerlendirme.hpp"

namespace okul {

// Her gecikme günü için 10 puan kırılır; puan sıfırın altına inmez.
class Odev : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double hamPuan, int gecikmeGun);

    double puan() const override;
    std::string tur() const override { return "Ödev"; }
    std::string ayrinti() const override;
    void kaydet(std::ostream& os) const override;

private:
    static constexpr double GUNLUK_CEZA = 10.0;

    double hamPuan_;
    int gecikmeGun_;
};

}  // namespace okul
