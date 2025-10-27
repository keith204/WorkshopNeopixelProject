/*
  Potentiometer Control
  Workshop NeoPixel Project
  
  This sketch demonstrates interactive control using a potentiometer.
  Turn the pot to control the speed of rainbow animations.
  
  Hardware:
  - Arduino Uno
  - NeoPixel strip connected to pin 6
  - Potentiometer connected to pin A0
  - 5V power supply
  
  Created for educational workshops
*/

#include <Adafruit_NeoPixel.h>

// NeoPixel configuration
#define LED_PIN     8    // Data pin connected to NeoPixel strip
#define LED_COUNT   100  // Number of LEDs in your strip (300 pixels = 100 effective)
#define BRIGHTNESS  50   // Brightness (0-255)

// Potentiometer configuration
#define POT_PIN     A0   // Potentiometer connected to analog pin A0

// Create NeoPixel object
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("🎛️ Potentiometer Control Starting...");
  
  // Initialize NeoPixel strip
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();
  
  Serial.println("✅ NeoPixel strip ready!");
  Serial.println("🎛️ Turn potentiometer to control animation speed:");
  Serial.println("   - Slow: Turn left");
  Serial.println("   - Fast: Turn right");
  Serial.println("🌈 Rainbow chase will start...");
}

void loop() {
  // Read potentiometer value
  int potValue = analogRead(POT_PIN);
  
  // Convert pot value to delay time (0-500ms)
  int delayTime = map(potValue, 0, 1023, 500, 0);
  
  // Print speed info every 100 loops
  static int loopCount = 0;
  if (loopCount % 100 == 0) {
    Serial.print("🎛️ Pot value: ");
    Serial.print(potValue);
    Serial.print(" | Delay: ");
    Serial.print(delayTime);
    Serial.println("ms");
  }
  loopCount++;
  
  // Run rainbow chase with pot-controlled speed
  rainbowChase(delayTime);
}

// Rainbow chase effect with variable speed
void rainbowChase(int wait) {
  for(int j = 0; j < 256; j++) {
    for(int i = 0; i < strip.numPixels(); i++) {
      int hue = (i * 256 / strip.numPixels()) + j;
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue)));
    }
    strip.show();
    delay(wait);
  }
}
