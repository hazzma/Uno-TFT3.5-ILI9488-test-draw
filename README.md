# Uno TFT 3.5" ILI9488 Drawing App

A high-performance drawing application for the **Arduino Uno** using a 3.5" (320x480) 8-bit Parallel TFT shield. This project features a unique **Master Agent Architecture** to solve the pin-multiplexing issues common in these shields.

## 🎨 Features
- **Drawing Canvas**: Interactive 400x320 drawing area.
- **Color Palette**: 5 selectable colors (Red, Green, Blue, Yellow, White).
- **MasterTouch Library**: A custom-built library (located in `/lib/MasterTouch`) that handles the touch-to-display hand-off and prevents screen glitching.
- **High Sensitivity**: 15ms polling rate for smooth tracking on an 8-bit processor.

## 🛠️ Hardware Requirements
- Arduino Uno (Original or Clone with FTDI/CH340).
- 3.5" TFT LCD Shield (ILI9488 Driver).

## 🚀 Installation (PlatformIO)
1. Clone this repository.
2. Open with VSCode + PlatformIO.
3. Run `pio run -t upload` on COM port.

## 📜 Repository Structure
- `src/main.cpp`: Main coordination loop.
- `include/DisplayAgent.h`: Simple MCUFRIEND wrapper.
- `include/UIManager.h`: Logic for the drawing app and buttons.
- `lib/MasterTouch`: Reusable Touch Agent Library for any resistive touchscreen project.

---
*Developed by Antigravity Agentic Assistant*
