#pragma once

#include <stdexcept>
#include <string>

namespace okul {

// Bütün hatalarımızın tabanı; menü tek catch ile hepsini yakalar.
class NotDefteriHatasi : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Puan 0-100 dışında ya da gecikme günü negatif.
class GecersizNot : public NotDefteriHatasi {
public:
    using NotDefteriHatasi::NotDefteriHatasi;
};

// Tek ağırlık 0-100 dışında ya da bir dersteki toplam 100'ü aşıyor.
class AgirlikHatasi : public NotDefteriHatasi {
public:
    using NotDefteriHatasi::NotDefteriHatasi;
};

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    explicit OgrenciBulunamadi(const std::string& no)
        : NotDefteriHatasi("Öğrenci bulunamadı: " + no) {}
};

class DersBulunamadi : public NotDefteriHatasi {
public:
    explicit DersBulunamadi(const std::string& kod)
        : NotDefteriHatasi("Ders bulunamadı: " + kod) {}
};

// Geçersiz ya da zaten var olan öğrenci, ders veya ders kaydı.
class KayitHatasi : public NotDefteriHatasi {
public:
    using NotDefteriHatasi::NotDefteriHatasi;
};

class DosyaHatasi : public NotDefteriHatasi {
public:
    using NotDefteriHatasi::NotDefteriHatasi;
};

}  // namespace okul
