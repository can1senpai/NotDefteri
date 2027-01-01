#include "sinav.hpp"

#include <iomanip>
#include <ostream>
#include <utility>

namespace okul {

Sinav::Sinav(std::string ad, double agirlik, double hamPuan)
    : Degerlendirme(std::move(ad), agirlik), hamPuan_(puanDogrula(hamPuan)) {}

void Sinav::kaydet(std::ostream& os) const {
    os << "SINAV " << std::quoted(ad()) << ' ' << agirlik() << ' ' << hamPuan_ << '\n';
}

}  // namespace okul
