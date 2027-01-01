cmake_minimum_required(VERSION 3.20)
project(not_defteri CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# main.cpp burada yok: aynı sınıfları hem uygulama hem testler kullanır.
add_library(cekirdek
  src/bicim.cpp
  src/ogrenci.cpp
  src/degerlendirme.cpp
  src/sinav.cpp
  src/odev.cpp
  src/proje.cpp
  src/ders_kaydi.cpp
  src/harf_notu.cpp
  src/karne.cpp
  src/raporlar.cpp
  src/not_defteri.cpp
  src/dosya.cpp)
target_include_directories(cekirdek PUBLIC include)
if(MSVC)
  target_compile_options(cekirdek PUBLIC /W4 /utf-8)
else()
  target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)
