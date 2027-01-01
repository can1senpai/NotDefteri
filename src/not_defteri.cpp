#include "not_defteri.hpp"

#include "arama_agaci.hpp"
#include "bicim.hpp"
#include "hatalar.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

namespace okul {

namespace {

// Ogrenci numaraya göre sıralanıyor. Soyada göre sıralamak için onu değiştirmek
// yerine bu küçük tipi kullanıyoruz.
struct SoyadaGore {
    const Ogrenci* ogrenci;
};

bool operator<(const SoyadaGore& a, const SoyadaGore& b) {
    if (a.ogrenci->soyad() == b.ogrenci->soyad()) {
        return turkceOnce(a.ogrenci->ad(), b.ogrenci->ad());
    }
    return turkceOnce(a.ogrenci->soyad(), b.ogrenci->soyad());
}

}  // namespace

void NotDefteri::ogrenciEkle(Ogrenci ogrenci) {
    if (!ogrenci.gecerliMi()) {
        throw KayitHatasi("Geçersiz öğrenci: numara 9 rakam olmalı, ad boş olamaz.");
    }
    if (numaraDizini_.bul(ogrenci.no()) != nullptr) {
        throw KayitHatasi("Bu numara zaten kayıtlı: " + ogrenci.no());
    }
    // Listedeki elemanların adresi değişmediği için bu adresleri saklayabiliyoruz.
    const Ogrenci& eklenen = ogrenciler_.ekleSona(std::move(ogrenci));
    Karne& karne = karneler_.ekleSona(Karne(eklenen));
    numaraDizini_.ekle(eklenen.no(), &karne);
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(const std::string& kod,
                                                       const std::string& ad, int kredi) {
    if (kod.empty() || ad.empty() || kredi <= 0) {
        throw KayitHatasi("Geçersiz ders: kod ve ad boş olamaz, kredi pozitif olmalı.");
    }
    for (const auto& ders : dersler_) {
        if (ders->kod == kod) throw KayitHatasi("Bu ders zaten tanımlı: " + kod);
    }
    dersler_.push_back(std::make_shared<const DersTanimi>(DersTanimi{kod, ad, kredi}));
    return dersler_.back();
}

DersKaydi& NotDefteri::derseKaydet(const std::string& no,
                                   std::shared_ptr<const DersTanimi> ders) {
    return karneBul(no).derseKaydet(std::move(ders));
}

DersKaydi& NotDefteri::kayit(const std::string& no, const std::string& dersKodu) {
    DersKaydi* bulunan = karneBul(no).kayitBul(dersKodu);
    if (bulunan == nullptr) throw KayitHatasi("Öğrenci bu derse kayıtlı değil: " + dersKodu);
    return *bulunan;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& ders : dersler_) {
        if (ders->kod == kod) return ders;
    }
    throw DersBulunamadi(kod);
}

const Karne& NotDefteri::karne(const std::string& no) const { return karneBul(no); }

Karne& NotDefteri::karneBul(const std::string& no) const {
    auto bulunan = numaraDizini_.bul(no);  // tablodaki Karne* değerinin adresi
    if (bulunan == nullptr) throw OgrenciBulunamadi(no);
    return **bulunan;
}

std::vector<std::pair<double, std::string>> NotDefteri::onurListesi(std::size_t n) const {
    Obek<std::pair<double, std::string>> obek;  // pair önce GANO'ya göre karşılaştırılır
    for (const auto& karne : karneler_) {
        if (karne.notVarMi()) obek.ekle({karne.gano(), karne.ogrenci().no()});
    }
    std::vector<std::pair<double, std::string>> liste;
    while (liste.size() < n && !obek.bosMu()) liste.push_back(obek.cikar());
    return liste;
}

std::vector<const Ogrenci*> NotDefteri::alfabetikListe() const {
    AramaAgaci<SoyadaGore> agac;
    for (const auto& o : ogrenciler_) agac.ekle(SoyadaGore{&o});

    std::vector<const Ogrenci*> liste;
    agac.icSiraGez([&liste](const SoyadaGore& s) { liste.push_back(s.ogrenci); });
    return liste;
}

std::vector<DersSonucu> NotDefteri::dersSonuclari(const std::string& dersKodu) const {
    dersBul(dersKodu);  // ders yoksa DersBulunamadi
    std::vector<DersSonucu> sonuclar;
    for (const auto& karne : karneler_) {
        const DersKaydi* kayit = karne.kayitBul(dersKodu);
        if (kayit != nullptr && kayit->notVarMi()) {
            sonuclar.push_back({&karne.ogrenci(), kayit->ortalama()});
        }
    }
    return sonuclar;
}

void NotDefteri::ornekVeriEkle() {
    if (!ogrenciler_.bosMu() || !dersler_.empty()) {
        throw KayitHatasi("Örnek veri yalnız boş deftere yüklenebilir.");
    }

    auto yg = dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    auto mat = dersEkle("MAT1001", "Matematik I", 6);
    auto fiz = dersEkle("FIZ1001", "Fizik I", 4);

    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Çelik"));
    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Şahin"));
    ogrenciEkle(Ogrenci("202612348", "Ali", "Demir"));
    ogrenciEkle(Ogrenci("202612349", "Elif", "Çakır"));

    auto notlariGir = [this](const std::string& no, std::shared_ptr<const DersTanimi> ders,
                             double sinav, double odev, int gecikme, double rapor, double sunum) {
        DersKaydi& k = derseKaydet(no, std::move(ders));
        k += std::make_unique<Sinav>("Ara Sınav", 40, sinav);
        k += std::make_unique<Odev>("Lab Ödevleri", 20, odev, gecikme);
        k += std::make_unique<Proje>("Dönem Projesi", 40, rapor, sunum);
    };
    notlariGir("202612345", yg, 78, 90, 1, 85, 90);

    notlariGir("202612346", yg, 65, 80, 0, 70, 75);
    notlariGir("202612346", mat, 40, 60, 2, 50, 55);

    notlariGir("202612347", yg, 95, 100, 0, 90, 95);
    notlariGir("202612347", mat, 88, 90, 0, 85, 85);
    notlariGir("202612347", fiz, 92, 95, 0, 90, 90);

    notlariGir("202612348", yg, 45, 70, 3, 60, 50);
    notlariGir("202612348", fiz, 55, 65, 0, 60, 70);

    notlariGir("202612349", mat, 72, 85, 1, 80, 75);
    // Elif'in Fizik projesi daha girilmedi: karnede ağırlık uyarısı görünür.
    DersKaydi& eksik = derseKaydet("202612349", fiz);
    eksik += std::make_unique<Sinav>("Ara Sınav", 40, 80);
    eksik += std::make_unique<Odev>("Lab Ödevleri", 20, 75, 0);
}

}  // namespace okul
