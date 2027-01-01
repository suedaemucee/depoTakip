#include <compare>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace depo {

class Para {
public:
    explicit Para(long long kurus = 0) : kurus_(kurus) {}

    long long kurus() const { return kurus_; }

    Para operator+(const Para& sag) const { return Para(kurus_ + sag.kurus_); }
    Para operator-(const Para& sag) const { return Para(kurus_ - sag.kurus_); }
    Para operator*(int adet) const { return Para(kurus_ * adet); }

    Para& operator+=(const Para& sag) {
        kurus_ += sag.kurus_;
        return *this;
    }

    Para& operator-=(const Para& sag) {
        kurus_ -= sag.kurus_;
        return *this;
    }

    auto operator<=>(const Para&) const = default;
    bool operator==(const Para&) const = default;

    friend Para operator*(int adet, const Para& p) { return p * adet; }

    friend std::ostream& operator<<(std::ostream& os, const Para& p) {
        long long mutlak = p.kurus_ < 0 ? -p.kurus_ : p.kurus_;
        long long lira = mutlak / 100;
        long long kurus = mutlak % 100;

        if (p.kurus_ < 0) {
            os << '-';
        }
        os << lira << ',' << (kurus < 10 ? "0" : "") << kurus << " TL";
        return os;
    }

private:
    long long kurus_;
};

struct Tarih {
    int yil = 2026;
    int ay  = 1;
    int gun = 1;

    auto operator<=>(const Tarih&) const = default;
    bool operator==(const Tarih&) const = default;

    friend std::ostream& operator<<(std::ostream& os, const Tarih& t) {
        os << std::setfill('0')
           << std::setw(4) << t.yil << ' '
           << std::setw(2) << t.ay  << ' '
           << std::setw(2) << t.gun << std::setfill(' ');
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Tarih& t) {
        return is >> t.yil >> t.ay >> t.gun;
    }
};

template <typename T>
class Yigin {
private:
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;
        Dugum(T d, std::unique_ptr<Dugum> s)
            : deger(std::move(d)), sonraki(std::move(s)) {}
    };

public:
    class const_iterator {
    public:
        explicit const_iterator(const Dugum* dugum) : dugum_(dugum) {}

        const T& operator*() const { return dugum_->deger; }
        const T* operator->() const { return &dugum_->deger; }

        const_iterator& operator++() {
            if (dugum_) {
                dugum_ = dugum_->sonraki.get();
            }
            return *this;
        }

        bool operator!=(const const_iterator& diger) const {
            return dugum_ != diger.dugum_;
        }

        bool operator==(const const_iterator& diger) const {
            return dugum_ == diger.dugum_;
        }

    private:
        const Dugum* dugum_;
    };

    Yigin() = default;
    Yigin(const Yigin&) = delete;
    Yigin& operator=(const Yigin&) = delete;
    Yigin(Yigin&&) = default;
    Yigin& operator=(Yigin&&) = default;

    void ekle(T deger) {
        tepe_ = std::make_unique<Dugum>(std::move(deger), std::move(tepe_));
        ++boyut_;
    }

    bool bosMu() const { return tepe_ == nullptr; }
    std::size_t boyut() const { return boyut_; }

    const T& tepe() const { return tepe_->deger; }

    T cikar() {
        T donus = std::move(tepe_->deger);
        tepe_ = std::move(tepe_->sonraki);
        --boyut_;
        return donus;
    }

    const_iterator begin() const { return const_iterator(tepe_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum> tepe_;
    std::size_t boyut_ = 0;
};

template <typename T>
class Kuyruk {
private:
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;
        explicit Dugum(T d) : deger(std::move(d)) {}
    };

public:
    class const_iterator {
    public:
        explicit const_iterator(const Dugum* dugum) : dugum_(dugum) {}

        const T& operator*() const { return dugum_->deger; }
        const T* operator->() const { return &dugum_->deger; }

        const_iterator& operator++() {
            if (dugum_) {
                dugum_ = dugum_->sonraki.get();
            }
            return *this;
        }

        bool operator!=(const const_iterator& diger) const {
            return dugum_ != diger.dugum_;
        }

    private:
        const Dugum* dugum_;
    };

    Kuyruk() = default;
    Kuyruk(const Kuyruk&) = delete;
    Kuyruk& operator=(const Kuyruk&) = delete;
    Kuyruk(Kuyruk&&) = default;
    Kuyruk& operator=(Kuyruk&&) = default;

    void ekle(T deger) {
        auto yeni = std::make_unique<Dugum>(std::move(deger));
        Dugum* ham = yeni.get();
        if (!son_) {
            bas_ = std::move(yeni);
            son_ = ham;
        } else {
            son_->sonraki = std::move(yeni);
            son_ = ham;
        }
        ++boyut_;
    }

    bool bosMu() const { return bas_ == nullptr; }
    std::size_t boyut() const { return boyut_; }

    const T& on() const { return bas_->deger; }

    T cikar() {
        T donus = std::move(bas_->deger);
        bas_ = std::move(bas_->sonraki);
        if (!bas_) {
            son_ = nullptr;
        }
        --boyut_;
        return donus;
    }

    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr;
    std::size_t boyut_ = 0;
};

class Urun {
public:
    Urun(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik = 5)
        : barkod_(std::move(barkod)),
          ad_(std::move(ad)),
          fiyat_(fiyat),
          stok_(stok),
          kritikEsik_(kritikEsik) {}

    virtual ~Urun() = default;

    virtual std::string kategori() const = 0;
    virtual int kdvYuzde() const = 0;

    virtual bool satilabilirMi(const Tarih&) const {
        return stok_ > 0;
    }

    virtual void detayYazdir(std::ostream& os) const {
        os << "[" << kategori() << "] "
           << barkod_ << " " << ad_ << " | "
           << fiyat_ << " | stok: " << stok_
           << " (kritik: " << kritikEsik_ << ", KDV %" << kdvYuzde() << ")";
    }

    const std::string& barkod() const { return barkod_; }
    const std::string& ad() const { return ad_; }
    Para fiyat() const { return fiyat_; }
    int stok() const { return stok_; }
    int kritikEsik() const { return kritikEsik_; }

    void stokAyarla(int yeniStok) { stok_ = yeniStok; }
    bool stokDegistir(int delta) {
        if (stok_ + delta < 0) {
            return false;
        }
        stok_ += delta;
        return true;
    }

protected:
    std::string barkod_;
    std::string ad_;
    Para fiyat_;
    int stok_;
    int kritikEsik_;
};

class GidaUrunu : public Urun {
public:
    GidaUrunu(std::string barkod, std::string ad, Para fiyat, int stok, Tarih skt, int kritikEsik = 5)
        : Urun(std::move(barkod), std::move(ad), fiyat, stok, kritikEsik), skt_(skt) {}

    std::string kategori() const override { return "Gıda"; }
    int kdvYuzde() const override { return 10; }

    bool satilabilirMi(const Tarih& bugun) const override {
        return Urun::satilabilirMi(bugun) && (bugun <= skt_);
    }

    const Tarih& skt() const { return skt_; }

    void detayYazdir(std::ostream& os) const override {
        Urun::detayYazdir(os);
        os << " | SKT: " << skt_;
    }

private:
    Tarih skt_;
};

class ElektronikUrun : public Urun {
public:
    ElektronikUrun(std::string barkod, std::string ad, Para fiyat, int stok, int garantiAy, int kritikEsik = 3)
        : Urun(std::move(barkod), std::move(ad), fiyat, stok, kritikEsik), garantiAy_(garantiAy) {}

    std::string kategori() const override { return "Elektronik"; }
    int kdvYuzde() const override { return 20; }

    int garantiAy() const { return garantiAy_; }

    void detayYazdir(std::ostream& os) const override {
        Urun::detayYazdir(os);
        os << " | garanti: " << garantiAy_ << " ay";
    }

private:
    int garantiAy_;
};

class TemizlikUrunu : public Urun {
public:
    TemizlikUrunu(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik = 5)
        : Urun(std::move(barkod), std::move(ad), fiyat, stok, kritikEsik) {}

    std::string kategori() const override { return "Temizlik"; }
    int kdvYuzde() const override { return 20; }
};

enum class HareketTipi {
    Giris,
    Cikis
};

struct StokHareketi {
    std::string barkod;
    HareketTipi tip;
    int miktar;
    Tarih tarih;
};

struct Siparis {
    std::string barkod;
    int miktar;
    Para birimMaliyet;
};

class Depo {
public:
    explicit Depo(Tarih bugun) : bugun_(bugun) {}

    Depo(const Depo&) = delete;
    Depo& operator=(const Depo&) = delete;
    Depo(Depo&&) = default;
    Depo& operator=(Depo&&) = default;

    void urunEkle(std::unique_ptr<Urun> urun) {
        if (!urun) return;
        urunler_.push_back(std::move(urun));
    }

    Urun* bul(const std::string& barkod) {
        for (auto& u : urunler_) {
            if (u->barkod() == barkod) {
                return u.get();
            }
        }
        return nullptr;
    }

    const Urun* bul(const std::string& barkod) const {
        for (const auto& u : urunler_) {
            if (u->barkod() == barkod) {
                return u.get();
            }
        }
        return nullptr;
    }

    bool stokGiris(const std::string& barkod, int miktar, bool kayitEkle = true) {
        Urun* u = bul(barkod);
        if (!u || miktar <= 0) {
            return false;
        }
        u->stokDegistir(miktar);
        if (kayitEkle) {
            gecmis_.ekle(StokHareketi{barkod, HareketTipi::Giris, miktar, bugun_});
        }
        return true;
    }

    bool stokCikis(const std::string& barkod, int miktar, std::string* hataMesaji = nullptr) {
        Urun* u = bul(barkod);
        if (!u) {
            if (hataMesaji) *hataMesaji = "Ürün bulunamadı.";
            return false;
        }
        if (miktar <= 0) {
            if (hataMesaji) *hataMesaji = "Geçersiz miktar.";
            return false;
        }
        if (u->stok() < miktar) {
            if (hataMesaji) {
                std::ostringstream oss;
                oss << "Yetersiz stok: " << u->ad() << " için en çok " << u->stok() << " adet çıkılabilir.";
                *hataMesaji = oss.str();
            }
            return false;
        }
        u->stokDegistir(-miktar);
        gecmis_.ekle(StokHareketi{barkod, HareketTipi::Cikis, miktar, bugun_});
        return true;
    }

    bool geriAl(std::string* bilgiMesaji = nullptr) {
        if (gecmis_.bosMu()) {
            if (bilgiMesaji) *bilgiMesaji = "Geri alınacak hareket yok.";
            return false;
        }
        StokHareketi son = gecmis_.cikar();
        Urun* u = bul(son.barkod);
        if (!u) {
            if (bilgiMesaji) *bilgiMesaji = "Hareketin ürünü depoda bulunamadı.";
            return false;
        }

        if (son.tip == HareketTipi::Giris) {
            if (!u->stokDegistir(-son.miktar)) {
                gecmis_.ekle(son);
                if (bilgiMesaji) *bilgiMesaji = "Geri alma başarısız: mevcut stok yetersiz.";
                return false;
            }
        } else {
            u->stokDegistir(son.miktar);
        }

        if (bilgiMesaji) {
            *bilgiMesaji = "Son hareket geri alındı (" + son.barkod + ").";
        }
        return true;
    }

    void siparisVer(Siparis s) {
        bekleyenSiparisler_.ekle(std::move(s));
    }

    bool siparisTeslimAl(std::string* bilgiMesaji = nullptr) {
        if (bekleyenSiparisler_.bosMu()) {
            if (bilgiMesaji) *bilgiMesaji = "Bekleyen sipariş yok.";
            return false;
        }
        Siparis s = bekleyenSiparisler_.cikar();
        Urun* u = bul(s.barkod);
        if (!u) {
            if (bilgiMesaji) *bilgiMesaji = "Siparişin barkodu (" + s.barkod + ") depoda bulunamadı.";
            return false;
        }
        u->stokDegistir(s.miktar);
        gecmis_.ekle(StokHareketi{s.barkod, HareketTipi::Giris, s.miktar, bugun_});
        if (bilgiMesaji) {
            *bilgiMesaji = "Sipariş teslim alındı: " + s.barkod + " (+" + std::to_string(s.miktar) + ")";
        }
        return true;
    }

    void listele() const {
        if (urunler_.empty()) {
            std::cout << "Depoda ürün yok.\n";
            return;
        }
        for (const auto& u : urunler_) {
            u->detayYazdir(std::cout);
            std::cout << (u->satilabilirMi(bugun_) ? " [Satılabilir]" : " [Satılamaz]") << "\n";
        }
    }

    void gecmisYazdir() const {
        if (gecmis_.bosMu()) {
            std::cout << "Hareket geçmişi boş.\n";
            return;
        }
        std::cout << "--- Hareket Geçmişi (En yeniden eskiye) ---\n";
        for (const auto& h : gecmis_) {
            std::cout << h.tarih << " | "
                      << (h.tip == HareketTipi::Giris ? "GİRİŞ" : "ÇIKIŞ") << " | "
                      << h.barkod << " | " << h.miktar << " adet\n";
        }
    }

    void siparisleriYazdir() const {
        if (bekleyenSiparisler_.bosMu()) {
            std::cout << "Bekleyen sipariş yok.\n";
            return;
        }
        std::cout << "--- Bekleyen Siparişler (FIFO) ---\n";
        for (const auto& s : bekleyenSiparisler_) {
            std::cout << s.barkod << " | " << s.miktar << " adet | birim: " << s.birimMaliyet << "\n";
        }
    }

    Para toplamEnvanterDegeri() const {
        Para toplam(0);
        for (const auto& u : urunler_) {
            toplam += u->fiyat() * u->stok();
        }
        return toplam;
    }

    void raporlar() const {
        std::cout << "--- Kritik Stok (Eşik altı) ---\n";
        bool kritikVar = false;
        for (const auto& u : urunler_) {
            if (u->stok() < u->kritikEsik()) {
                std::cout << u->ad() << " (" << u->barkod() << ") "
                          << u->stok() << " < " << u->kritikEsik() << "\n";
                kritikVar = true;
            }
        }
        if (!kritikVar) {
            std::cout << "Kritik seviyede ürün yok.\n";
        }

        std::cout << "Toplam envanter değeri: " << toplamEnvanterDegeri() << "\n";
    }

    void ornekVeriYukle() {
        urunler_.clear();
        urunEkle(std::make_unique<GidaUrunu>(
            "8690001", "Süt 1 L", Para(3250), 12, Tarih{2026, 11, 26}, 5));
        urunEkle(std::make_unique<ElektronikUrun>(
            "8690042", "AA Pil (4'lü)", Para(8990), 3, 24, 5));
        urunEkle(std::make_unique<TemizlikUrunu>(
            "8690077", "Bulaşık Det.", Para(7400), 20, 5));
    }

private:
    Tarih bugun_;
    std::vector<std::unique_ptr<Urun>> urunler_;
    Yigin<StokHareketi> gecmis_;
    Kuyruk<Siparis> bekleyenSiparisler_;
};

} // namespace depo

int main() {
    depo::Tarih bugun{2026, 11, 23};
    depo::Depo d(bugun);
    d.ornekVeriYukle();

    int secim = -1;
    while (secim != 0) {
        std::cout << "\n====== DepoTakip ===== (bugun: " << bugun << ")\n"
                  << "1) Urun ekle       2) Listele          3) Stok giris\n"
                  << "4) Stok cikis      5) Son hareketi geri al\n"
                  << "6) Siparis ver     7) Siparis teslim al\n"
                  << "8) Raporlar        9) Gecmisi goster   10) Bekleyen siparisler\n"
                  << "11) Ornek veri yukle                 0) Cikis\n"
                  << "Seciminiz: ";

        if (!(std::cin >> secim)) {
            break;
        }

        if (secim == 1) {
            int tur = 1;
            std::string barkod, ad;
            long long kurus = 0;
            int stok = 0, kritik = 5;
            std::cout << "Tur (1: Gida, 2: Elektronik, 3: Temizlik): ";
            std::cin >> tur;
            std::cout << "Barkod: ";
            std::cin >> barkod;
            std::cin.ignore();
            std::cout << "Ad: ";
            std::getline(std::cin, ad);
            std::cout << "Birim fiyat (kurus): ";
            std::cin >> kurus;
            std::cout << "Stok: ";
            std::cin >> stok;
            std::cout << "Kritik esik: ";
            std::cin >> kritik;

            if (tur == 1) {
                depo::Tarih skt;
                std::cout << "SKT (YYYY AA GG): ";
                std::cin >> skt;
                d.urunEkle(std::make_unique<depo::GidaUrunu>(
                    barkod, ad, depo::Para(kurus), stok, skt, kritik));
            } else if (tur == 2) {
                int garanti = 12;
                std::cout << "Garanti (ay): ";
                std::cin >> garanti;
                d.urunEkle(std::make_unique<depo::ElektronikUrun>(
                    barkod, ad, depo::Para(kurus), stok, garanti, kritik));
            } else {
                d.urunEkle(std::make_unique<depo::TemizlikUrunu>(
                    barkod, ad, depo::Para(kurus), stok, kritik));
            }
        } else if (secim == 2) {
            d.listele();
        } else if (secim == 3) {
            std::string barkod;
            int miktar = 0;
            std::cout << "Barkod: ";
            std::cin >> barkod;
            std::cout << "Miktar: ";
            std::cin >> miktar;
            if (!d.stokGiris(barkod, miktar)) {
                std::cout << "Stok girişi başarısız.\n";
            }
        } else if (secim == 4) {
            std::string barkod, hata;
            int miktar = 0;
            std::cout << "Barkod: ";
            std::cin >> barkod;
            std::cout << "Miktar: ";
            std::cin >> miktar;
            if (!d.stokCikis(barkod, miktar, &hata)) {
                std::cout << hata << "\n";
            }
        } else if (secim == 5) {
            std::string bilgi;
            d.geriAl(&bilgi);
            std::cout << bilgi << "\n";
        } else if (secim == 6) {
            std::string barkod;
            int miktar = 0;
            long long maliyetKurus = 0;
            std::cout << "Barkod: ";
            std::cin >> barkod;
            std::cout << "Miktar: ";
            std::cin >> miktar;
            std::cout << "Birim maliyet (kuruş): ";
            std::cin >> maliyetKurus;
            d.siparisVer(depo::Siparis{barkod, miktar, depo::Para(maliyetKurus)});
        } else if (secim == 7) {
            std::string bilgi;
            d.siparisTeslimAl(&bilgi);
            std::cout << bilgi << "\n";
        } else if (secim == 8) {
            d.raporlar();
        } else if (secim == 9) {
            d.gecmisYazdir();
        } else if (secim == 10) {
            d.siparisleriYazdir();
        } else if (secim == 11) {
            d.ornekVeriYukle();
            std::cout << "Örnek veri yüklendi.\n";
        }
    }

    return 0;
}