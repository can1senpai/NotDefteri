#pragma once

#include <string>

namespace okul {

// Yalnız veri taşır. std::shared_ptr<const DersTanimi> ile paylaşılır, kopyalanmaz.
struct DersTanimi {
    std::string kod;
    std::string ad;
    int kredi = 0;
};

}  // namespace okul
