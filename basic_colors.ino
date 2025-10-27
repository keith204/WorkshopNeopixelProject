/*
  Basic NeoPixel Colors
  Workshop NeoPixel Project
  
  This sketch demonstrates basic color patterns on a NeoPixel strip.
  Perfect for beginners learning NeoPixel programming.
  
  Hardware:
  - Arduino Uno
  - NeoPixel strip connected to pin 6
  - 5V power supply
  
  Created for educational workshops
*/

#include <Adafruit_NeoPixel.h>

// NeoPixel configuration
#define LED_PIN     8    // Data pin connected to NeoPixel strip
#define LED_COUNT   100  // Number of LEDs in your strip (300 pixels = 100 effective)
#define BRIGHTNESS  50   // Brightness (0-255)

// Create NeoPixel object
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("🌈 Basic NeoPixel Colors Starting...");
  
  // Initialize NeoPixel strip
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();
  
  Serial.println("✅ NeoPixel strip ready!");
  Serial.println("🔴 Red → 🟡 Yellow → 🟢 Green → 🔵 Blue → 🟣 Purple → ⚪ White");
}

void loop() {
  // Cycle through basic colors
  colorWipe(strip.Color(255, 0, 0), 200);    // Red
  colorWipe(strip.Color(255, 255, 0), 200); // Yellow
  colorWipe(strip.Color(0, 255, 0), 200);   // Green
  colorWipe(strip.Color(0, 255, 255), 200);  // Cyan
  colorWipe(strip.Color(0, 0, 255), 200);    // Blue
  colorWipe(strip.Color(255, 0, 255), 200);  // Magenta
  colorWipe(strip.Color(255, 255, 255), 200); // White
  
  // Rainbow effect
  rainbow(20);
  
  // All off
  strip.clear();
  strip.show();
  delay(1000);
}

// Fill strip with a single color
void colorWipe(uint32_t color, int wait) {
  Serial.print("🎨 Color wipe: ");
  Serial.println(color);
  
  for(int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, color);
    strip.show();
    delay(wait);
  }
}

// Rainbow effect
void rainbow(int wait) {
  Serial.println("🌈 Rainbow effect!");
  
  for(long firstPixelHue = 0; firstPixelHue < 5*65536; firstPixelHue += 256) {
    for(int i = 0; i < strip.numPixels(); i++) {
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show();
    delay(wait);
  }
}
