#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <iomanip>

using namespace std;

typedef vector<string> Metin;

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

const string TR_KUCUK = "abcçdefgğhıijklmnoöprsştuüvyzqwxâîû";
const string TR_BUYUK = "ABCÇDEFGĞHIİJKLMNOÖPRSŞTUÜVYZQWXÂÎÛ";
const Metin KUCUK = karakterlereAyir(TR_KUCUK);
const Metin BUYUK = karakterlereAyir(TR_BUYUK);
const string KISALTMALAR[] = {"dr", "prof", "doç", "yrd", "av", "sn", "vb", "vs", "bkz", "no", "st"};

string kucukHarf(const string& ch) {
    for (size_t i = 0; i < BUYUK.size(); i++) {
        if (ch == BUYUK[i]) return KUCUK[i];
    }
    return ch;
}

bool harfMi(const string& ch) {
    if (ch.size() == 1) {
        unsigned char c = ch[0];
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }
    for (size_t i = 0; i < KUCUK.size(); i++) {
        if (ch == KUCUK[i] || ch == BUYUK[i]) return true;
    }
    return false;
}

bool kesmeMi(const string& ch) {
    return ch == "'" || ch == "’";
}

bool rakamMi(const string& ch) {
    return ch.size() == 1 && ch[0] >= '0' && ch[0] <= '9';
}

bool boslukMu(const string& ch) {
    return ch == " " || ch == "\n" || ch == "\t" || ch == "\r";
}

string kucukYap(const string& kelime) {
    string s;
    for (const string& c : karakterlereAyir(kelime)) s += kucukHarf(c);
    return s;
}

bool kelimeParcasi(const Metin& m, size_t i) {
    if (harfMi(m[i])) return true;
    if ((m[i] == "." || m[i] == ",") && i > 0 && i + 1 < m.size() && rakamMi(m[i - 1]) && rakamMi(m[i + 1])) return true;
    return kesmeMi(m[i]) && i > 0 && i + 1 < m.size() && harfMi(m[i - 1]) && harfMi(m[i + 1]);
}

string kokunuAl(const string& kelime) {
    Metin m = karakterlereAyir(kelime);
    string kok;
    for (const string& c : m) {
        if (kesmeMi(c)) break;
        kok += c;
    }
    return kok;
}

vector<string> kelimeleriBul(const string& metin) {
    vector<string> kelimeler;
    Metin m = karakterlereAyir(metin);
    string gecerli;
    for (size_t i = 0; i < m.size(); i++) {
        if (kelimeParcasi(m, i)) {
            gecerli += m[i];
        } else if (!gecerli.empty()) {
            kelimeler.push_back(gecerli);
            gecerli.clear();
        }
    }
    if (!gecerli.empty()) kelimeler.push_back(gecerli);
    return kelimeler;
}

bool kisaltmaMi(const string& kelime) {
    string k = kucukYap(kelime);
    for (const string& x : KISALTMALAR) {
        if (k == x) return true;
    }
    return false;
}

int cumleSayisi(const string& metin) {
    Metin m = karakterlereAyir(metin);
    int sayi = 0;
    bool kelimeVar = false;
    string sonKelime;
    for (size_t i = 0; i < m.size(); i++) {
        string c = m[i];
        if (c == "." || c == "!" || c == "?" || c == "…") {
            bool sonda = (i + 1 == m.size()) || boslukMu(m[i + 1]) || m[i + 1] == "\"" || m[i + 1] == ")";
            if (!sonda) continue;
            if (c == "." && kisaltmaMi(sonKelime)) continue;
            if (kelimeVar) sayi++;
            kelimeVar = false;
        } else if (kelimeParcasi(m, i)) {
            if (i == 0 || !kelimeParcasi(m, i - 1)) sonKelime = "";
            sonKelime += c;
            kelimeVar = true;
        }
    }
    if (kelimeVar) sayi++;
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

int kelimeAra(const string& metin, const string& aranan) {
    string hedef = kucukYap(aranan);
    int sayi = 0;
    for (const string& k : kelimeleriBul(metin)) {
        if (kucukYap(kokunuAl(k)) == hedef) sayi++;
    }
    return sayi;
}

string kelimeDegistir(const string& metin, const string& eski, const string& yeni, int& degisen) {
    string hedef = kucukYap(eski);
    string sonuc;
    string gecerli;
    degisen = 0;

    auto bitir = [&]() {
        if (gecerli.empty()) return;
        string kok = kokunuAl(gecerli);
        if (kucukYap(kok) == hedef) {
            sonuc += yeni + gecerli.substr(kok.size());
            degisen++;
        } else {
            sonuc += gecerli;
        }
        gecerli.clear();
    };

    Metin m = karakterlereAyir(metin);
    for (size_t i = 0; i < m.size(); i++) {
        if (kelimeParcasi(m, i)) {
            gecerli += m[i];
        } else {
            bitir();
            sonuc += m[i];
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
        cout << "Metin dosyasının adı (.txt), metni kendin yazacaksan boş bırak: ";
        getline(cin, dosyaAdi);
    }

    string metin;
    if (dosyaAdi.empty()) {
        cout << "Metni yaz, bitirmek için boş satır bırak:" << endl;
        string satir;
        while (getline(cin, satir) && !satir.empty()) {
            metin += satir + "\n";
        }
    } else if (!dosyaOku(dosyaAdi, metin)) {
        cout << "Hata: \"" << dosyaAdi << "\" dosyası açılamadı." << endl;
        return 1;
    }

    auto t0 = chrono::steady_clock::now();
    Analiz analiz = analizEt(metin);
    auto t1 = chrono::steady_clock::now();
    double analizSure = mikrosaniye(t0, t1);

    cout << endl << "--- Metin Analizi ---" << endl;
    cout << "Toplam kelime sayısı : " << analiz.kelimeSayisi << endl;
    if (analiz.kelimeSayisi > 0) {
        cout << "En sık kelime        : " << analiz.enSikKelime << " (" << analiz.enSikSayi << " kez)" << endl;
    }
    cout << "Cümle sayısı         : " << analiz.cumleSayisi << endl;
    cout << "Ortalama kelime uzunluğu: " << fixed << setprecision(2) << analiz.ortalamaUzunluk << endl;

    string aranan;
    int eslesme = 0;
    double aramaSure = 0;
    bool arandi = false;

    if (analiz.kelimeSayisi == 0) {
        cout << "Metinde kelime yok, arama yapılmadı." << endl;
    } else {
        cout << endl << "Aranacak kelime: ";
        getline(cin, aranan);

        t0 = chrono::steady_clock::now();
        eslesme = kelimeAra(metin, aranan);
        t1 = chrono::steady_clock::now();
        aramaSure = mikrosaniye(t0, t1);
        arandi = true;
        cout << "\"" << aranan << "\" kelimesi " << eslesme << " kez geçiyor." << endl;
    }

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

            ofstream cikis("guncel_metin.txt", ios::binary);
            if (!cikis) {
                cout << "Hata: guncel_metin.txt dosyasına yazılamadı." << endl;
                return 1;
            }
            cikis << yeniMetin;
            degistirildi = true;
            cout << degisen << " kelime değiştirildi, yeni metin guncel_metin.txt dosyasına kaydedildi." << endl;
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
    if (dosyaAdi.empty()) rapor << "Kaynak: kullanıcının yazdığı metin" << endl << endl;
    else rapor << "Dosya: " << dosyaAdi << endl << endl;
    rapor << "Toplam kelime sayısı     : " << analiz.kelimeSayisi << endl;
    if (analiz.kelimeSayisi > 0) {
        rapor << "En sık kullanılan kelime : " << analiz.enSikKelime << " (" << analiz.enSikSayi << " kez)" << endl;
    }
    rapor << "Cümle sayısı             : " << analiz.cumleSayisi << endl;
    rapor << "Ortalama kelime uzunluğu : " << setprecision(2) << analiz.ortalamaUzunluk << setprecision(3) << endl << endl;
    if (arandi) {
        rapor << "Aranan kelime            : " << aranan << endl;
        rapor << "Eşleşme sayısı           : " << eslesme << endl;
    }
    if (degistirildi) {
        rapor << "Yeni kelime              : " << yeniKelime << endl;
        rapor << "Değiştirilen kelime sayısı: " << degisen << endl;
    } else {
        rapor << "Değiştirme               : yapılmadı" << endl;
    }
    rapor << endl << "Süreler" << endl;
    rapor << "  Analiz     : " << analizSure << " µs" << endl;
    if (arandi) rapor << "  Arama      : " << aramaSure << " µs" << endl;
    if (degistirildi) rapor << "  Değiştirme : " << degistirmeSure << " µs" << endl;

    cout << endl << "Rapor \"operation_report.txt\" dosyasına kaydedildi." << endl;
    return 0;
}
