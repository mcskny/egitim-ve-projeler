# Metin Analizi, Kelime Arama ve Değiştirme

Kelime: harf veya rakam dizisi. Ali'nin, İstanbul'da gibi kesmeli kelimeler ve 2.5 gibi sayılar tek kelime sayılır.
Cümle: . ! ? ile biten kısım. Dr. Prof. vb. gibi kısaltmalar ve 3.14 gibi sayılar cümleyi bitirmez.
Aramada büyük/küçük harf fark etmez, Ali aranınca Ali'nin de bulunur.

    g++ -std=c++17 main.cpp -o metin
    ./metin ornekler/ornek_metin.txt

Dosya adı verilmezse program sorar, boş bırakılırsa metin elle yazılır.
Değiştirilen metin guncel_metin.txt dosyasına, rapor operation_report.txt dosyasına yazılır.
