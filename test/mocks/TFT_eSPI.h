// Mock TFT_eSPI for native testing
#ifndef TFT_ESPI_H
#define TFT_ESPI_H

#include <stdint.h>
#include <string.h>

#define TFT_BLACK    0x0000
#define TFT_WHITE    0xFFFF
#define TFT_NAVY     0x000F
#define TFT_RED      0xF800
#define TFT_GREEN    0x07E0
#define TFT_BLUE     0x001F
#define TFT_DARKGREY 0x7BEF
#define TFT_TRANSPARENT 0xFFFF

class TFT_eSPI {
public:
    int16_t _width = 240;
    int16_t _height = 320;

    // call counters for testing
    int fillRectCalls = 0;
    int drawRectCalls = 0;
    int fillRoundRectCalls = 0;
    int drawRoundRectCalls = 0;
    int printCalls = 0;
    char lastPrinted[64] = "";

    void reset() {
        fillRectCalls = drawRectCalls = fillRoundRectCalls = drawRoundRectCalls = printCalls = 0;
        lastPrinted[0] = '\0';
    }

    void init() {}
    void setRotation(uint8_t r) { (void)r; }
    int16_t width()  { return _width; }
    int16_t height() { return _height; }

    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t color) {
        (void)x; (void)y; (void)w; (void)h; (void)color;
        fillRectCalls++;
    }
    void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t color) {
        (void)x; (void)y; (void)w; (void)h; (void)color;
        drawRectCalls++;
    }
    void fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint32_t color) {
        (void)x; (void)y; (void)w; (void)h; (void)r; (void)color;
        fillRoundRectCalls++;
    }
    void drawRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint32_t color) {
        (void)x; (void)y; (void)w; (void)h; (void)r; (void)color;
        drawRoundRectCalls++;
    }
    void fillScreen(uint32_t color) { (void)color; fillRectCalls++; }

    void setTextColor(uint32_t fg, uint32_t bg) { (void)fg; (void)bg; }
    void setTextSize(uint8_t s) { (void)s; }
    void setCursor(int16_t x, int16_t y) { (void)x; (void)y; }
    int16_t textWidth(const char *s) { return (int16_t)(strlen(s) * 6); }
    int16_t fontHeight() { return 8; }
    void print(const char *s) {
        strncpy(lastPrinted, s, sizeof(lastPrinted) - 1);
        printCalls++;
    }
};

class TFT_eSprite : public TFT_eSPI {
public:
    TFT_eSprite(TFT_eSPI *tft) { (void)tft; }
    void createSprite(int16_t w, int16_t h) { _width = w; _height = h; }
    void deleteSprite() {}
    void fillSprite(uint32_t color) { (void)color; }
    void pushSprite(int16_t x, int16_t y) { (void)x; (void)y; }
};

#endif
