#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// 0.96" I2C OLED Ekran Ayarları (128x64)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Buton Pini (D15 / GPIO 15 - Diğer bacak GND'ye bağlı)
const int BTN_PIN = 15;

// Sayfa Kontrolü
int currentPage = 0;
const int totalPages = 3;

bool lastBtnState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 ekran bulunamadi!"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  drawPage(currentPage);
}

void loop() {
  bool currentBtnState = digitalRead(BTN_PIN);

  if (lastBtnState == HIGH && currentBtnState == LOW) {
    if (millis() - lastDebounceTime > debounceDelay) {
      currentPage = (currentPage + 1) % totalPages;
      drawPage(currentPage);
      lastDebounceTime = millis();
    }
  }

  lastBtnState = currentBtnState;
}

// Metni yatayda otomatik ortalayan yardımcı fonksiyon
void printCentered(String text, int y, int textSize) {
  display.setTextSize(textSize);
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  int x = (SCREEN_WIDTH - w) / 2;
  if (x < 0) x = 0;
  display.setCursor(x, y);
  display.print(text);
}

void drawPage(int page) {
  display.clearDisplay();

  // Üst Bilgi Çubuğu
  display.setTextSize(1);
  display.setCursor(2, 2);
  display.print("FIKO v1.0");
  display.setCursor(106, 2);
  display.print(page + 1);
  display.print("/");
  display.print(totalPages);
  display.drawLine(0, 12, 128, 12, SSD1306_WHITE);

  switch (page) {
    case 0: // 1. Sayfa (Tam sığan, ortalı küçük yazı)
      printCentered("Merhaba", 26, 1);
      printCentered("Turgay Hocam", 42, 1);
      break;

    case 1: // 2. Sayfa
      printCentered("Ben ilk prototip", 24, 1);
      printCentered("FIKO", 40, 2);
      break;

    case 2: // 3. Sayfa
      printCentered("3. Sayfa", 26, 1);
      printCentered("Devre hazir.", 42, 1);
      break;
  }

  display.display();
}
 
