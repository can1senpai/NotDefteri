#pragma once

#include <string>

#include "degerlendirme.hpp"

namespace okul {

// Ham puan aynen geçerlidir.
class Sinav : public Degerlendirme {
public:
    Sinav(std::string ad, double agirlik, double hamPuan);

    double puan() const override { return hamPuan_; }
    std::string tur() const override { return "Sınav"; }
    void kaydet(std::ostream& os) const override;

private:
    double hamPuan_;
};

}  // namespace okul
