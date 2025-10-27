/*
  Breathing Effect
  Workshop NeoPixel Project
  
  This sketch creates a breathing/pulsing effect with smooth brightness changes.
  Perfect for learning about smooth animations and brightness control.
  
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
#define MAX_BRIGHTNESS  100   // Maximum brightness (0-255)

// Create NeoPixel object
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("💨 Breathing Effect Starting...");
  
  // Initialize NeoPixel strip
  strip.begin();
  strip.clear();
  strip.show();
  
  Serial.println("✅ NeoPixel strip ready!");
  Serial.println("💨 Breathing effect will pulse smoothly...");
}

void loop() {
  // Different breathing effects
  breathingEffect(strip.Color(255, 0, 0), 2000);    // Red breathing
  breathingEffect(strip.Color(0, 255, 0), 2000);    // Green breathing
  breathingEffect(strip.Color(0, 0, 255), 2000);    // Blue breathing
  breathingEffect(strip.Color(255, 255, 255), 2000); // White breathing
  
  // Rainbow breathing
  rainbowBreathing(3000);
  
  // Multi-color breathing
  multiColorBreathing(2500);
}

// Single color breathing effect
void breathingEffect(uint32_t color, int cycleTime) {
  Serial.print("💨 Breathing effect: ");
  Serial.println(color);
  
  int steps = 100;  // Number of steps in breathing cycle
  int delayTime = cycleTime / (steps * 2);  // Delay between steps
  
  // Breathe in (brighten)
  for(int i = 0; i <= steps; i++) {
    int brightness = map(i, 0, steps, 10, MAX_BRIGHTNESS);
    strip.setBrightness(brightness);
    
    // Set all pixels to the same color
    for(int j = 0; j < strip.numPixels(); j++) {
      strip.setPixelColor(j, color);
    }
    strip.show();
    delay(delayTime);
  }
  
  // Breathe out (dim)
  for(int i = steps; i >= 0; i--) {
    int brightness = map(i, 0, steps, 10, MAX_BRIGHTNESS);
    strip.setBrightness(brightness);
    
    // Set all pixels to the same color
    for(int j = 0; j < strip.numPixels(); j++) {
      strip.setPixelColor(j, color);
    }
    strip.show();
    delay(delayTime);
  }
}

// Rainbow breathing effect
void rainbowBreathing(int cycleTime) {
  Serial.println("🌈 Rainbow breathing effect!");
  
  int steps = 100;
  int delayTime = cycleTime / (steps * 2);
  
  // Breathe in
  for(int i = 0; i <= steps; i++) {
    int brightness = map(i, 0, steps, 10, MAX_BRIGHTNESS);
    strip.setBrightness(brightness);
    
    // Set each pixel to a different hue
    for(int j = 0; j < strip.numPixels(); j++) {
      int hue = (j * 65536L / strip.numPixels());
      strip.setPixelColor(j, strip.gamma32(strip.ColorHSV(hue)));
    }
    strip.show();
    delay(delayTime);
  }
  
  // Breathe out
  for(int i = steps; i >= 0; i--) {
    int brightness = map(i, 0, steps, 10, MAX_BRIGHTNESS);
    strip.setBrightness(brightness);
    
    // Set each pixel to a different hue
    for(int j = 0; j < strip.numPixels(); j++) {
      int hue = (j * 65536L / strip.numPixels());
      strip.setPixelColor(j, strip.gamma32(strip.ColorHSV(hue)));
    }
    strip.show();
    delay(delayTime);
  }
}

// Multi-color breathing effect
void multiColorBreathing(int cycleTime) {
  Serial.println("🎨 Multi-color breathing effect!");
  
  int steps = 100;
  int delayTime = cycleTime / (steps * 2);
  
  // Breathe in
  for(int i = 0; i <= steps; i++) {
    int brightness = map(i, 0, steps, 10, MAX_BRIGHTNESS);
    strip.setBrightness(brightness);
    
    // Set each pixel to a different color
    for(int j = 0; j < strip.numPixels(); j++) {
      uint32_t color;
      switch(j % 4) {
        case 0: color = strip.Color(255, 0, 0); break;    // Red
        case 1: color = strip.Color(0, 255, 0); break;    // Green
        case 2: color = strip.Color(0, 0, 255); break;    // Blue
        case 3: color = strip.Color(255, 255, 0); break;  // Yellow
      }
      strip.setPixelColor(j, color);
    }
    strip.show();
    delay(delayTime);
  }
  
  // Breathe out
  for(int i = steps; i >= 0; i--) {
    int brightness = map(i, 0, steps, 10, MAX_BRIGHTNESS);
    strip.setBrightness(brightness);
    
    // Set each pixel to a different color
    for(int j = 0; j < strip.numPixels(); j++) {
      uint32_t color;
      switch(j % 4) {
        case 0: color = strip.Color(255, 0, 0); break;    // Red
        case 1: color = strip.Color(0, 255, 0); break;    // Green
        case 2: color = strip.Color(0, 0, 255); break;    // Blue
        case 3: color = strip.Color(255, 255, 0); break;  // Yellow
      }
      strip.setPixelColor(j, color);
    }
    strip.show();
    delay(delayTime);
  }
}
