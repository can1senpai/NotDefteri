#pragma once

#include <iosfwd>
#include <string>

namespace okul {

// Soyut taban. Puanın nasıl hesaplanacağını her tür kendisi belirler.
class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik);
    virtual ~Degerlendirme() = default;

    virtual double puan() const = 0;  // 0-100 arası
    virtual std::string tur() const = 0;
    virtual std::string ayrinti() const { return ""; }  // karnede puanın yanına yazılır
    virtual void kaydet(std::ostream& os) const = 0;    // dosyaya bir satır yazar

    const std::string& ad() const { return ad_; }
    double agirlik() const { return agirlik_; }  // 40 = %40

protected:
    // Puanı aynen döndürür, 0-100 dışındaysa GecersizNot fırlatır.
    static double puanDogrula(double puan);

private:
    std::string ad_;
    double agirlik_;
};

}  // namespace okul
