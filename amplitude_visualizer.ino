// Halloween Scarecrow - NeoPixel Amplitude Visualizer
// This code creates a visual sound level indicator using 60 RGB NeoPixels
// and a GY-MAX4466 microphone module

#include <Adafruit_NeoPixel.h>

// Pin connections
#define NEOPIXEL_PIN 8        // NeoPixel strip connected to digital pin 8
#define MICROPHONE_PIN A0     // GY-MAX4466 microphone connected to analog pin A0

// NeoPixel setup
#define NUM_PIXELS 100         // Number of NeoPixels in the strip
Adafruit_NeoPixel pixels(NUM_PIXELS, NEOPIXEL_PIN, NEO_RGB + NEO_KHZ800);

// Audio amplitude variables
int audioLevel = 0;           // Current audio level (0-1023)
int maxAudioLevel = 0;        // Peak audio level for scaling
unsigned long lastUpdateTime = 0;
const unsigned long UPDATE_INTERVAL = 50; // Update LEDs every 50ms

// Sensitivity threshold to prevent flickering from ambient noise
int noiseThreshold = 30;      // Minimum audio level to start lighting LEDs

// Color variables for gradient effect
uint32_t colorBlue = pixels.Color(0, 0, 255);      // Blue
uint32_t colorGreen = pixels.Color(0, 255, 0);     // Green
uint32_t colorYellow = pixels.Color(255, 255, 0);  // Yellow
uint32_t colorOrange = pixels.Color(255, 165, 0);  // Orange
uint32_t colorRed = pixels.Color(255, 0, 0);       // Red
uint32_t colorOff = pixels.Color(0, 0, 0);         // Off (black)

void setup()
{
  // Start communication with computer (for debugging)
  Serial.begin(9600);
  
  // Initialize NeoPixel strip
  pixels.begin();
  pixels.clear();
  pixels.show();
  
  // Initialize analog pin for microphone
  pinMode(MICROPHONE_PIN, INPUT);
  
  Serial.println("🎃 Halloween Scarecrow Amplitude Visualizer Starting...");
  Serial.println("Listening for sound levels...");
  
  // Calibrate microphone by reading baseline for a few seconds
  calibrateMicrophone();
  
  Serial.println("✅ Amplitude visualizer ready!");
}

void loop()
{
  // Update LEDs at regular intervals to avoid flickering
  if (millis() - lastUpdateTime >= UPDATE_INTERVAL)
  {
    readAudioLevel();
    updateNeoPixels();
    lastUpdateTime = millis();
  }
  
  // Small delay to prevent the loop from running too fast
  delay(10);
}

void calibrateMicrophone()
{
  Serial.println("🎤 Calibrating microphone...");
  
  long total = 0;
  int samples = 100;
  
  // Take multiple samples to find the baseline
  for (int i = 0; i < samples; i++)
  {
    total += analogRead(MICROPHONE_PIN);
    delay(10);
  }
  
  // Set the baseline (quiet level)
  int baseline = total / samples;
  Serial.print("Baseline audio level: ");
  Serial.println(baseline);
  
  // Set a more sensitive maximum level (reduced from 200 to 100)
  maxAudioLevel = baseline + 100;
  Serial.print("Maximum audio level set to: ");
  Serial.println(maxAudioLevel);
}

void readAudioLevel()
{
  // Read the microphone value
  int rawValue = analogRead(MICROPHONE_PIN);
  
  // Convert to amplitude (remove baseline and get absolute value)
  // Increased sensitivity by using a smaller center point offset
  audioLevel = abs(rawValue - 512) * 2; // Multiply by 2 for more sensitivity
  
  // Debug: Print audio level every 2 seconds
  static unsigned long lastDebugTime = 0;
  if (millis() - lastDebugTime > 2000)
  {
    Serial.print("Audio level: ");
    Serial.print(audioLevel);
    Serial.print(" (threshold: ");
    Serial.print(noiseThreshold);
    Serial.println(")");
    lastDebugTime = millis();
  }
}

void updateNeoPixels()
{
  // Clear all pixels first
  pixels.clear();
  
  // Only light up pixels if audio level exceeds the noise threshold
  if (audioLevel > noiseThreshold)
  {
    // Subtract the threshold from audio level to get the effective level
    int effectiveLevel = audioLevel - noiseThreshold;
    
    // Calculate how many pixels to light up based on effective audio level
    // Map the remaining range (threshold to max) to all pixels
    int pixelsToLight = map(effectiveLevel, 0, 256 - noiseThreshold, 0, NUM_PIXELS);
    pixelsToLight = constrain(pixelsToLight, 0, NUM_PIXELS);
    
    // Light up the appropriate number of pixels
    for (int i = 0; i < pixelsToLight; i++)
    {
      // Determine color based on which pixel we're lighting
      uint32_t color = getColorForPixel(i, pixelsToLight);
      pixels.setPixelColor(i, color);
    }
  }
  
  // Update the display
  pixels.show();
}

uint32_t getColorForPixel(int pixelIndex, int totalPixels)
{
  // Create a smooth gradient from blue to green to yellow to orange to red
  // Based on the position of the pixel in the total lit pixels
  
  if (totalPixels == 0) return colorOff;
  if (totalPixels == 1) return colorBlue; // Single pixel is always blue
  
  // Calculate the position as a percentage (0.0 to 1.0)
  float position = (float)pixelIndex / (float)(totalPixels - 1);
  
  // Create smooth gradient transitions across 5 color zones
  if (position <= 0.25) // Blue to Green (0% to 25%)
  {
    float localPos = position / 0.25; // 0.0 to 1.0 within this section
    uint8_t r = 0;
    uint8_t g = (uint8_t)(255 * localPos);
    uint8_t b = (uint8_t)(255 * (1.0 - localPos));
    return pixels.Color(r, g, b);
  }
  else if (position <= 0.5) // Green to Yellow (25% to 50%)
  {
    float localPos = (position - 0.25) / 0.25; // 0.0 to 1.0 within this section
    uint8_t r = (uint8_t)(255 * localPos);
    uint8_t g = 255;
    uint8_t b = 0;
    return pixels.Color(r, g, b);
  }
  else if (position <= 0.75) // Yellow to Orange (50% to 75%)
  {
    float localPos = (position - 0.5) / 0.25; // 0.0 to 1.0 within this section
    uint8_t r = 255;
    uint8_t g = (uint8_t)(255 - (90 * localPos)); // 255 down to 165
    uint8_t b = 0;
    return pixels.Color(r, g, b);
  }
  else // Orange to Red (75% to 100%)
  {
    float localPos = (position - 0.75) / 0.25; // 0.0 to 1.0 within this section
    uint8_t r = 255;
    uint8_t g = (uint8_t)(165 - (165 * localPos)); // 165 down to 0
    uint8_t b = 0;
    return pixels.Color(r, g, b);
  }
}

// Optional: Test function to show gradient effect
void testNeoPixels()
{
  Serial.println("Testing NeoPixel gradient...");
  
  // Test gradient with all 60 pixels lit
  for (int i = 0; i < NUM_PIXELS; i++)
  {
    uint32_t color = getColorForPixel(i, NUM_PIXELS);
    pixels.setPixelColor(i, color);
  }
  pixels.show();
  delay(2000);
  
  // Test with different numbers of pixels lit
  for (int testPixels = 10; testPixels <= NUM_PIXELS; testPixels += 10)
  {
    pixels.clear();
    for (int i = 0; i < testPixels; i++)
    {
      uint32_t color = getColorForPixel(i, testPixels);
      pixels.setPixelColor(i, color);
    }
    pixels.show();
    delay(500);
  }
  
  // Turn all off
  pixels.clear();
  pixels.show();
  
  Serial.println("NeoPixel gradient test complete!");
}

// Optional: Rainbow effect for special occasions
void rainbowEffect()
{
  Serial.println("🌈 Rainbow effect!");
  
  for (int cycle = 0; cycle < 3; cycle++)
  {
    for (int i = 0; i < NUM_PIXELS; i++)
    {
      // Create a rainbow pattern
      int hue = (i * 360 / NUM_PIXELS + cycle * 120) % 360;
      uint32_t color = pixels.ColorHSV(hue * 65536 / 360, 255, 255);
      pixels.setPixelColor(i, color);
    }
    pixels.show();
    delay(200);
  }
  
  pixels.clear();
  pixels.show();
}
