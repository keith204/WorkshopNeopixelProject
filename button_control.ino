/*
  Button Control
  Workshop NeoPixel Project
  
  This sketch demonstrates interactive control using a button.
  Press the button to cycle through different lighting patterns.
  
  Hardware:
  - Arduino Uno
  - NeoPixel strip connected to pin 6
  - Button connected to pin 2
  - 5V power supply
  
  Created for educational workshops
*/

#include <Adafruit_NeoPixel.h>

// NeoPixel configuration
#define LED_PIN     8    // Data pin connected to NeoPixel strip
#define LED_COUNT   100  // Number of LEDs in your strip (300 pixels = 100 effective)
#define BRIGHTNESS  50   // Brightness (0-255)

// Button configuration
#define BUTTON_PIN  2    // Button connected to pin 2

// Create NeoPixel object
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Button variables
int buttonState = 0;
int lastButtonState = 0;
int pattern = 0;  // Current pattern number
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("🔘 Button Control Starting...");
  
  // Initialize pins
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // Initialize NeoPixel strip
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();
  
  Serial.println("✅ NeoPixel strip ready!");
  Serial.println("🔘 Press button to cycle through patterns:");
  Serial.println("   1. Red");
  Serial.println("   2. Green");
  Serial.println("   3. Blue");
  Serial.println("   4. Rainbow");
  Serial.println("   5. Rainbow Chase");
  Serial.println("   6. Breathing");
  Serial.println("   7. All Off");
}

void loop() {
  // Check button state
  checkButton();
  
  // Run current pattern
  switch(pattern) {
    case 0:  // Red
      solidColor(strip.Color(255, 0, 0));
      break;
    case 1:  // Green
      solidColor(strip.Color(0, 255, 0));
      break;
    case 2:  // Blue
      solidColor(strip.Color(0, 0, 255));
      break;
    case 3:  // Rainbow
      rainbow(20);
      break;
    case 4:  // Rainbow Chase
      rainbowChase(50);
      break;
    case 5:  // Breathing
      breathingEffect(strip.Color(255, 255, 255), 1000);
      break;
    case 6:  // All Off
      strip.clear();
      strip.show();
      delay(100);
      break;
  }
}

// Check button press with debouncing
void checkButton() {
  int reading = digitalRead(BUTTON_PIN);
  
  // If button state changed
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  // If enough time has passed since last state change
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // If button state has actually changed
    if (reading != buttonState) {
      buttonState = reading;
      
      // If button was pressed (LOW because of INPUT_PULLUP)
      if (buttonState == LOW) {
        pattern = (pattern + 1) % 7;  // Cycle through 7 patterns
        Serial.print("🔘 Button pressed! Pattern: ");
        Serial.println(pattern);
      }
    }
  }
  
  lastButtonState = reading;
}

// Solid color pattern
void solidColor(uint32_t color) {
  for(int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, color);
  }
  strip.show();
  delay(100);
}

// Rainbow effect
void rainbow(int wait) {
  for(long firstPixelHue = 0; firstPixelHue < 5*65536; firstPixelHue += 256) {
    for(int i = 0; i < strip.numPixels(); i++) {
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show();
    delay(wait);
  }
}

// Rainbow chase effect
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

// Breathing effect
void breathingEffect(uint32_t color, int cycleTime) {
  int steps = 50;
  int delayTime = cycleTime / (steps * 2);
  
  // Breathe in
  for(int i = 0; i <= steps; i++) {
    int brightness = map(i, 0, steps, 10, BRIGHTNESS);
    strip.setBrightness(brightness);
    
    for(int j = 0; j < strip.numPixels(); j++) {
      strip.setPixelColor(j, color);
    }
    strip.show();
    delay(delayTime);
  }
  
  // Breathe out
  for(int i = steps; i >= 0; i--) {
    int brightness = map(i, 0, steps, 10, BRIGHTNESS);
    strip.setBrightness(brightness);
    
    for(int j = 0; j < strip.numPixels(); j++) {
      strip.setPixelColor(j, color);
    }
    strip.show();
    delay(delayTime);
  }
}
