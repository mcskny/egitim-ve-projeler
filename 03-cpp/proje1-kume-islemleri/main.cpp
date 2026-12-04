// Proje 1 - Kümelerle Temel İşlemler

#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <chrono>

#include "nlohmann/json.hpp"

using namespace std;
using json = nlohmann::ordered_json;

// JSON içindeki listeyi okuyup kümeye ekler. Sorun varsa mesaj yazar ve false döndürür.
bool listeyiOku(const json& veri, string anahtar, set<int>& kume) {
    if (!veri.contains(anahtar)) {
        cout << "Hata: JSON dosyasında \"" << anahtar << "\" listesi bulunamadı." << endl;
        return false;
    }
    if (!veri[anahtar].is_array()) {
        cout << "Hata: \"" << anahtar << "\" bir liste olmalıdır." << endl;
        return false;
    }

    for (const json& eleman : veri[anahtar]) {
        if (!eleman.is_number_integer()) {
            cout << "Hata: \"" << anahtar << "\" listesinde tam sayı olmayan bir eleman var: "
                 << eleman << endl;
            return false;
        }
        kume.insert(eleman.get<int>());
    }
    return true;
}

// A ∪ B : A'nın tüm elemanları + B'nin tüm elemanları
set<int> birlesim(const set<int>& a, const set<int>& b) {
    set<int> sonuc = a;
    for (int x : b) {
        sonuc.insert(x);
    }
    return sonuc;
}

// A ∩ B : hem A'da hem B'de olan elemanlar
set<int> kesisim(const set<int>& a, const set<int>& b) {
    set<int> sonuc;
    for (int x : a) {
        if (b.count(x) == 1) {
            sonuc.insert(x);
        }
    }
    return sonuc;
}

// A - B : A'da olup B'de olmayan elemanlar
set<int> fark(const set<int>& a, const set<int>& b) {
    set<int> sonuc;
    for (int x : a) {
        if (b.count(x) == 0) {
            sonuc.insert(x);
        }
    }
    return sonuc;
}

// İki zaman arasındaki farkı mikrosaniye olarak döndürür.
double sureHesapla(chrono::steady_clock::time_point baslangic, chrono::steady_clock::time_point bitis) {
    return chrono::duration<double, micro>(bitis - baslangic).count();
}

void kumeyiYazdir(string isim, const set<int>& kume) {
    cout << isim << " = { ";
    for (int x : kume) {
        cout << x << " ";
    }
    cout << "}" << endl;
}

int main(int argc, char* argv[]) {
    string girisDosyasi;
    string cikisDosyasi;

    // Dosya adları komut satırından verilebilir, verilmezse kullanıcıya sorulur.
    if (argc >= 2) {
        girisDosyasi = argv[1];
    } else {
        cout << "Giriş JSON dosyasının adı: ";
        getline(cin, girisDosyasi);
    }

    if (argc >= 3) {
        cikisDosyasi = argv[2];
    } else {
        cout << "Çıkış JSON dosyasının adı [sonuc.json]: ";
        getline(cin, cikisDosyasi);
        if (cikisDosyasi == "") {
            cikisDosyasi = "sonuc.json";
        }
    }

    // 1) Verilerin okunması
    ifstream giris(girisDosyasi);
    if (!giris) {
        cout << "Hata: \"" << girisDosyasi << "\" dosyası açılamadı." << endl;
        return 1;
    }

    json veri = json::parse(giris, nullptr, false);
    if (veri.is_discarded()) {
        cout << "Hata: Dosya geçerli bir JSON değil." << endl;
        return 1;
    }

    set<int> a;
    set<int> b;
    if (!listeyiOku(veri, "A", a) || !listeyiOku(veri, "B", b)) {
        return 1;
    }

    // 2) ve 3) Küme işlemleri ve her birinin süresi
    auto baslangic = chrono::steady_clock::now();
    set<int> birlesimSonuc = birlesim(a, b);
    auto bitis = chrono::steady_clock::now();
    double birlesimSure = sureHesapla(baslangic, bitis);

    baslangic = chrono::steady_clock::now();
    set<int> kesisimSonuc = kesisim(a, b);
    bitis = chrono::steady_clock::now();
    double kesisimSure = sureHesapla(baslangic, bitis);

    baslangic = chrono::steady_clock::now();
    set<int> aFarkB = fark(a, b);
    bitis = chrono::steady_clock::now();
    double aFarkBSure = sureHesapla(baslangic, bitis);

    baslangic = chrono::steady_clock::now();
    set<int> bFarkA = fark(b, a);
    bitis = chrono::steady_clock::now();
    double bFarkASure = sureHesapla(baslangic, bitis);

    // 4) Sonuçların kaydedilmesi
    json cikti;
    cikti["girdi"]["A"] = a;
    cikti["girdi"]["B"] = b;
    cikti["islemler"]["birlesim"]["sonuc"] = birlesimSonuc;
    cikti["islemler"]["birlesim"]["sure_mikrosaniye"] = birlesimSure;
    cikti["islemler"]["kesisim"]["sonuc"] = kesisimSonuc;
    cikti["islemler"]["kesisim"]["sure_mikrosaniye"] = kesisimSure;
    cikti["islemler"]["A_fark_B"]["sonuc"] = aFarkB;
    cikti["islemler"]["A_fark_B"]["sure_mikrosaniye"] = aFarkBSure;
    cikti["islemler"]["B_fark_A"]["sonuc"] = bFarkA;
    cikti["islemler"]["B_fark_A"]["sure_mikrosaniye"] = bFarkASure;

    ofstream cikis(cikisDosyasi);
    if (!cikis) {
        cout << "Hata: \"" << cikisDosyasi << "\" dosyasına yazılamadı." << endl;
        return 1;
    }
    cikis << cikti.dump(4) << endl;

    // Sonuçları ekrana da yaz
    cout << endl;
    kumeyiYazdir("A", a);
    kumeyiYazdir("B", b);
    kumeyiYazdir("A birleşim B", birlesimSonuc);
    cout << "    süre: " << birlesimSure << " µs" << endl;
    kumeyiYazdir("A kesişim B", kesisimSonuc);
    cout << "    süre: " << kesisimSure << " µs" << endl;
    kumeyiYazdir("A - B", aFarkB);
    cout << "    süre: " << aFarkBSure << " µs" << endl;
    kumeyiYazdir("B - A", bFarkA);
    cout << "    süre: " << bFarkASure << " µs" << endl;

    cout << endl << "Sonuçlar \"" << cikisDosyasi << "\" dosyasına kaydedildi." << endl;
    return 0;
}
