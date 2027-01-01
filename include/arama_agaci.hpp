#pragma once

#include <memory>
#include <utility>

namespace okul {

// İkili arama ağacı: küçükler sola, diğerleri sağa. T için operator< yeterli.
template <typename T>
class AramaAgaci {
public:
    void ekle(T deger) { ekle(kok_, std::move(deger)); }

    // Elemanları küçükten büyüğe gezer, her biri için islem'i çağırır.
    template <typename Islem>
    void icSiraGez(Islem islem) const {
        gez(kok_, islem);
    }

private:
    struct Dugum {
        explicit Dugum(T d) : deger(std::move(d)) {}
        T deger;
        std::unique_ptr<Dugum> sol;
        std::unique_ptr<Dugum> sag;
    };

    void ekle(std::unique_ptr<Dugum>& dugum, T deger) {
        if (dugum == nullptr) {
            dugum = std::make_unique<Dugum>(std::move(deger));
        } else if (deger < dugum->deger) {
            ekle(dugum->sol, std::move(deger));
        } else {
            ekle(dugum->sag, std::move(deger));
        }
    }

    template <typename Islem>
    void gez(const std::unique_ptr<Dugum>& dugum, Islem& islem) const {
        if (dugum == nullptr) return;
        gez(dugum->sol, islem);
        islem(dugum->deger);
        gez(dugum->sag, islem);
    }

    std::unique_ptr<Dugum> kok_;
};

}  // namespace okul
