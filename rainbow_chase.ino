/*
  Rainbow Chase Effect
  Workshop NeoPixel Project
  
  This sketch creates a moving rainbow effect that chases around the strip.
  Great for learning about color theory and animation timing.
  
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
  Serial.println("🌈 Rainbow Chase Starting...");
  
  // Initialize NeoPixel strip
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();
  
  Serial.println("✅ NeoPixel strip ready!");
  Serial.println("🎨 Rainbow will chase around the strip...");
}

void loop() {
  // Rainbow chase effect
  rainbowChase(10);  // 10ms delay between steps
  
  // Reverse rainbow chase
  rainbowChaseReverse(10);
  
  // Faster rainbow chase
  rainbowChase(5);
  
  // Slower rainbow chase
  rainbowChase(20);
}

// Rainbow chase moving forward
void rainbowChase(int wait) {
  Serial.println("🌈 Rainbow chase forward!");
  
  for(long firstPixelHue = 0; firstPixelHue < 65536; firstPixelHue += 256) {
    for(int i = 0; i < strip.numPixels(); i++) {
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show();
    delay(wait);
  }
}

// Rainbow chase moving backward
void rainbowChaseReverse(int wait) {
  Serial.println("🌈 Rainbow chase backward!");
  
  for(long firstPixelHue = 65536; firstPixelHue > 0; firstPixelHue -= 256) {
    for(int i = 0; i < strip.numPixels(); i++) {
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show();
    delay(wait);
  }
}
