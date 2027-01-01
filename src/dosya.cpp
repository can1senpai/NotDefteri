#include "dosya.hpp"

#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>

#include "hatalar.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

namespace okul {

void kaydet(const NotDefteri& defter, std::ostream& os) {
    os << std::setprecision(15);  // varsayılan 6 basamak, uzun puanları kırpar
    for (const auto& ders : defter.dersler()) {
        os << "DERS " << std::quoted(ders->kod) << ' ' << std::quoted(ders->ad) << ' '
           << ders->kredi << '\n';
    }
    for (const auto& karne : defter.karneler()) {
        const Ogrenci& o = karne.ogrenci();
        os << "OGRENCI " << std::quoted(o.no()) << ' ' << std::quoted(o.ad()) << ' '
           << std::quoted(o.soyad()) << '\n';
        for (const auto& kayit : karne.kayitlar()) {
            os << "KAYIT " << std::quoted(o.no()) << ' ' << std::quoted(kayit.ders().kod) << '\n';
            for (const auto& d : kayit.bilesenler()) d->kaydet(os);
        }
    }
}

namespace {

// Etikete göre doğru türü kurar, satır hatalıysa nullptr döner.
std::unique_ptr<Degerlendirme> degerlendirmeOku(const std::string& etiket, std::istream& is) {
    std::string ad;
    double agirlik = 0;
    if (!(is >> std::quoted(ad) >> agirlik)) return nullptr;

    if (etiket == "SINAV") {
        double puan = 0;
        if (is >> puan) return std::make_unique<Sinav>(ad, agirlik, puan);
    } else if (etiket == "ODEV") {
        double ham = 0;
        int gecikme = 0;
        if (is >> ham >> gecikme) return std::make_unique<Odev>(ad, agirlik, ham, gecikme);
    } else if (etiket == "PROJE") {
        double rapor = 0, sunum = 0;
        if (is >> rapor >> sunum) return std::make_unique<Proje>(ad, agirlik, rapor, sunum);
    }
    return nullptr;
}

// sonKayit: okunan notların ekleneceği ders kaydı
void satirIsle(const std::string& satir, NotDefteri& defter, DersKaydi*& sonKayit) {
    std::istringstream is(satir);
    std::string etiket;
    is >> etiket;

    if (etiket == "DERS") {
        std::string kod, ad;
        int kredi = 0;
        if (is >> std::quoted(kod) >> std::quoted(ad) >> kredi) {
            defter.dersEkle(kod, ad, kredi);
            return;
        }
    } else if (etiket == "OGRENCI") {
        std::string no, ad, soyad;
        if (is >> std::quoted(no) >> std::quoted(ad) >> std::quoted(soyad)) {
            defter.ogrenciEkle(Ogrenci(no, ad, soyad));
            return;
        }
    } else if (etiket == "KAYIT") {
        std::string no, kod;
        if (is >> std::quoted(no) >> std::quoted(kod)) {
            sonKayit = &defter.derseKaydet(no, defter.dersBul(kod));
            return;
        }
    } else if (sonKayit != nullptr) {
        if (auto d = degerlendirmeOku(etiket, is)) {
            *sonKayit += std::move(d);
            return;
        }
    }
    throw DosyaHatasi("satır anlaşılamadı");
}

}  // namespace

NotDefteri yukle(std::istream& is) {
    NotDefteri defter;
    DersKaydi* sonKayit = nullptr;
    std::string satir;
    for (int no = 1; std::getline(is, satir); ++no) {
        if (satir.find_first_not_of(" \t\r") == std::string::npos) continue;  // boş satır
        try {
            satirIsle(satir, defter, sonKayit);
        } catch (const NotDefteriHatasi& hata) {
            throw DosyaHatasi("Dosyanın " + std::to_string(no) + ". satırı: " + hata.what());
        }
    }
    return defter;
}

void dosyayaKaydet(const NotDefteri& defter, const std::string& yol) {
    std::ofstream dosya(yol);
    kaydet(defter, dosya);
    dosya.close();
    if (!dosya) throw DosyaHatasi("Dosyaya yazılamadı: " + yol);
}

NotDefteri dosyadanYukle(const std::string& yol) {
    std::ifstream dosya(yol);
    if (!dosya) throw DosyaHatasi("Dosya açılamadı: " + yol);
    return yukle(dosya);
}

}  // namespace okul
