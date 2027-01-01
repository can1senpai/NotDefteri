#pragma once

#include <iosfwd>
#include <string>

#include "not_defteri.hpp"

namespace okul {

// Her satır bir etiketle başlar; metinler tırnak içindedir:
//   DERS "BILB2001" "Yazılım Geliştirme I" 5
//   OGRENCI "202612345" "Ayşe" "Yılmaz"
//   KAYIT "202612345" "BILB2001"
//   SINAV "Ara Sınav" 40 78            (ad, ağırlık, puan)
//   ODEV "Lab Ödevleri" 20 90 1        (ad, ağırlık, ham puan, gecikme)
//   PROJE "Dönem Projesi" 40 85 90     (ad, ağırlık, rapor, sunum)
// Değerlendirme satırları kendilerinden önceki KAYIT satırına aittir.
void kaydet(const NotDefteri& defter, std::ostream& os);
NotDefteri yukle(std::istream& is);  // bozuk satırda numarasını bildiren DosyaHatasi

void dosyayaKaydet(const NotDefteri& defter, const std::string& yol);
NotDefteri dosyadanYukle(const std::string& yol);

}  // namespace okul
