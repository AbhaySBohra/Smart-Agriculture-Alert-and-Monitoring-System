#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Set LCD address (0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // Initialize I2C (SDA = 21, SCL = 22)
  Wire.begin(21, 22);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // // Display text
  // lcd.setCursor(0, 0);
  // lcd.print("Yeah Buddy!");

  // lcd.setCursor(0, 1);
  // lcd.print("Light Weight!");
}

void loop() {
  // Nothing needed here
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Mahatma Gandhi was a key leader in India’s freedom struggle. He promoted non-violence and truth as powerful tools against injustice. His movements united millions against British rule. Gandhi’s simple lifestyle and strong moral values inspired people worldwide. He remains a symbol of peace, sacrifice, and ethical leadership in history.");

  for (int i = 0; i < 16; i++) {
    lcd.scrollDisplayLeft();
    delay(3000);
  }
} 