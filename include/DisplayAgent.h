#ifndef DISPLAY_AGENT_H
#define DISPLAY_AGENT_H

#include <MCUFRIEND_kbv.h>

class DisplayAgent {
private:
    MCUFRIEND_kbv& tft;

public:
    DisplayAgent(MCUFRIEND_kbv& tft_obj) : tft(tft_obj) {}

    void begin() {
        uint16_t ID = tft.readID();
        if (ID == 0xD3D3) ID = 0x9481;
        if (ID == 0) ID = 0x9488;
        tft.begin(ID);
        tft.setRotation(1); // 480x320 Landscape
        tft.fillScreen(0x0000);
    }

    void drawPixel(int16_t x, int16_t y, uint16_t color) {
        tft.drawPixel(x, y, color);
    }

    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
        tft.fillRect(x, y, w, h, color);
    }

    void fillCircle(int16_t x, int16_t y, int16_t r, uint16_t color) {
        tft.fillCircle(x, y, r, color);
    }

    void drawString(int16_t x, int16_t y, const char* str, uint16_t color, uint8_t size = 1) {
        tft.setCursor(x, y);
        tft.setTextColor(color);
        tft.setTextSize(size);
        tft.print(str);
    }

    uint16_t width() { return tft.width(); }
    uint16_t height() { return tft.height(); }
    void clear(uint16_t color = 0x0000) { tft.fillScreen(color); }
};

#endif
