# Proje 4 - Türkçe Karakter Destekli Atbash Metin Şifreleme (C++)

Bir metin dosyasını Atbash yöntemiyle şifreler, şifreli metni aynı yöntemle tekrar çözer ve
her işlemin süresini bir rapor dosyasına yazar.

## Derleme

```bash
make
```

`g++ -std=c++17` ile derlenir, ek kütüphane gerekmez.

## Çalıştırma

```bash
./atbash
```

Program şifrelenecek dosyanın adını sorar, örneğin `ornekler/ornek_metin.txt`.

## Çıktılar

| Dosya | İçerik |
|---|---|
| `sifreli_metin.txt` | Şifrelenmiş metin |
| `cozulmus_metin.txt` | Şifreli metnin çözülmüş hali |
| `atbash_report.txt` | İşlem türü, giriş/çıkış dosyaları, süreler ve doğrulama sonucu |

Repodaki çıktı dosyaları [ornekler/ornek_metin.txt](ornekler/ornek_metin.txt) ile üretilmiştir.
Çözülen metin orijinal metinle birebir aynıdır.

## Atbash eşlemesi

Türk alfabesindeki 29 harf, alfabenin tersindeki karşılığıyla yer değiştirir:

```
a b c ç d e f g ğ h ı i j k l m n o ö p r s ş t u ü v y z
z y v ü u t ş s r p ö o n m l k j i ı h ğ g f e d ç c b a
```

- Ortadaki `l` harfi kendisine karşılık gelir.
- Büyük harfler büyük, küçük harfler küçük kalır: `İ` → `O`, `I` → `Ö`.
- Boşluk, rakam, noktalama ve Türk alfabesinde olmayan harfler (`q`, `w`, `x`) değişmez.
- Atbash'te şifreleme ve çözme aynı işlemdir. Bir metne iki kez uygulanınca metin eski haline döner.

Örnek: `Merhaba Dünya!` → `Ktğpzyz Uçjbz!`

## Çalışma mantığı

1. **Dosyadan okuma:** `dosyaOku` dosyayı karakter karakter okur.
2. **Eşleme:** `kucukHarfler` ve `buyukHarfler` dizileri alfabeyi tutar. `harfiDonustur`,
   `i`. sıradaki harfi `28 - i`. sıradaki harfle değiştirir.
3. **Şifreleme:** `atbash` metni harf harf dolaşır. Türkçe harfler UTF-8'de 2 bayt olduğu için
   `karakterUzunlugu` ile her harfin kaç bayt olduğu bulunur ve harf bütün olarak alınır.
4. **Şifre çözme:** Aynı `atbash` fonksiyonu şifreli metne uygulanır.
5. **Süre ölçümü:** Şifreleme ve çözme ayrı ayrı `chrono::steady_clock` ile ölçülür.
6. **Raporlama:** İki işlemin bilgileri ve çözülen metnin orijinalle aynı olup olmadığı
   `atbash_report.txt` dosyasına yazılır.

## Hata durumları

| Durum | Mesaj |
|---|---|
| Dosya yok veya açılamıyor | `"x.txt" dosyası açılamadı.` |
| Dosya boş | `Dosya boş.` |
