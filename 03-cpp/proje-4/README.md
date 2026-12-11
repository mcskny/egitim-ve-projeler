# Proje 4 - Türkçe Karakter Destekli Atbash Şifreleme

Metin dosyasını Atbash ile şifreler, şifreli dosyayı tekrar çözer. 29 harfli Türk alfabesi kullanıldı (a<->z, b<->y, ... ç, ğ, ı, ö, ş, ü dahil). Büyük/küçük harf korunur, boşluk, noktalama ve rakamlar aynen kalır. Alfabede olmayan q, w, x değişmez.

Süreler ve dosya adları `atbash_report.txt` dosyasına yazılır. Çözülen metin ilk metinle aynı mı diye de kontrol edilir.

Derleme:

    g++ -std=c++17 main.cpp -o proje4

Çalıştırma:

    ./proje4 ornekler/ornek_metin.txt

Çıktılar: `sifreli_metin.txt`, `cozulmus_metin.txt`, `atbash_report.txt`. Örnekleri `ornekler` klasörüne koydum.
