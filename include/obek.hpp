#pragma once

#include <cstddef>
#include <utility>
#include <vector>

namespace okul {

// En büyük eleman hep tepede. i'nin çocukları 2i+1 ve 2i+2, ebeveyni (i-1)/2.
template <typename T>
class Obek {
public:
    bool bosMu() const { return veri_.empty(); }

    void ekle(T deger) {
        veri_.push_back(std::move(deger));
        std::size_t i = veri_.size() - 1;
        while (i > 0 && veri_[(i - 1) / 2] < veri_[i]) {
            std::swap(veri_[(i - 1) / 2], veri_[i]);
            i = (i - 1) / 2;
        }
    }

    // En büyüğü çıkarıp döndürür. Öbek boşken çağrılmaz.
    T cikar() {
        std::swap(veri_.front(), veri_.back());
        T enBuyuk = std::move(veri_.back());
        veri_.pop_back();
        asagiIndir();
        return enBuyuk;
    }

private:
    // Tepedeki elemanı, çocuklarından küçük olduğu sürece aşağı indirir.
    void asagiIndir() {
        std::size_t i = 0;
        while (2 * i + 1 < veri_.size()) {
            std::size_t cocuk = 2 * i + 1;
            if (cocuk + 1 < veri_.size() && veri_[cocuk] < veri_[cocuk + 1]) ++cocuk;
            if (!(veri_[i] < veri_[cocuk])) break;
            std::swap(veri_[i], veri_[cocuk]);
            i = cocuk;
        }
    }

    std::vector<T> veri_;
};

}  // namespace okul
