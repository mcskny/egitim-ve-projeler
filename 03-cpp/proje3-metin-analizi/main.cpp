// Proje 3 - Metin Analizi, Kelime Arama ve Değiştirme

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <chrono>

using namespace std;

// Harf veya rakam mı? 128 ve üstü baytlar UTF-8 Türkçe karakterlerin (ç, ğ, ı, ö, ş, ü...) parçasıdır.
bool kelimeKarakteriMi(char c) {
    unsigned char u = c;
    return (u >= 'a' && u <= 'z') || (u >= 'A' && u <= 'Z') || (u >= '0' && u <= '9') || u >= 128;
}

// Kelimeyi küçük harfe çevirir (Türkçe büyük harfler dahil: I -> ı, İ -> i).
string kucukHarfeCevir(const string& kelime) {
    string sonuc;
    for (size_t i = 0; i < kelime.size(); i++) {
        char c = kelime[i];
        string ikiBayt = kelime.substr(i, 2);

        if (c == 'I') {
            sonuc += "ı";
        } else if (c >= 'A' && c <= 'Z') {
            sonuc += char(c - 'A' + 'a');
        } else if (ikiBayt == "Ç") { sonuc += "ç"; i++; }
        else if (ikiBayt == "Ğ") { sonuc += "ğ"; i++; }
        else if (ikiBayt == "İ") { sonuc += "i"; i++; }
        else if (ikiBayt == "Ö") { sonuc += "ö"; i++; }
        else if (ikiBayt == "Ş") { sonuc += "ş"; i++; }
        else if (ikiBayt == "Ü") { sonuc += "ü"; i++; }
        else {
            sonuc += c;
        }
    }
    return sonuc;
}

// Kelimedeki harf sayısı. UTF-8'de Türkçe harfler 2 bayt olduğu için baytlar değil harfler sayılır.
int harfSayisi(const string& kelime) {
    int sayac = 0;
    for (char c : kelime) {
        unsigned char u = c;
        if ((u & 0xC0) != 0x80) {   // devam baytları (10xxxxxx) sayılmaz
            sayac++;
        }
    }
    return sayac;
}

// Metni kelimelere ayırır.
vector<string> kelimeleriAyir(const string& metin) {
    vector<string> kelimeler;
    string kelime;
    for (char c : metin) {
        if (kelimeKarakteriMi(c)) {
            kelime += c;
        } else if (kelime != "") {
            kelimeler.push_back(kelime);
            kelime = "";
        }
    }
    if (kelime != "") {
        kelimeler.push_back(kelime);
    }
    return kelimeler;
}

// Cümle sayısı: . ! ? ile biten her grup bir cümledir ("..." veya "?!" tek sayılır).
// Metin noktalama olmadan bitiyorsa son kısım da bir cümle sayılır.
int cumleSayisi(const string& metin) {
    int sayac = 0;
    bool cumleIcinde = false;
    for (size_t i = 0; i < metin.size(); i++) {
        char c = metin[i];
        if (c == '.' || c == '!' || c == '?') {
            if (cumleIcinde) {
                sayac++;
                cumleIcinde = false;
            }
        } else if (kelimeKarakteriMi(c)) {
            cumleIcinde = true;
        }
    }
    if (cumleIcinde) {
        sayac++;
    }
    return sayac;
}

// Aranan kelimenin metinde kaç kez geçtiğini sayar (büyük/küçük harf fark etmez, tam kelime eşleşmesi).
int kelimeAra(const vector<string>& kelimeler, const string& aranan) {
    string arananKucuk = kucukHarfeCevir(aranan);
    int sayac = 0;
    for (const string& k : kelimeler) {
        if (kucukHarfeCevir(k) == arananKucuk) {
            sayac++;
        }
    }
    return sayac;
}

// Aranan kelimeyi yeni kelimeyle değiştirir; boşluk ve noktalama aynen kalır.
string kelimeDegistir(const string& metin, const string& aranan, const string& yeni, int& degisenSayisi) {
    string arananKucuk = kucukHarfeCevir(aranan);
    string sonuc;
    string kelime;
    degisenSayisi = 0;

    for (size_t i = 0; i <= metin.size(); i++) {
        if (i < metin.size() && kelimeKarakteriMi(metin[i])) {
            kelime += metin[i];
            continue;
        }
        if (kelime != "") {
            if (kucukHarfeCevir(kelime) == arananKucuk) {
                sonuc += yeni;
                degisenSayisi++;
            } else {
                sonuc += kelime;
            }
            kelime = "";
        }
        if (i < metin.size()) {
            sonuc += metin[i];
        }
    }
    return sonuc;
}

double sureHesapla(chrono::steady_clock::time_point baslangic, chrono::steady_clock::time_point bitis) {
    return chrono::duration<double, micro>(bitis - baslangic).count();
}

int main() {
    string metin;
    string kaynak;
    string secim;

    // 1) Metnin alınması
    cout << "Metin kaynağını seçin:" << endl;
    cout << "1. Metni kendim yazacağım" << endl;
    cout << "2. .txt dosyasından okunsun" << endl;
    cout << "Seçim: ";
    getline(cin, secim);

    if (secim == "1") {
        cout << "Metni yazın (bitirmek için boş satır bırakın):" << endl;
        string satir;
        while (getline(cin, satir) && satir != "") {
            metin += satir + "\n";
        }
        kaynak = "Kullanıcı girişi";
    } else if (secim == "2") {
        cout << "Dosya adı: ";
        getline(cin, kaynak);
        ifstream dosya(kaynak);
        if (!dosya) {
            cout << "Hata: \"" << kaynak << "\" dosyası açılamadı." << endl;
            return 1;
        }
        string satir;
        while (getline(dosya, satir)) {
            metin += satir + "\n";
        }
    } else {
        cout << "Hata: Geçersiz seçim." << endl;
        return 1;
    }

    // 2) Metin analizi
    auto baslangic = chrono::steady_clock::now();

    vector<string> kelimeler = kelimeleriAyir(metin);
    int toplamKelime = kelimeler.size();
    int cumle = cumleSayisi(metin);

    int toplamHarf = 0;
    map<string, int> tekrarlar;
    string enSikKelime;
    int enSikSayi = 0;
    for (const string& k : kelimeler) {
        toplamHarf += harfSayisi(k);
        string kucuk = kucukHarfeCevir(k);
        tekrarlar[kucuk]++;
        if (tekrarlar[kucuk] > enSikSayi) {
            enSikSayi = tekrarlar[kucuk];
            enSikKelime = kucuk;
        }
    }
    double ortalamaUzunluk = 0;
    if (toplamKelime > 0) {
        ortalamaUzunluk = double(toplamHarf) / toplamKelime;
    }

    auto bitis = chrono::steady_clock::now();
    double analizSure = sureHesapla(baslangic, bitis);

    if (toplamKelime == 0) {
        cout << "Hata: Metinde hiç kelime yok." << endl;
        return 1;
    }

    cout << endl << "--- Metin Analizi ---" << endl;
    cout << "Toplam kelime sayısı     : " << toplamKelime << endl;
    cout << "En sık kullanılan kelime : " << enSikKelime << " (" << enSikSayi << " kez)" << endl;
    cout << "Cümle sayısı             : " << cumle << endl;
    cout << "Ortalama kelime uzunluğu : " << ortalamaUzunluk << " harf" << endl;
    cout << "Analiz süresi            : " << analizSure << " µs" << endl;

    // 3) Kelime arama
    string aranan;
    cout << endl << "Aranacak kelime: ";
    getline(cin, aranan);

    if (kelimeleriAyir(aranan).size() != 1) {
        cout << "Hata: Tek bir kelime girmelisiniz." << endl;
        return 1;
    }
    aranan = kelimeleriAyir(aranan)[0];

    baslangic = chrono::steady_clock::now();
    int eslesme = kelimeAra(kelimeler, aranan);
    bitis = chrono::steady_clock::now();
    double aramaSure = sureHesapla(baslangic, bitis);

    cout << "\"" << aranan << "\" metinde " << eslesme << " kez geçiyor. (" << aramaSure << " µs)" << endl;

    // 4) Kelime değiştirme
    string yeniKelime = "-";
    int degisenSayisi = 0;
    double degistirmeSure = 0;
    string guncelDosya = "-";

    if (eslesme > 0) {
        string onay;
        cout << "Bu kelimeyi değiştirmek ister misiniz? (e/h): ";
        getline(cin, onay);

        if (onay == "e" || onay == "E") {
            cout << "Yeni kelime: ";
            getline(cin, yeniKelime);

            baslangic = chrono::steady_clock::now();
            string yeniMetin = kelimeDegistir(metin, aranan, yeniKelime, degisenSayisi);
            bitis = chrono::steady_clock::now();
            degistirmeSure = sureHesapla(baslangic, bitis);

            guncelDosya = "guncel_metin.txt";
            ofstream cikis(guncelDosya);
            if (!cikis) {
                cout << "Hata: \"" << guncelDosya << "\" dosyasına yazılamadı." << endl;
                return 1;
            }
            cikis << yeniMetin;

            cout << degisenSayisi << " kelime değiştirildi. (" << degistirmeSure << " µs)" << endl;
            cout << "Güncel metin \"" << guncelDosya << "\" dosyasına kaydedildi." << endl;
        }
    }

    // 5) Rapor oluşturma
    ofstream rapor("operation_report.txt");
    if (!rapor) {
        cout << "Hata: operation_report.txt dosyasına yazılamadı." << endl;
        return 1;
    }

    rapor << "=== METİN ANALİZİ RAPORU ===" << endl;
    rapor << "Kaynak                     : " << kaynak << endl;
    rapor << endl;
    rapor << "--- Analiz Sonuçları ---" << endl;
    rapor << "Toplam kelime sayısı       : " << toplamKelime << endl;
    rapor << "En sık kullanılan kelime   : " << enSikKelime << " (" << enSikSayi << " kez)" << endl;
    rapor << "Cümle sayısı               : " << cumle << endl;
    rapor << "Ortalama kelime uzunluğu   : " << ortalamaUzunluk << " harf" << endl;
    rapor << endl;
    rapor << "--- Arama ve Değiştirme ---" << endl;
    rapor << "Aranan kelime              : " << aranan << endl;
    rapor << "Eşleşme sayısı             : " << eslesme << endl;
    rapor << "Yeni kelime                : " << yeniKelime << endl;
    rapor << "Değiştirilen kelime sayısı : " << degisenSayisi << endl;
    rapor << "Güncel metin dosyası       : " << guncelDosya << endl;
    rapor << endl;
    rapor << "--- İşlem Süreleri (mikrosaniye) ---" << endl;
    rapor << "Metin analizi              : " << analizSure << endl;
    rapor << "Kelime arama               : " << aramaSure << endl;
    rapor << "Kelime değiştirme          : " << degistirmeSure << endl;

    cout << endl << "Rapor \"operation_report.txt\" dosyasına kaydedildi." << endl;
    return 0;
}
