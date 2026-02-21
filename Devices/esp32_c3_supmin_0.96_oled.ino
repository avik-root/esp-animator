#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------------- OLED CONFIG ----------------
#define SCREEN_I2C_ADDR 0x3C
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_RST_PIN   -1

#define SDA_PIN 6
#define SCL_PIN 7

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RST_PIN);

// ---------------- FRAME CONFIG ----------------
#define FRAME_WIDTH   64
#define FRAME_HEIGHT  64
#define FRAME_DELAY   42   // ms between frames

// Example bitmap frame (64x64 = 512 bytes)
const uint8_t PROGMEM frames[][512] = {
    // Frame 1: Simple pattern (replace with actual bitmap data)
    {
        0xFF, 0x00, 0xFF, 0x00, // Row 1
        0x00, 0xFF, 0x00, 0xFF, // Row 2
        // ... (add more rows to fill the frame)
    },
    // Frame 2: Another pattern (replace with actual bitmap data)
    {
        0xAA, 0x55, 0xAA, 0x55, // Row 1
        0x55, 0xAA, 0x55, 0xAA, // Row 2
        // ... (add more rows to fill the frame)
    },
};

#define FRAME_COUNT (sizeof(frames) / sizeof(frames[0]))

int frameIndex = 0;

void setup() {
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_I2C_ADDR)) {
    while (true); // OLED init failed
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  display.clearDisplay();

  display.drawBitmap(
    32,                     // x (centered)
    0,                      // y
    frames[frameIndex],     // bitmap data
    FRAME_WIDTH,
    FRAME_HEIGHT,
    SSD1306_WHITE
  );

  display.display();

  frameIndex = (frameIndex + 1) % FRAME_COUNT;
  delay(FRAME_DELAY);
}