#undef NDEBUG  // assert, Release derlemesinde de çalışsın
#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "algoritmalar.hpp"
#include "arama_agaci.hpp"
#include "bicim.hpp"
#include "ders_kaydi.hpp"
#include "dosya.hpp"
#include "harf_notu.hpp"
#include "hash_tablosu.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "ogrenci.hpp"
#include "proje.hpp"
#include "raporlar.hpp"
#include "sinav.hpp"

using namespace okul;

static_assert(std::is_abstract_v<Degerlendirme>);
static_assert(std::has_virtual_destructor_v<Degerlendirme>);
static_assert(!std::is_copy_constructible_v<Liste<int>>);

bool yakin(double a, double b) { return std::abs(a - b) < 1e-9; }

// islem() tam olarak Hata türünde (ya da ondan türeyen) bir istisna fırlatıyor mu?
template <typename Hata, typename Islem>
bool firlatir(Islem islem) {
    try {
        islem();
    } catch (const Hata&) {
        return true;
    }
    return false;
}

template <typename T>
std::string yazdir(const T& nesne) {
    std::ostringstream os;
    os << nesne;
    return os.str();
}

void testOgrenci() {
    assert(Ogrenci("202612345", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("12", "", "Yılmaz").gecerliMi());
    assert(!Ogrenci("202612345", "", "Yılmaz").gecerliMi());       // ad boş
    assert(!Ogrenci("202612345", "  ", "Yılmaz").gecerliMi());     // ad yalnız boşluk
    assert(!Ogrenci("20261234", "Ayşe", "Yılmaz").gecerliMi());    // 8 hane
    assert(!Ogrenci("2026123456", "Ayşe", "Yılmaz").gecerliMi());  // 10 hane
    assert(!Ogrenci("20261234a", "Ayşe", "Yılmaz").gecerliMi());   // harf var

    Ogrenci a("202612345", "Ayşe", "Yılmaz");
    Ogrenci ayniNo("202612345", "Başka", "Biri");
    Ogrenci b("202612346", "Ali", "Demir");
    assert(a == ayniNo);
    assert(a != b);
    assert(a < b);
    assert(yazdir(a) == "Ayşe Yılmaz (202612345)");
}

void testDegerlendirmeler() {
    assert(yakin(Sinav("Ara", 40, 78).puan(), 78));
    assert(yakin(Odev("Lab", 20, 90, 0).puan(), 90));
    assert(yakin(Odev("Lab", 20, 90, 1).puan(), 80));
    assert(yakin(Odev("Lab", 20, 30, 5).puan(), 0));  // ceza sıfırın altına indirmez
    assert(yakin(Proje("Dönem", 40, 85, 90).puan(), 88));

    assert(firlatir<GecersizNot>([] { Sinav("Ara", 40, 101); }));
    assert(firlatir<GecersizNot>([] { Sinav("Ara", 40, -1); }));
    assert(firlatir<GecersizNot>([] { Odev("Lab", 20, 90, -1); }));
    assert(firlatir<AgirlikHatasi>([] { Sinav("Ara", 0, 50); }));
    assert(firlatir<AgirlikHatasi>([] { Sinav("Ara", 101, 50); }));
}

void testDersKaydi() {
    auto ders = std::make_shared<const DersTanimi>(DersTanimi{"BILB2001", "YG I", 5});
    DersKaydi k(ders);
    assert(ders.use_count() == 2);  // tanım kopyalanmadı, paylaşıldı
    assert(&k.ders() == ders.get());

    assert(yakin(k.ortalama(), 0));  // boş kayıt
    assert(!k.notVarMi());

    k += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    assert(!k.agirlikTamMi());
    assert(yazdir(k).find("Uyarı: ağırlık toplamı %40") != std::string::npos);

    k += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    k += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);
    assert(yakin(k.ortalama(), 82.4));  // 31.2 + 16 + 35.2
    assert(k.agirlikTamMi());
    assert(yazdir(k).find("Uyarı") == std::string::npos);

    // 100 aşılırsa istisna fırlar ve kayıt değişmez.
    assert(firlatir<AgirlikHatasi>([&k] { k += std::make_unique<Sinav>("Fazla", 1, 100); }));
    assert(k.bilesenler().size() == 3);
}

void testHarfNotu() {
    assert(harfNotu(100) == "AA");
    assert(harfNotu(90) == "AA");
    assert(harfNotu(89.99) == "BA");
    assert(harfNotu(82.4) == "BB");
    assert(harfNotu(60) == "DD");
    assert(harfNotu(50) == "FD");
    assert(harfNotu(49.9) == "FF");
    assert(harfNotu(0) == "FF");
    assert(harfNotu(89.99999999) == "AA");  // kayan nokta hatası yuvarlanır
    assert(yakin(harfKatsayisi(82.4), 3.0));
}

void testGano() {
    Ogrenci o("202612345", "Ayşe", "Yılmaz");
    Karne karne(o);
    assert(yakin(karne.gano(), 0));  // ders yok: sıfıra bölme olmamalı

    auto bes = std::make_shared<const DersTanimi>(DersTanimi{"A", "Beş kredilik", 5});
    auto uc = std::make_shared<const DersTanimi>(DersTanimi{"B", "Üç kredilik", 3});
    auto notsuz = std::make_shared<const DersTanimi>(DersTanimi{"C", "Notu yok", 4});
    karne.derseKaydet(bes) += std::make_unique<Sinav>("Final", 100, 95);  // AA
    karne.derseKaydet(uc) += std::make_unique<Sinav>("Final", 100, 72);   // CC
    karne.derseKaydet(notsuz);
    assert(yakin(karne.gano(), (4.0 * 5 + 2.0 * 3) / 8));  // notsuz ders sayılmaz

    assert(firlatir<KayitHatasi>([&] { karne.derseKaydet(bes); }));  // ikinci kez kayıt
}

int topla(const Liste<int>& liste) {  // const liste de gezilebilir
    int toplam = 0;
    for (const auto& x : liste) toplam += x;
    return toplam;
}

void testListe() {
    Liste<int> liste;
    assert(liste.bosMu());
    assert(topla(liste) == 0);

    int& ilk = liste.ekleSona(1);
    assert(topla(liste) == 1);  // tek eleman
    liste.ekleSona(2);
    liste.ekleSona(3);
    std::vector<int> gezilen;
    for (const auto& x : liste) gezilen.push_back(x);
    assert((gezilen == std::vector<int>{1, 2, 3}));  // ekleme sırası

    for (auto& x : liste) x *= 10;
    assert(ilk == 10);  // ilk eklenenin referansı hâlâ geçerli
    assert(topla(liste) == 60);

    Liste<int> tasinan = std::move(liste);
    assert(tasinan.boyut() == 3);
    assert(liste.bosMu());
    liste.ekleSona(7);  // taşınmış liste yeniden kullanılabilir
    assert(topla(liste) == 7);

    liste = std::move(tasinan);
    liste.ekleSona(40);  // son_ doğru taşınmış olmalı
    assert(topla(liste) == 100);

    Liste<int> uzun;  // yıkıcı özyinelemeli olsaydı burada yığın taşardı
    for (int i = 0; i < 1000000; ++i) uzun.ekleSona(i);
    assert(uzun.boyut() == 1000000);
}

void testObek() {
    Obek<int> obek;
    assert(obek.bosMu());
    for (int x : {5, 1, 9, 3, 9, 7}) obek.ekle(x);
    std::vector<int> cikan;
    while (!obek.bosMu()) cikan.push_back(obek.cikar());
    assert((cikan == std::vector<int>{9, 9, 7, 5, 3, 1}));
}

void testAramaAgaci() {
    AramaAgaci<int> agac;
    std::vector<int> sira;
    auto topla = [&sira](int x) { sira.push_back(x); };
    agac.icSiraGez(topla);
    assert(sira.empty());
    for (int x : {5, 2, 8, 2, 9, 1}) agac.ekle(x);
    agac.icSiraGez(topla);
    assert((sira == std::vector<int>{1, 2, 2, 5, 8, 9}));
}

void testHashTablosu() {
    HashTablosu<int> tablo;
    assert(tablo.bul("yok") == nullptr);  // boş tablo
    for (int i = 0; i < 1000; ++i) tablo.ekle(std::to_string(i), i);  // defalarca büyür
    for (int i = 0; i < 1000; ++i) assert(*tablo.bul(std::to_string(i)) == i);
    assert(tablo.bul("1000") == nullptr);
}

void testAlgoritmalar() {
    std::vector<int> v = {3, 1, 2};
    sirala(v, [](int a, int b) { return a < b; });
    assert((v == std::vector<int>{1, 2, 3}));
    assert((filtrele(v, [](int x) { return x % 2 == 1; }) == std::vector<int>{1, 3}));

    std::vector<int> bos;
    sirala(bos, [](int a, int b) { return a < b; });
    assert(bos.empty());

    // Kararlılık: birinci alanı eşit olanların sırası korunur.
    std::vector<std::pair<int, char>> p = {{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}};
    sirala(p, [](const auto& x, const auto& y) { return x.first < y.first; });
    assert((p == std::vector<std::pair<int, char>>{{1, 'b'}, {1, 'd'}, {2, 'a'}, {2, 'c'}}));
}

void testBicim() {
    assert(harfSayisi("Şule") == 4);
    assert(solaYasla("Çağ", 5) == "Çağ  ");
    assert(ondalik(78) == "78.0");
    assert(ondalik(82.4) == "82.4");
    assert(ondalik(89.96) == "89.96");

    assert(turkceOnce("Cem", "Çelik"));  // bayt karşılaştırması Ç'yi Z'nin arkasına atardı
    assert(turkceOnce("Çelik", "Demir"));
    assert(turkceOnce("Şahin", "Tan"));
    assert(turkceOnce("Irmak", "İnce"));
    assert(!turkceOnce("demir", "DEMİR") && !turkceOnce("DEMİR", "demir"));
}

void testNotDefteri() {
    NotDefteri defter;
    assert(defter.onurListesi(3).empty());
    assert(defter.alfabetikListe().empty());

    defter.ogrenciEkle(Ogrenci("202600001", "Ali", "Demir"));
    assert(firlatir<KayitHatasi>([&] { defter.ogrenciEkle(Ogrenci("12", "A", "B")); }));
    assert(firlatir<KayitHatasi>([&] { defter.ogrenciEkle(Ogrenci("202600001", "X", "Y")); }));
    assert(defter.ogrenciler().boyut() == 1);

    auto ders = defter.dersEkle("MAT1001", "Matematik I", 6);
    assert(firlatir<KayitHatasi>([&] { defter.dersEkle("MAT1001", "Tekrar", 3); }));
    assert(firlatir<KayitHatasi>([&] { defter.dersEkle("X", "Kredisiz", 0); }));

    assert(firlatir<OgrenciBulunamadi>([&] { defter.karne("999999999"); }));
    assert(firlatir<DersBulunamadi>([&] { defter.dersBul("YOK"); }));
    assert(firlatir<KayitHatasi>([&] { defter.kayit("202600001", "MAT1001"); }));  // kayıtsız
    assert(firlatir<NotDefteriHatasi>([&] { defter.karne("1"); }));  // ortak tabanla yakalanır

    // Çok öğrenci eklendikten sonra ilk karneye alınan referans hâlâ geçerli olmalı.
    DersKaydi& k = defter.derseKaydet("202600001", ders);
    for (int i = 2; i <= 200; ++i) {
        defter.ogrenciEkle(Ogrenci(std::to_string(202600000 + i), "Ad", "Soyad"));
    }
    k += std::make_unique<Sinav>("Final", 100, 75);
    assert(yakin(defter.karne("202600001").gano(), 2.5));
}

void testOrnekVeri() {
    NotDefteri defter;
    defter.ornekVeriEkle();

    // Proje dokümanındaki örnek oturumun çıktısı.
    assert(yazdir(defter.karne("202612345")) ==
           "--- Karne: Ayşe Yılmaz (202612345) ---\n"
           "BILB2001 Yazılım Geliştirme I (5 kredi)\n"
           "  Sınav  Ara Sınav        %40   78.0\n"
           "  Ödev   Lab Ödevleri     %20   80.0  (ham 90, 1 gün gecikme)\n"
           "  Proje  Dönem Projesi    %40   88.0\n"
           "  Ortalama: 82.4   Harf: BB\n"
           "GANO: 3.00\n");

    // Aynı ders tanımı öğrenciler arasında tek nesnedir.
    assert(&defter.karne("202612345").kayitBul("BILB2001")->ders() ==
           &defter.karne("202612346").kayitBul("BILB2001")->ders());

    assert(firlatir<KayitHatasi>([&] { defter.ornekVeriEkle(); }));  // ikinci kez yüklenmez
    assert(defter.ogrenciler().boyut() == 5);
}

void testRaporlar() {
    NotDefteri defter;
    defter.ornekVeriEkle();

    // BILB2001: Ayşe 82.4, Mehmet 26+16+29.2=71.2, Zeynep 38+20+37.2=95.2, Ali 18+8+21.6=47.6
    auto sonuclar = defter.dersSonuclari("BILB2001");
    DersOzeti ozet = dersOzeti(sonuclar);
    assert(ozet.ogrenciSayisi == 4);
    assert(yakin(ozet.ortalama, (82.4 + 71.2 + 95.2 + 47.6) / 4));
    assert(yakin(ozet.enYuksek, 95.2));
    assert(yakin(ozet.enDusuk, 47.6));
    assert(dersOzeti({}).ogrenciSayisi == 0);

    auto sirali = ortalamayaGoreSirali(sonuclar);
    assert(sirali.front().ogrenci->ad() == "Zeynep");
    assert(sirali.back().ogrenci->ad() == "Ali");

    auto kalan = kalanlar(sonuclar);
    assert(kalan.size() == 1 && kalan.front().ogrenci->ad() == "Ali");

    auto histogram = harfHistogrami(sonuclar);
    assert(histogram.size() == 9);
    assert(histogram[0] == std::make_pair(std::string("AA"), 1));
    assert(histogram[1] == std::make_pair(std::string("BA"), 0));
    assert(histogram[8] == std::make_pair(std::string("FF"), 1));

    auto onur = defter.onurListesi(2);
    assert(onur.size() == 2);
    assert(onur[0].second == "202612347");  // Zeynep
    assert(onur[0].first >= onur[1].first);
    assert(defter.onurListesi(100).size() == 5);  // öğrenci sayısından fazlası istenirse

    std::vector<std::string> soyadlar;
    for (const Ogrenci* o : defter.alfabetikListe()) soyadlar.push_back(o->soyad());
    assert((soyadlar == std::vector<std::string>{"Çakır", "Çelik", "Demir", "Şahin", "Yılmaz"}));
}

void testDosya() {
    NotDefteri defter;
    defter.ornekVeriEkle();
    defter.ogrenciEkle(Ogrenci("202699999", "Tırnak \"lı\"", "Ters \\ Bölü; x"));
    defter.derseKaydet("202699999", defter.dersBul("FIZ1001")) +=
        std::make_unique<Sinav>("Virgüllü", 33.3, 78.123456);

    std::stringstream akis;
    kaydet(defter, akis);
    NotDefteri geri = yukle(akis);

    // Her karne, türleri ve puanlarıyla birlikte aynı metni üretmeli.
    assert(geri.ogrenciler().boyut() == defter.ogrenciler().boyut());
    for (const auto& o : defter.ogrenciler()) {
        assert(yazdir(geri.karne(o.no())) == yazdir(defter.karne(o.no())));
    }
    assert(yakin(geri.karne("202699999").kayitBul("FIZ1001")->ortalama(),
                 defter.karne("202699999").kayitBul("FIZ1001")->ortalama()));

    // Taşıma atamasından sonra hash tablosundaki adresler geçerli kalmalı.
    defter = std::move(geri);
    assert(defter.karne("202612345").ogrenci().ad() == "Ayşe");

    std::stringstream bos;
    assert(yukle(bos).ogrenciler().bosMu());

    auto bozuk = [](const std::string& icerik) {
        return firlatir<DosyaHatasi>([&] {
            std::istringstream is(icerik);
            yukle(is);
        });
    };
    assert(bozuk("BILINMEYEN 1 2 3\n"));
    assert(bozuk("SINAV \"Kayıtsız\" 40 70\n"));  // önünde KAYIT yok
    assert(bozuk("DERS \"A\" \"B\"\n"));           // kredi eksik
    assert(bozuk("OGRENCI \"12\" \"A\" \"B\"\n"));  // geçersiz numara
    assert(firlatir<DosyaHatasi>([] { dosyadanYukle("boyle-bir-dosya-yok.txt"); }));
}

int main() {
    testOgrenci();
    testDegerlendirmeler();
    testDersKaydi();
    testHarfNotu();
    testGano();
    testListe();
    testObek();
    testAramaAgaci();
    testHashTablosu();
    testAlgoritmalar();
    testBicim();
    testNotDefteri();
    testOrnekVeri();
    testRaporlar();
    testDosya();
    std::cout << "Tüm testler geçti\n";
}
