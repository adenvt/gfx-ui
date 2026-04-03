#ifndef GFX_UI_TEXT_H
#define GFX_UI_TEXT_H

#include "Widget.h"
#include "Bindable.h"

enum class TextAlign { Left, Center, Right };

class Text : public Widget {
public:
    Bindable<const char *> text      {this, ""};
    Bindable<uint32_t>     color     {this, TFT_WHITE};
    Bindable<uint8_t>      textSize  {this, 1};
    Bindable<TextAlign>    textAlign {this, TextAlign::Left};

    int16_t measureWidth(TFT_eSPI &tft) override {
        tft.setTextSize((uint8_t)textSize);
        return padding.left + tft.textWidth((const char *)text) + padding.right;
    }

    int16_t measureHeight(TFT_eSPI &tft) override {
        tft.setTextSize((uint8_t)textSize);
        return padding.top + tft.fontHeight() + padding.bottom;
    }

    void draw(TFT_eSPI &tft) override {
        tft.setTextSize((uint8_t)textSize);
        tft.setTextColor((uint32_t)color, TFT_BLACK);
        const char *str = text;
        int16_t tx;
        switch ((TextAlign)textAlign) {
            case TextAlign::Center: tx = _rect.x + (_rect.w - tft.textWidth(str)) / 2; break;
            case TextAlign::Right:  tx = _rect.x +  _rect.w - tft.textWidth(str);      break;
            default:                tx = _rect.x + padding.left;                       break;
        }
        int16_t ty = _rect.y + (_rect.h - tft.fontHeight()) / 2;
        tft.setCursor(tx, ty);
        tft.print(str);
    }
};

#endif
