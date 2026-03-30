#include <Arduino.h>
#include <MCUFRIEND_kbv.h>
#include <MasterTouch.h>

#include "DisplayAgent.h"
#include "UIManager.h"

// --- Global Hardware Interfaces ---
MCUFRIEND_kbv tft_low_level;

// Library based Master Touch Agent
// Pins for 3.5" Shield: YP=A1, XM=A2, YM=7, XP=6
MasterTouch touchAgent(A1, A2, 7, 6, 300);

DisplayAgent display(tft_low_level);
UIManager ui(display);

unsigned long lastTouchPoll = 0;
const int TOUCH_POLL_INTERVAL = 15; 

void setup() {
    Serial.begin(9600);
    
    // --- CONFIGURE MASTER TOUCH ---
    // Use the perfect calibration we found earlier
    touchAgent.setCalibration(120, 980, 140, 940);
    // Standard Landscape Shield (Swap X/Y + Invert X)
    touchAgent.setOrientation(true, true, false);

    display.begin();
    ui.init();
    Serial.println("SYSTEM READY: MasterTouch Library Active");
}

void loop() {
    unsigned long currentMillis = millis();

    if (currentMillis - lastTouchPoll >= TOUCH_POLL_INTERVAL) {
        lastTouchPoll = currentMillis;

        MasterPoint p = touchAgent.read(display.width(), display.height());

        if (p.z > 0) {
            ui.handleTouch(p.x, p.y);
        }
    }
}