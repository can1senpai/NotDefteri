#pragma once

#include <cstddef>
#include <utility>
#include <vector>

namespace okul {

// Eklemeli sıralama. once(a, b), a'nın b'den önce gelip gelmeyeceğini söyler.
template <typename T, typename Once>
void sirala(std::vector<T>& v, Once once) {
    for (std::size_t i = 1; i < v.size(); ++i) {
        T eleman = std::move(v[i]);
        std::size_t j = i;
        while (j > 0 && once(eleman, v[j - 1])) {
            v[j] = std::move(v[j - 1]);
            --j;
        }
        v[j] = std::move(eleman);
    }
}

// Koşulu sağlayan elemanları yeni bir vektörde döndürür.
template <typename T, typename Kosul>
std::vector<T> filtrele(const std::vector<T>& v, Kosul kosul) {
    std::vector<T> sonuc;
    for (const auto& eleman : v) {
        if (kosul(eleman)) sonuc.push_back(eleman);
    }
    return sonuc;
}

}  // namespace okul
