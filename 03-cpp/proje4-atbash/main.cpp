// Proje 4 - Türkçe Karakter Destekli Atbash Metin Şifreleme

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>

using namespace std;

// Türk alfabesi (29 harf). Atbash'te i. harf, sondan i. harfle yer değiştirir: a <-> z, b <-> y ...
const int HARF_SAYISI = 29;
const string kucukHarfler[HARF_SAYISI] = {"a", "b", "c", "ç", "d", "e", "f", "g", "ğ", "h", "ı", "i", "j", "k", "l",
                                          "m", "n", "o", "ö", "p", "r", "s", "ş", "t", "u", "ü", "v", "y", "z"};
const string buyukHarfler[HARF_SAYISI] = {"A", "B", "C", "Ç", "D", "E", "F", "G", "Ğ", "H", "I", "İ", "J", "K", "L",
                                          "M", "N", "O", "Ö", "P", "R", "S", "Ş", "T", "U", "Ü", "V", "Y", "Z"};

// UTF-8'de bir karakterin kaç bayt olduğunu ilk baytına bakarak bulur.
// İngilizce harfler 1 bayt, ç ğ ı ö ş ü gibi Türkçe harfler 2 bayttır.
int karakterUzunlugu(char ilkBayt) {
    unsigned char b = ilkBayt;
    if (b < 128) return 1;
    if ((b & 0xE0) == 0xC0) return 2;
    if ((b & 0xF0) == 0xE0) return 3;
    return 4;
}

// Tek bir harfin Atbash karşılığını döndürür. Alfabede olmayan karakterler aynen kalır.
string harfiDonustur(const string& harf) {
    for (int i = 0; i < HARF_SAYISI; i++) {
        if (harf == kucukHarfler[i]) {
            return kucukHarfler[HARF_SAYISI - 1 - i];
        }
        if (harf == buyukHarfler[i]) {
            return buyukHarfler[HARF_SAYISI - 1 - i];
        }
    }
    return harf;
}

// Metindeki her karakteri Atbash ile dönüştürür. Atbash'te şifreleme ve çözme aynı işlemdir.
string atbash(const string& metin) {
    string sonuc;
    size_t i = 0;
    while (i < metin.size()) {
        int uzunluk = karakterUzunlugu(metin[i]);
        string harf = metin.substr(i, uzunluk);
        sonuc += harfiDonustur(harf);
        i += uzunluk;
    }
    return sonuc;
}

bool dosyaOku(const string& dosyaAdi, string& metin) {
    ifstream dosya(dosyaAdi);
    if (!dosya) {
        return false;
    }
    char c;
    while (dosya.get(c)) {
        metin += c;
    }
    return true;
}

bool dosyayaYaz(const string& dosyaAdi, const string& metin) {
    ofstream dosya(dosyaAdi);
    if (!dosya) {
        return false;
    }
    dosya << metin;
    return true;
}

double sureHesapla(chrono::steady_clock::time_point baslangic, chrono::steady_clock::time_point bitis) {
    return chrono::duration<double, micro>(bitis - baslangic).count();
}

int main() {
    string girisDosyasi;
    string sifreliDosya = "sifreli_metin.txt";
    string cozulmusDosya = "cozulmus_metin.txt";
    string raporDosyasi = "atbash_report.txt";

    // 1) Dosyadan okuma
    cout << "Şifrelenecek metin dosyası: ";
    getline(cin, girisDosyasi);

    string metin;
    if (!dosyaOku(girisDosyasi, metin)) {
        cout << "Hata: \"" << girisDosyasi << "\" dosyası açılamadı." << endl;
        return 1;
    }
    if (metin == "") {
        cout << "Hata: Dosya boş." << endl;
        return 1;
    }

    // 2) ve 3) Şifreleme
    auto baslangic = chrono::steady_clock::now();
    string sifreli = atbash(metin);
    auto bitis = chrono::steady_clock::now();
    double sifrelemeSure = sureHesapla(baslangic, bitis);

    if (!dosyayaYaz(sifreliDosya, sifreli)) {
        cout << "Hata: \"" << sifreliDosya << "\" dosyasına yazılamadı." << endl;
        return 1;
    }

    // 4) Şifre çözme (aynı eşleme tekrar uygulanır)
    baslangic = chrono::steady_clock::now();
    string cozulmus = atbash(sifreli);
    bitis = chrono::steady_clock::now();
    double cozmeSure = sureHesapla(baslangic, bitis);

    if (!dosyayaYaz(cozulmusDosya, cozulmus)) {
        cout << "Hata: \"" << cozulmusDosya << "\" dosyasına yazılamadı." << endl;
        return 1;
    }

    bool dogru = (cozulmus == metin);

    cout << endl << "--- Şifreleme ---" << endl;
    cout << "Giriş dosyası : " << girisDosyasi << endl;
    cout << "Çıkış dosyası : " << sifreliDosya << endl;
    cout << "Süre          : " << sifrelemeSure << " µs" << endl;
    cout << endl << "--- Şifre Çözme ---" << endl;
    cout << "Giriş dosyası : " << sifreliDosya << endl;
    cout << "Çıkış dosyası : " << cozulmusDosya << endl;
    cout << "Süre          : " << cozmeSure << " µs" << endl;
    cout << endl << "Çözülen metin orijinal metinle " << (dogru ? "aynı." : "AYNI DEĞİL!") << endl;

    // 5) ve 6) Raporlama
    ofstream rapor(raporDosyasi);
    if (!rapor) {
        cout << "Hata: \"" << raporDosyasi << "\" dosyasına yazılamadı." << endl;
        return 1;
    }
    rapor << "=== ATBASH İŞLEM RAPORU ===" << endl;
    rapor << endl;
    rapor << "İşlem türü    : Şifreleme" << endl;
    rapor << "Giriş dosyası : " << girisDosyasi << endl;
    rapor << "Çıkış dosyası : " << sifreliDosya << endl;
    rapor << "Süre (µs)     : " << sifrelemeSure << endl;
    rapor << endl;
    rapor << "İşlem türü    : Şifre çözme" << endl;
    rapor << "Giriş dosyası : " << sifreliDosya << endl;
    rapor << "Çıkış dosyası : " << cozulmusDosya << endl;
    rapor << "Süre (µs)     : " << cozmeSure << endl;
    rapor << endl;
    rapor << "Doğrulama     : " << (dogru ? "Çözülen metin orijinal metinle aynı" : "Çözülen metin orijinal metinden farklı") << endl;

    cout << "Rapor \"" << raporDosyasi << "\" dosyasına kaydedildi." << endl;
    return 0;
}
