#pragma once

#include <string>

#include "degerlendirme.hpp"

namespace okul {

// Puan = raporun %40'ı + sunumun %60'ı.
class Proje : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double rapor, double sunum);

    double puan() const override { return rapor_ * 0.4 + sunum_ * 0.6; }
    std::string tur() const override { return "Proje"; }
    void kaydet(std::ostream& os) const override;

private:
    double rapor_;
    double sunum_;
};

}  // namespace okul
