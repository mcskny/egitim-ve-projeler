#include <Wire.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

const uint8_t POT_PIN = A0;
const uint8_t SERVO_PIN = D9; 
const uint8_t LCD_SDA = D2; 
const uint8_t LCD_SCL = D8; 

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servo;

int sonAci = -1;

void setup() {
  Serial.begin(9600);
  Serial.println("Program basladi");

  Wire.setSDA(LCD_SDA);
  Wire.setSCL(LCD_SCL);
  Wire.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Servo Kontrol");

  servo.attach(SERVO_PIN);
  analogReadResolution(12);
}

void loop() {
  int adc = analogRead(POT_PIN);
  int aci = map(adc, 0, 4095, 0, 180);
  servo.write(aci);

  if (aci != sonAci) {
    sonAci = aci;
    lcd.setCursor(0,1);
    lcd.print("Aci : ");
    lcd.print(aci);
    lcd.print((char)223);
    lcd.print("   ");
  }

  delay(20);
}
