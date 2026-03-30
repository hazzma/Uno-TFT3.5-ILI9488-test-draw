#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include <Arduino.h>
#include "DisplayAgent.h"

class UIManager {
private:
    DisplayAgent& display;
    uint16_t currentColor = 0xFFFF; // Current brush color
    uint16_t colors[5] = {0xF800, 0x07E0, 0x001F, 0xFFE0, 0xFFFF}; // R, G, B, Y, W

public:
    UIManager(DisplayAgent& display_obj) : display(display_obj) {}

    void init() {
        renderLayout();
    }

    void renderLayout() {
        display.clear(0x0000); 
        
        // --- DRAWING CANVAS AREA ---
        display.fillRect(0, 0, 400, 320, 0x10A2); // Darker blue canvas

        // --- PALETTE AREA (Right side) ---
        display.fillRect(400, 0, 80, 40, 0x4208); // Header
        display.drawString(410, 10, "COLOR", 0xFFFF, 2);

        // Color boxes
        for (int i = 0; i < 5; i++) {
            display.fillRect(415, 50 + (i * 45), 50, 40, colors[i]);
        }

        // CLEAR button (Bottom right)
        display.fillRect(405, 275, 70, 40, 0x8000); 
        display.drawString(410, 290, "CLEAR", 0xFFFF, 1);
    }

    void handleTouch(int x, int y) {
        // --- BUTTON HIT TEST ---
        if (x >= 400) {
            // Palette check
            for (int i = 0; i < 5; i++) {
                if (y >= 50 + (i * 45) && y <= 90 + (i * 45)) {
                    currentColor = colors[i];
                    return;
                }
            }
            // Clear button check
            if (y >= 275 && y <= 315) {
                renderLayout();
            }
        } 
        else if (x >= 0 && x < 400 && y >= 0 && y < 320) {
            // --- DRAW ON CANVAS ---
            display.fillCircle(x, y, 3, currentColor);
        }
    }
};

#endif
