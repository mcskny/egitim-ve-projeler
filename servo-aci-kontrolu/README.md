# STM32 ile Servo Motor Açı Kontrolü ve UART Analizi

Wokwi simülasyonu, STM32 NUCLEO-C031C6 (Arduino çekirdeği).
Potansiyometre ADC ile okunur (0–4095), 0–180°'ye çevrilir ve servoya yazılır. Açı I²C LCD'de gösterilir.
Program başlarken UART'tan bir kez "Program basladi" gönderilir (9600 baud, 8N1).

| Bileşen | Bağlantı |
|---|---|
| Potansiyometre SIG | A0 |
| Servo PWM | D9 |
| LCD SDA / SCL (0x27) | D2 / D8 |
| Logic Analyzer D0 | UART TX |
| VCC / GND | 5V / GND (breadboard) |

Kütüphane: LiquidCrystal I2C (`libraries.txt`). Servo kütüphanesi STM32 çekirdeğinde hazır.

Logic Analyzer kaydı `analiz/uart_grafik.py` ile çözülür ve grafiğe dökülür:

    cd analiz
    python3 uart_grafik.py wokwi-logic.vcd
