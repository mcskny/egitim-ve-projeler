# Proje 1 - Kümelerle Temel İşlemler

JSON dosyasındaki A ve B listelerini kümeye çevirip birleşim, kesişim ve fark (A-B, B-A) işlemlerini yapar. Her işlemin süresini mikrosaniye olarak ölçüp sonuçla beraber yeni bir JSON dosyasına yazar.

JSON okumak için nlohmann/json kullandım (`nlohmann/json.hpp`).

Derleme:

    g++ -std=c++17 main.cpp -o proje1

Çalıştırma:

    ./proje1 ornekler/girdi.json ornekler/cikti.json

Dosya adlarını vermezsem program soruyor.
