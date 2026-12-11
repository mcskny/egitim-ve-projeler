#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <iomanip>

using namespace std;

typedef vector<string> Metin; // Her eleman bir UTF-8 karakter.

Metin karakterlereAyir(const string& s) {
    Metin sonuc;
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = s[i];
        size_t n = 1;
        if (c >= 0xF0) n = 4;
        else if (c >= 0xE0) n = 3;
        else if (c >= 0xC0) n = 2;
        if (i + n > s.size()) n = 1;
        sonuc.push_back(s.substr(i, n));
        i += n;
    }
    return sonuc;
}

string birlestir(const Metin& m) {
    string s;
    for (const string& c : m) s += c;
    return s;
}

const string TR_KUCUK = "abcçdefgğhıijklmnoöprsştuüvyzqwx";
const string TR_BUYUK = "ABCÇDEFGĞHIİJKLMNOÖPRSŞTUÜVYZQWX";

// Tek karakteri Türkçe kurallarıyla küçük harfe çevirir.
string kucukHarf(const string& ch) {
    Metin k = karakterlereAyir(TR_KUCUK);
    Metin b = karakterlereAyir(TR_BUYUK);
    for (size_t i = 0; i < b.size(); i++) {
        if (ch == b[i]) return k[i];
    }
    return ch;
}

bool harfMi(const string& ch) {
    if (ch.size() == 1) {
        unsigned char c = ch[0];
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }
    Metin k = karakterlereAyir(TR_KUCUK);
    Metin b = karakterlereAyir(TR_BUYUK);
    for (size_t i = 0; i < k.size(); i++) {
        if (ch == k[i] || ch == b[i]) return true;
    }
    return false;
}

string kucukYap(const string& kelime) {
    string s;
    for (const string& c : karakterlereAyir(kelime)) s += kucukHarf(c);
    return s;
}

// Metni kelimelere böler (harf ve rakam dizileri).
vector<string> kelimeleriBul(const string& metin) {
    vector<string> kelimeler;
    string gecerli;
    for (const string& c : karakterlereAyir(metin)) {
        if (harfMi(c)) {
            gecerli += c;
        } else if (!gecerli.empty()) {
            kelimeler.push_back(gecerli);
            gecerli.clear();
        }
    }
    if (!gecerli.empty()) kelimeler.push_back(gecerli);
    return kelimeler;
}

int cumleSayisi(const string& metin) {
    int sayi = 0;
    bool kelimeVar = false;
    for (const string& c : karakterlereAyir(metin)) {
        if (c == "." || c == "!" || c == "?" || c == "…") {
            if (kelimeVar) sayi++;
            kelimeVar = false;
        } else if (harfMi(c)) {
            kelimeVar = true;
        }
    }
    if (kelimeVar) sayi++; // Noktasız biten son cümle.
    return sayi;
}

struct Analiz {
    int kelimeSayisi = 0;
    int cumleSayisi = 0;
    double ortalamaUzunluk = 0;
    string enSikKelime;
    int enSikSayi = 0;
};

Analiz analizEt(const string& metin) {
    Analiz a;
    vector<string> kelimeler = kelimeleriBul(metin);
    a.kelimeSayisi = kelimeler.size();
    a.cumleSayisi = cumleSayisi(metin);

    map<string, int> sayac;
    long toplamUzunluk = 0;
    for (const string& k : kelimeler) {
        toplamUzunluk += karakterlereAyir(k).size();
        string kucuk = kucukYap(k);
        sayac[kucuk]++;
        if (sayac[kucuk] > a.enSikSayi) {
            a.enSikSayi = sayac[kucuk];
            a.enSikKelime = kucuk;
        }
    }
    if (a.kelimeSayisi > 0) a.ortalamaUzunluk = (double)toplamUzunluk / a.kelimeSayisi;
    return a;
}

// Büyük/küçük harf farkı gözetmeden tam kelime eşleşmesi sayar.
int kelimeAra(const string& metin, const string& aranan) {
    string hedef = kucukYap(aranan);
    int sayi = 0;
    for (const string& k : kelimeleriBul(metin)) {
        if (kucukYap(k) == hedef) sayi++;
    }
    return sayi;
}

// Eşleşen tam kelimeleri yeni kelimeyle değiştirir; noktalama ve boşluk korunur.
string kelimeDegistir(const string& metin, const string& eski, const string& yeni, int& degisen) {
    string hedef = kucukYap(eski);
    string sonuc;
    string gecerli;
    degisen = 0;

    auto bitir = [&]() {
        if (gecerli.empty()) return;
        if (kucukYap(gecerli) == hedef) {
            sonuc += yeni;
            degisen++;
        } else {
            sonuc += gecerli;
        }
        gecerli.clear();
    };

    for (const string& c : karakterlereAyir(metin)) {
        if (harfMi(c)) {
            gecerli += c;
        } else {
            bitir();
            sonuc += c;
        }
    }
    bitir();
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

double mikrosaniye(chrono::steady_clock::time_point a, chrono::steady_clock::time_point b) {
    return chrono::duration<double, micro>(b - a).count();
}

int main(int argc, char* argv[]) {
    string dosyaAdi;
    if (argc >= 2) {
        dosyaAdi = argv[1];
    } else {
        cout << "Metin dosyasının adı (.txt): ";
        getline(cin, dosyaAdi);
    }

    string metin;
    if (!dosyaOku(dosyaAdi, metin)) {
        cout << "Hata: \"" << dosyaAdi << "\" dosyası açılamadı." << endl;
        return 1;
    }

    auto t0 = chrono::steady_clock::now();
    Analiz analiz = analizEt(metin);
    auto t1 = chrono::steady_clock::now();
    double analizSure = mikrosaniye(t0, t1);

    cout << endl << "--- Metin Analizi ---" << endl;
    cout << "Toplam kelime sayısı : " << analiz.kelimeSayisi << endl;
    cout << "En sık kelime        : " << analiz.enSikKelime << " (" << analiz.enSikSayi << " kez)" << endl;
    cout << "Cümle sayısı         : " << analiz.cumleSayisi << endl;
    cout << "Ortalama kelime uzunluğu: " << fixed << setprecision(2) << analiz.ortalamaUzunluk << endl;

    string aranan;
    cout << endl << "Aranacak kelime: ";
    getline(cin, aranan);

    t0 = chrono::steady_clock::now();
    int eslesme = kelimeAra(metin, aranan);
    t1 = chrono::steady_clock::now();
    double aramaSure = mikrosaniye(t0, t1);
    cout << "\"" << aranan << "\" kelimesi " << eslesme << " kez geçiyor." << endl;

    int degisen = 0;
    double degistirmeSure = 0;
    string yeniKelime;
    bool degistirildi = false;

    if (eslesme > 0) {
        string cevap;
        cout << "Bu kelimeler değiştirilsin mi? (e/h): ";
        getline(cin, cevap);
        if (cevap == "e" || cevap == "E" || cevap == "evet" || cevap == "Evet") {
            cout << "Yeni kelime: ";
            getline(cin, yeniKelime);

            t0 = chrono::steady_clock::now();
            string yeniMetin = kelimeDegistir(metin, aranan, yeniKelime, degisen);
            t1 = chrono::steady_clock::now();
            degistirmeSure = mikrosaniye(t0, t1);

            ofstream cikis(dosyaAdi, ios::binary);
            if (!cikis) {
                cout << "Hata: \"" << dosyaAdi << "\" dosyasına yazılamadı." << endl;
                return 1;
            }
            cikis << yeniMetin;
            degistirildi = true;
            cout << degisen << " kelime değiştirildi ve dosya güncellendi." << endl;
        }
    }

    ofstream rapor("operation_report.txt");
    if (!rapor) {
        cout << "Hata: operation_report.txt yazılamadı." << endl;
        return 1;
    }
    rapor << fixed << setprecision(3);
    rapor << "METİN ANALİZİ RAPORU" << endl;
    rapor << "====================" << endl;
    rapor << "Dosya: " << dosyaAdi << endl << endl;
    rapor << "Toplam kelime sayısı     : " << analiz.kelimeSayisi << endl;
    rapor << "En sık kullanılan kelime : " << analiz.enSikKelime << " (" << analiz.enSikSayi << " kez)" << endl;
    rapor << "Cümle sayısı             : " << analiz.cumleSayisi << endl;
    rapor << "Ortalama kelime uzunluğu : " << setprecision(2) << analiz.ortalamaUzunluk << setprecision(3) << endl << endl;
    rapor << "Aranan kelime            : " << aranan << endl;
    rapor << "Eşleşme sayısı           : " << eslesme << endl;
    if (degistirildi) {
        rapor << "Yeni kelime              : " << yeniKelime << endl;
        rapor << "Değiştirilen kelime sayısı: " << degisen << endl;
    } else {
        rapor << "Değiştirme               : yapılmadı" << endl;
    }
    rapor << endl << "Süreler" << endl;
    rapor << "  Analiz     : " << analizSure << " µs" << endl;
    rapor << "  Arama      : " << aramaSure << " µs" << endl;
    if (degistirildi) rapor << "  Değiştirme : " << degistirmeSure << " µs" << endl;

    cout << endl << "Rapor \"operation_report.txt\" dosyasına kaydedildi." << endl;
    return 0;
}
