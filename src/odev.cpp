#include "odev.hpp"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <utility>

#include "hatalar.hpp"

namespace okul {

Odev::Odev(std::string ad, double agirlik, double hamPuan, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik),
      hamPuan_(puanDogrula(hamPuan)),
      gecikmeGun_(gecikmeGun) {
    if (gecikmeGun_ < 0) throw GecersizNot("Gecikme günü negatif olamaz.");
}

double Odev::puan() const {
    double p = hamPuan_ - GUNLUK_CEZA * gecikmeGun_;
    return p < 0 ? 0 : p;
}

std::string Odev::ayrinti() const {
    if (gecikmeGun_ == 0) return "";
    std::ostringstream os;
    os << "(ham " << hamPuan_ << ", " << gecikmeGun_ << " gün gecikme)";
    return os.str();
}

void Odev::kaydet(std::ostream& os) const {
    os << "ODEV " << std::quoted(ad()) << ' ' << agirlik() << ' ' << hamPuan_ << ' '
       << gecikmeGun_ << '\n';
}

}  // namespace okul
