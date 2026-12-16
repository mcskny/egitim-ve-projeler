// STM32 NUCLEO-C031C6: potansiyometre ile servo açı kontrolü,
// açının I2C LCD'de gösterilmesi ve açılışta UART mesajı.

#include <Wire.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

const uint8_t POT_PIN   = A0;   // potansiyometre SIG
const uint8_t SERVO_PIN = D9;   // servo PWM
const uint8_t LCD_SDA   = D2;   // LCD SDA (PA10, I2C1_SDA)
const uint8_t LCD_SCL   = D8;   // LCD SCL (PA9,  I2C1_SCL)

LiquidCrystal_I2C lcd(0x27, 16, 2);   // Wokwi LCD1602 varsayılan adresi
Servo servo;

int sonAci = -1;   // LCD'yi yalnız açı değişince yenilemek için

void setup() {
  // UART: 9600 baud, 8N1 (Serial'in varsayılan çerçevesi 8N1)
  Serial.begin(9600);
  Serial.println("Program basladi");   // yalnız bir kez gönderilir

  Wire.setSDA(LCD_SDA);
  Wire.setSCL(LCD_SCL);
  Wire.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Servo Kontrol");

  servo.attach(SERVO_PIN);
  analogReadResolution(12);            // ADC: 0-4095
}

void loop() {
  int adc = analogRead(POT_PIN);
  int aci = map(adc, 0, 4095, 0, 180); // ADC değerini 0-180 dereceye çevir

  servo.write(aci);

  if (aci != sonAci) {
    sonAci = aci;
    lcd.setCursor(0, 1);
    lcd.print("Aci: ");
    lcd.print(aci);
    lcd.print((char)223);              // derece işareti
    lcd.print("    ");                 // eski basamakları sil
  }

  delay(20);
}
