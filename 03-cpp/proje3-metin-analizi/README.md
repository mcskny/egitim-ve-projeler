# Proje 3 - Metin Analizi, Kelime Arama ve Değiştirme (C++)

Kullanıcının yazdığı ya da seçtiği `.txt` dosyasındaki metni analiz eder, bir kelimeyi arar ve
kullanıcı onay verirse o kelimeyi başka bir kelimeyle değiştirir. Sonuçlar ve işlem süreleri
`operation_report.txt` dosyasına yazılır.

## Derleme

```bash
make
```

`g++ -std=c++17` ile derlenir, ek kütüphane gerekmez.

## Çalıştırma

```bash
./metin_analizi
```

Program sırayla şunları sorar:

1. Metin kaynağı: `1` metni elle yazmak (bitirmek için boş satır), `2` dosyadan okumak
2. Dosya adı (2 seçildiyse), örneğin `ornekler/ornek_metin.txt`
3. Aranacak kelime
4. Kelime metinde varsa değiştirilsin mi (`e`/`h`), evet ise yeni kelime

## Çıktılar

| Dosya | İçerik |
|---|---|
| `operation_report.txt` | Analiz sonuçları, aranan kelime, eşleşme sayısı, değiştirilen kelime sayısı ve işlem süreleri |
| `guncel_metin.txt` | Değiştirme yapıldıysa metnin yeni hali (asıl dosya değiştirilmez) |

Repodaki [operation_report.txt](operation_report.txt) ve [guncel_metin.txt](guncel_metin.txt),
[ornekler/ornek_metin.txt](ornekler/ornek_metin.txt) üzerinde "yazılım" kelimesi aranıp
"program" ile değiştirilerek üretilmiştir.

## Kelime ve cümle kuralları

- **Kelime:** Harf ve rakamlardan oluşan kesintisiz dizi. Boşluk, noktalama ve diğer işaretler
  kelimeleri ayırır. `"Kedi, kedi!"` → `Kedi`, `kedi`
- **Türkçe karakterler:** ç, ğ, ı, ö, ş, ü ve büyük halleri harf sayılır.
- **Büyük/küçük harf:** Arama, değiştirme ve en sık kelime hesabında fark etmez. Türkçe kurala
  uyulur: `I` → `ı`, `İ` → `i`. Bu yüzden `IZMIR` ile `izmir` aynı kelime sayılmaz, `İZMİR` sayılır.
- **Tam kelime eşleşmesi:** `kedi` aranınca `kediler` eşleşmez.
- **Cümle:** `.`, `!` veya `?` ile biten her bölüm bir cümledir. `...` ya da `?!` gibi art arda
  gelen işaretler tek cümle sayılır. Metin noktalama olmadan bitiyorsa son bölüm de bir cümledir.
- **Ortalama kelime uzunluğu:** Toplam harf sayısı / kelime sayısı. Türkçe harfler UTF-8'de
  2 bayt yer kapladığı için bayt değil harf sayılır.
- **En sık kelime:** Eşit sayıda geçen kelimeler varsa o sayıya ilk ulaşan seçilir.
- **Değiştirme:** Boşluk ve noktalama aynen korunur, eşleşen kelimenin yerine yeni kelime
  kullanıcının yazdığı şekliyle konur.

## Çalışma mantığı

1. **Metnin alınması:** Seçime göre metin klavyeden satır satır ya da dosyadan okunur.
2. **Analiz:** `kelimeleriAyir` metni kelimelere böler. `cumleSayisi` cümleleri sayar.
   Her kelime için `harfSayisi` toplanır, `map` ile kaç kez geçtiği tutulur.
3. **Arama:** `kelimeAra` her kelimeyi küçük harfe çevirip aranan kelimeyle karşılaştırır.
4. **Değiştirme:** `kelimeDegistir` metni karakter karakter dolaşır, kelimeleri toplar ve
   eşleşenlerin yerine yeni kelimeyi yazar. Sonuç `guncel_metin.txt` dosyasına kaydedilir.
5. **Süre ölçümü:** Analiz, arama ve değiştirme ayrı ayrı `chrono::steady_clock` ile ölçülür.
6. **Rapor:** Bütün sonuçlar ve süreler `operation_report.txt` dosyasına yazılır.

## Hata durumları

| Durum | Mesaj |
|---|---|
| Geçersiz kaynak seçimi | `Geçersiz seçim.` |
| Dosya yok veya açılamıyor | `"x.txt" dosyası açılamadı.` |
| Metinde hiç kelime yok | `Metinde hiç kelime yok.` |
| Aranan ifade tek kelime değil | `Tek bir kelime girmelisiniz.` |
