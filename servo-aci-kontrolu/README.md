# STM32 ile Servo Motor Açı Kontrolü ve UART Analizi

Wokwi simülasyonu, STM32 NUCLEO-C031C6 (Arduino çekirdeği).
Potansiyometre ADC ile okunur (0–4095), 0–180°'ye çevrilir ve servoya yazılır. Açı I²C LCD'de gösterilir.
Program başlarken UART'tan bir kez "Program basladi" gönderilir (9600 baud, 8N1).

| Bileşen | Bağlantı |
|---|---|
| Potansiyometre SIG | A0 |
| Servo PWM | D9 |
| LCD 2004 I²C SDA / SCL (0x27) | D2 / D8 |
| Logic Analyzer D0 | PA2 (USART2 TX) |
| VCC / GND | 5V / GND (breadboard) |

Wokwi dosyaları `sketch/` klasöründe (`sketch.ino`, `diagram.json`, `libraries.txt`). Proje: https://wokwi.com/projects/483572909275354113

Logic Analyzer kaydı (`analiz/wokwi-logic.vcd`) `analiz/uart_grafik.py` ile çözülür ve grafiğe dökülür. Çözülen mesaj: `Program basladi\r\n`, 9600 baud, 1 bit ≈ 104,2 µs.

    cd analiz
    python3 uart_grafik.py wokwi-logic.vcd
