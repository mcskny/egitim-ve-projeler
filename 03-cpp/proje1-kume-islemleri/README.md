# Proje 1 - Kümelerle Temel İşlemler (C++)

Bir JSON dosyasındaki iki sayı listesini kümeye çevirir; birleşim, kesişim, A − B ve B − A
işlemlerini yapar. Her işlemin süresini ayrı ölçer ve sonuçları yeni bir JSON dosyasına yazar.

## Derleme

```bash
make
```

`g++ -std=c++17` ile derlenir. JSON için `../third_party/nlohmann/json.hpp` kullanılır.

## Çalıştırma

Dosya adları komut satırından verilebilir:

```bash
./kume_islemleri ornekler/girdi.json ornekler/cikti.json
```

Ya da program parametresiz çalıştırılıp dosya adları sorulduğunda girilir
(çıkış dosyası boş bırakılırsa `sonuc.json` kullanılır):

```bash
./kume_islemleri
```

## Girdi biçimi

```json
{
    "A": [1, 2, 3, 4, 5, 5, 8, 13],
    "B": [4, 5, 6, 7, 8, 9, 2]
}
```

- Listelerde yalnızca tam sayılar olmalıdır.
- Tekrar eden elemanlar kümeye bir kez alınır (örnekteki iki `5` gibi).

## Çıktı biçimi

Örnek çıktı: [ornekler/cikti.json](ornekler/cikti.json)

```json
{
    "girdi":    { "A": [...], "B": [...] },
    "islemler": {
        "birlesim": { "sonuc": [...], "sure_mikrosaniye": 1.67 },
        "kesisim":  { "sonuc": [...], "sure_mikrosaniye": 0.61 },
        "A_fark_B": { "sonuc": [...], "sure_mikrosaniye": 0.37 },
        "B_fark_A": { "sonuc": [...], "sure_mikrosaniye": 0.32 }
    }
}
```

## Çalışma mantığı

1. **Okuma:** Dosya `nlohmann::json` ile okunur. `listeyiOku` fonksiyonu `A` ve `B` listelerini
   `set<int>` kümelerine ekler. `set` aynı elemanı ikinci kez eklemez ve elemanları sıralı tutar.
2. **İşlemler:** Her işlem ayrı bir fonksiyondur ve `for` döngüsüyle yazılmıştır:
   - `birlesim(a, b)`: A'nın kopyasına B'nin elemanları eklenir.
   - `kesisim(a, b)`: A'daki her eleman için `b.count(x) == 1` ise sonuca eklenir.
   - `fark(a, b)`: A'daki her eleman için `b.count(x) == 0` ise sonuca eklenir.
     B − A için aynı fonksiyon `fark(b, a)` şeklinde çağrılır.
3. **Süre ölçümü:** Her işlemden önce ve sonra `chrono::steady_clock::now()` ile zaman alınır,
   `sureHesapla` aradaki farkı mikrosaniye olarak döndürür.
4. **Kaydetme:** Girdi kümeleri, sonuç kümeleri ve süreler çıkış dosyasına yazılır, sonuçlar
   ekrana da basılır.

## Hata durumları

| Durum | Mesaj |
|---|---|
| Dosya yok veya açılamıyor | `"x.json" dosyası açılamadı.` |
| Geçersiz JSON | `Dosya geçerli bir JSON değil.` |
| `A` veya `B` anahtarı eksik | `JSON dosyasında "B" anahtarı bulunamadı.` |
| Liste değil | `"A" bir liste (dizi) olmalıdır.` |
| Tam sayı olmayan eleman | `"A" listesinde tam sayı olmayan bir eleman var: 2.5` |

Hata olursa program 1 çıkış koduyla sonlanır.
