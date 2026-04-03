#ifndef GFX_UI_BOX_H
#define GFX_UI_BOX_H

#include "Widget.h"
#include "Bindable.h"

class Box : public Widget {
public:
    Bindable<uint32_t> bgColor     {this, TFT_BLACK};
    Bindable<uint32_t> borderColor {this, TFT_TRANSPARENT};
    Bindable<uint8_t>  borderWidth {this, 0};

protected:
    void draw(TFT_eSPI &tft) override {
        uint32_t bg = bgColor;
        uint8_t  bw = borderWidth;
        if (borderRadius > 0) {
            tft.fillRoundRect(_rect.x, _rect.y, _rect.w, _rect.h, borderRadius, bg);
            if (bw > 0) tft.drawRoundRect(_rect.x, _rect.y, _rect.w, _rect.h, borderRadius, (uint32_t)borderColor);
        } else {
            tft.fillRect(_rect.x, _rect.y, _rect.w, _rect.h, bg);
            if (bw > 0) tft.drawRect(_rect.x, _rect.y, _rect.w, _rect.h, (uint32_t)borderColor);
        }
    }
};

#endif
