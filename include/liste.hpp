#pragma once

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template <typename T>
struct Dugum {
    explicit Dugum(T d) : deger(std::move(d)) {}

    T deger;
    std::unique_ptr<Dugum<T>> sonraki;
};

template <typename T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}

    T& operator*() const { return dugum_->deger; }
    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator!=(const ListeYineleyici& d) const { return dugum_ != d.dugum_; }

private:
    Dugum<T>* dugum_;  // gözlemci, sahiplik almaz
};

// const liste için: elemanı yalnız okutur
template <typename T>
class ListeSabitYineleyici {
public:
    explicit ListeSabitYineleyici(const Dugum<T>* dugum) : dugum_(dugum) {}

    const T& operator*() const { return dugum_->deger; }
    ListeSabitYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator!=(const ListeSabitYineleyici& d) const { return dugum_ != d.dugum_; }

private:
    const Dugum<T>* dugum_;
};

// Tek bağlı liste. Yeni eleman eklenince eski elemanların adresi değişmez.
template <typename T>
class Liste {
public:
    Liste() = default;
    ~Liste() { temizle(); }

    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;

    Liste(Liste&& diger) noexcept { devral(diger); }
    Liste& operator=(Liste&& diger) noexcept {
        if (this != &diger) {
            temizle();
            devral(diger);
        }
        return *this;
    }

    T& ekleSona(T deger) {
        auto yeniDugum = std::make_unique<Dugum<T>>(std::move(deger));
        Dugum<T>* ham = yeniDugum.get();  // taşımadan önce almak şart
        if (son_ == nullptr) {
            bas_ = std::move(yeniDugum);
        } else {
            son_->sonraki = std::move(yeniDugum);
        }
        son_ = ham;
        ++boyut_;
        return ham->deger;
    }

    std::size_t boyut() const { return boyut_; }
    bool bosMu() const { return boyut_ == 0; }

    ListeYineleyici<T> begin() { return ListeYineleyici<T>(bas_.get()); }
    ListeYineleyici<T> end() { return ListeYineleyici<T>(nullptr); }
    ListeSabitYineleyici<T> begin() const { return ListeSabitYineleyici<T>(bas_.get()); }
    ListeSabitYineleyici<T> end() const { return ListeSabitYineleyici<T>(nullptr); }

private:
    // Düğümleri tek tek siler; kendi hâline bırakılırsa uzun listede yığın taşar.
    void temizle() {
        while (bas_ != nullptr) bas_ = std::move(bas_->sonraki);
        son_ = nullptr;
        boyut_ = 0;
    }

    // Diğer listenin düğümlerini alır, onu boş bırakır.
    void devral(Liste& diger) {
        bas_ = std::move(diger.bas_);
        son_ = diger.son_;
        boyut_ = diger.boyut_;
        diger.son_ = nullptr;
        diger.boyut_ = 0;
    }

    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr;  // gözlemci, sona eklemeyi O(1) yapar
    std::size_t boyut_ = 0;
};

}  // namespace okul
