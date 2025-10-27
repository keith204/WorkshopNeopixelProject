# Workshop NeoPixel Project

A collection of Arduino sketches for teaching NeoPixel LED strip programming in workshops.

## Project Overview

This project contains various NeoPixel examples designed for educational workshops, from basic color patterns to advanced animations and interactive displays.

## Hardware Components

- **Arduino Uno** (or compatible)
- **NeoPixel LED Strip** (WS2812B, 12V, 300 pixels = 100 effective)
- **Resistor** (470Ω) - for data line protection
- **Capacitor** (1000µF) - for power smoothing
- **Power Supply** (12V 5A+ recommended for 300-pixel strand)
- **Breadboard and jumper wires**

## Pin Connections

```
Arduino Pin 8 → NeoPixel Data Input
12V Power Supply → NeoPixel VCC
Arduino GND → NeoPixel GND
```

## Sketches Included

### Basic Examples
- `basic_colors.ino` - Simple color patterns
- `rainbow_chase.ino` - Moving rainbow effect
- `breathing_effect.ino` - Pulsing brightness

### Interactive Examples
- `button_control.ino` - Button-controlled patterns
- `potentiometer_control.ino` - Speed control with pot
- `sound_reactive.ino` - Audio-reactive lighting

### Advanced Examples
- `fire_effect.ino` - Flickering fire simulation
- `water_effect.ino` - Water ripple animation
- `matrix_display.ino` - Text and pattern display

## Setup Instructions

1. **Install Libraries:**
   - Adafruit NeoPixel library
   - FastLED library (for advanced examples)

2. **Hardware Setup:**
   - Connect NeoPixel strip to Arduino
   - Add resistor and capacitor for protection
   - Connect power supply

3. **Upload Sketches:**
   - Start with basic examples
   - Modify parameters to experiment
   - Try interactive examples

## Workshop Structure

### Beginner Level (30 minutes)
- Basic color patterns
- Simple animations
- Parameter modification

### Intermediate Level (45 minutes)
- Interactive controls
- Multiple effects
- Timing and synchronization

### Advanced Level (60 minutes)
- Complex animations
- Audio integration
- Custom pattern creation

## Troubleshooting

### Common Issues
- **LEDs not lighting**: Check power and data connections
- **Wrong colors**: Verify data pin connection
- **Flickering**: Add capacitor, check power supply
- **Upload errors**: Check board and port selection

### Power Requirements
- **Small strips (1-10 LEDs)**: Arduino 5V pin sufficient
- **Medium strips (10-50 LEDs)**: External 5V 2A supply
- **Large strips (50+ LEDs)**: External 5V 5A+ supply
- **12V strips (300 pixels)**: External 12V 5A+ supply (100 effective pixels)

## Future Enhancements

- [ ] WiFi control via ESP32
- [ ] Bluetooth connectivity
- [ ] Web interface for pattern control
- [ ] Music visualization
- [ ] Weather-based lighting
- [ ] Motion sensor integration

## Contributing

Feel free to add new examples, improve existing code, or suggest workshop activities!

## License

This project is open source and available for educational use.
