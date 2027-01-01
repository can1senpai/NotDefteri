#include "proje.hpp"

#include <iomanip>
#include <ostream>
#include <utility>

namespace okul {

Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
    : Degerlendirme(std::move(ad), agirlik),
      rapor_(puanDogrula(rapor)),
      sunum_(puanDogrula(sunum)) {}

void Proje::kaydet(std::ostream& os) const {
    os << "PROJE " << std::quoted(ad()) << ' ' << agirlik() << ' ' << rapor_ << ' ' << sunum_
       << '\n';
}

}  // namespace okul
