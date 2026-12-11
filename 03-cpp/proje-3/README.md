# Proje 3 - Metin Analizi, Kelime Arama ve Değiştirme

Bir txt dosyasındaki metin için toplam kelime sayısı, en sık kelime, cümle sayısı ve ortalama kelime uzunluğunu bulur. Sonra kullanıcıdan bir kelime alıp kaç kez geçtiğini söyler, istenirse başka kelimeyle değiştirip dosyayı günceller. Sonuçlar ve süreler `operation_report.txt` dosyasına yazılır.

Kurallar:
- Kelime: harf veya rakamlardan oluşan dizi (Türkçe harfler dahil). Boşluk ve noktalama kelimeyi ayırır.
- Cümle: `.` `!` `?` ile biten kısım. Noktasız biten son kısım da cümle sayılır.
- Arama ve değiştirmede büyük/küçük harf fark etmez, kelimenin tamamı eşleşmelidir (kedi aranırken kediyi sayılmaz).

Derleme:

    g++ -std=c++17 main.cpp -o proje3

Çalıştırma:

    ./proje3 ornekler/ornek_metin.txt

`ornekler` klasöründe örnek metin, değiştirme sonrası hali ve rapor var (kedi -> Pisi).
