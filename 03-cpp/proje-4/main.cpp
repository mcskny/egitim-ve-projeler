#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <iomanip>

using namespace std;

// Türk alfabesi (29 harf) UTF-8 olarak, sıralı.
const string KUCUK[29] = {"a", "b", "c", "ç", "d", "e", "f", "g", "ğ", "h", "ı", "i", "j", "k", "l",
                          "m", "n", "o", "ö", "p", "r", "s", "ş", "t", "u", "ü", "v", "y", "z"};
const string BUYUK[29] = {"A", "B", "C", "Ç", "D", "E", "F", "G", "Ğ", "H", "I", "İ", "J", "K", "L",
                          "M", "N", "O", "Ö", "P", "R", "S", "Ş", "T", "U", "Ü", "V", "Y", "Z"};

// s'nin i. baytından başlayan UTF-8 karakterinin bayt uzunluğu.
int karakterUzunlugu(const string& s, size_t i) {
    unsigned char c = s[i];
    int n = 1;
    if (c >= 0xF0) n = 4;
    else if (c >= 0xE0) n = 3;
    else if (c >= 0xC0) n = 2;
    if (i + n > s.size()) n = 1;
    return n;
}

// Harfse karşılığını döndürür, değilse karakteri olduğu gibi döndürür.
string atbashKarakter(const string& ch) {
    for (int i = 0; i < 29; i++) {
        if (ch == KUCUK[i]) return KUCUK[28 - i];
        if (ch == BUYUK[i]) return BUYUK[28 - i];
    }
    return ch;
}

// Atbash kendi tersi olduğu için şifreleme ve çözme aynı fonksiyonu kullanır.
string atbash(const string& metin) {
    string sonuc;
    size_t i = 0;
    while (i < metin.size()) {
        int n = karakterUzunlugu(metin, i);
        sonuc += atbashKarakter(metin.substr(i, n));
        i += n;
    }
    return sonuc;
}

bool dosyaOku(const string& ad, string& icerik) {
    ifstream f(ad, ios::binary);
    if (!f) return false;
    stringstream ss;
    ss << f.rdbuf();
    icerik = ss.str();
    return true;
}

bool dosyaYaz(const string& ad, const string& icerik) {
    ofstream f(ad, ios::binary);
    if (!f) return false;
    f << icerik;
    return true;
}

double mikrosaniye(chrono::steady_clock::time_point a, chrono::steady_clock::time_point b) {
    return chrono::duration<double, micro>(b - a).count();
}

int main(int argc, char* argv[]) {
    string girisDosyasi;
    string sifreliDosya = "sifreli_metin.txt";
    string cozulmusDosya = "cozulmus_metin.txt";
    string raporDosyasi = "atbash_report.txt";

    if (argc >= 2) {
        girisDosyasi = argv[1];
    } else {
        cout << "Metin dosyasının adı: ";
        getline(cin, girisDosyasi);
    }

    string metin;
    if (!dosyaOku(girisDosyasi, metin)) {
        cout << "Hata: \"" << girisDosyasi << "\" dosyası açılamadı." << endl;
        return 1;
    }

    auto baslangic = chrono::steady_clock::now();
    string sifreli = atbash(metin);
    auto bitis = chrono::steady_clock::now();
    double sifrelemeSure = mikrosaniye(baslangic, bitis);

    if (!dosyaYaz(sifreliDosya, sifreli)) {
        cout << "Hata: \"" << sifreliDosya << "\" dosyasına yazılamadı." << endl;
        return 1;
    }

    // Şifre çözme, şifreli dosyanın içeriği üzerinden yapılır.
    string okunan;
    dosyaOku(sifreliDosya, okunan);

    baslangic = chrono::steady_clock::now();
    string cozulmus = atbash(okunan);
    bitis = chrono::steady_clock::now();
    double cozmeSure = mikrosaniye(baslangic, bitis);

    if (!dosyaYaz(cozulmusDosya, cozulmus)) {
        cout << "Hata: \"" << cozulmusDosya << "\" dosyasına yazılamadı." << endl;
        return 1;
    }

    bool ayni = (cozulmus == metin);

    ostringstream rapor;
    rapor << fixed << setprecision(3);
    rapor << "ATBASH ŞİFRELEME RAPORU" << endl;
    rapor << "=======================" << endl;
    rapor << "İşlem 1: Şifreleme" << endl;
    rapor << "  Giriş dosyası : " << girisDosyasi << endl;
    rapor << "  Çıkış dosyası : " << sifreliDosya << endl;
    rapor << "  Süre          : " << sifrelemeSure << " µs" << endl;
    rapor << "İşlem 2: Şifre çözme" << endl;
    rapor << "  Giriş dosyası : " << sifreliDosya << endl;
    rapor << "  Çıkış dosyası : " << cozulmusDosya << endl;
    rapor << "  Süre          : " << cozmeSure << " µs" << endl;
    rapor << "Doğrulama: çözülen metin özgün metinle " << (ayni ? "AYNI" : "FARKLI") << endl;

    if (!dosyaYaz(raporDosyasi, rapor.str())) {
        cout << "Hata: \"" << raporDosyasi << "\" dosyasına yazılamadı." << endl;
        return 1;
    }

    cout << rapor.str();
    cout << endl << "Rapor \"" << raporDosyasi << "\" dosyasına kaydedildi." << endl;
    return 0;
}
