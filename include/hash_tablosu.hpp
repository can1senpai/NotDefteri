#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

namespace okul {

// Metin anahtarlı tablo. Aynı kovaya düşen kayıtlar o kovanın vektöründe durur.
template <typename Deger>
class HashTablosu {
public:
    // Anahtarın daha önce eklenmemiş olması çağıranın sorumluluğunda.
    void ekle(const std::string& anahtar, const Deger& deger) {
        if (adet_ >= kovalar_.size()) buyut();
        kovalar_[kovaNo(anahtar)].push_back({anahtar, deger});
        ++adet_;
    }

    // Yoksa nullptr döner.
    const Deger* bul(const std::string& anahtar) const {
        if (kovalar_.empty()) return nullptr;
        for (const auto& kayit : kovalar_[kovaNo(anahtar)]) {
            if (kayit.anahtar == anahtar) return &kayit.deger;
        }
        return nullptr;
    }

private:
    struct Kayit {
        std::string anahtar;
        Deger deger;
    };

    std::size_t kovaNo(const std::string& anahtar) const {
        return std::hash<std::string>{}(anahtar) % kovalar_.size();
    }

    // Kova sayısı değişince kayıtların yeri de değişir, hepsini yeniden dağıtıyoruz.
    void buyut() {
        std::vector<std::vector<Kayit>> eski = kovalar_;
        kovalar_.clear();
        kovalar_.resize(eski.empty() ? 16 : eski.size() * 2);
        for (const auto& kova : eski) {
            for (const auto& kayit : kova) kovalar_[kovaNo(kayit.anahtar)].push_back(kayit);
        }
    }

    std::vector<std::vector<Kayit>> kovalar_;
    std::size_t adet_ = 0;
};

}  // namespace okul
