#ifndef GFX_UI_BUTTON_H
#define GFX_UI_BUTTON_H

#include "Box.h"
#include "Text.h"

class GfxUI;

class Button : public Box {
public:
    Text label;
    void (*onPress)(Button &self) = nullptr;
    void *userData = nullptr;

    Button(GfxUI &ui);

    void press() {
        if (onPress) onPress(*this);
    }

protected:
    void draw(TFT_eSPI &tft) override {
        bool     focused = _ui->isFocused(this);
        uint32_t bg      = focused ? (uint32_t)label.color : (uint32_t)bgColor;
        uint32_t fg      = focused ? (uint32_t)bgColor     : (uint32_t)label.color;

        if (borderRadius > 0) tft.fillRoundRect(_rect.x, _rect.y, _rect.w, _rect.h, borderRadius, bg);
        else                  tft.fillRect     (_rect.x, _rect.y, _rect.w, _rect.h,               bg);

        tft.drawRoundRect(_rect.x, _rect.y, _rect.w, _rect.h, borderRadius, fg);

        uint32_t origColor = label.color;
        label.color = fg;
        label._rect = Rect(
            (int16_t)(_rect.x + padding.left),
            (int16_t)(_rect.y + padding.top),
            (int16_t)(_rect.w - padding.left - padding.right),
            (int16_t)(_rect.h - padding.top  - padding.bottom)
        );
        label.draw(tft);
        label.color = origColor;
    }

private:
    GfxUI *_ui;
};

#endif
