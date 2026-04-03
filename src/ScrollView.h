#ifndef GFX_UI_SCROLLVIEW_H
#define GFX_UI_SCROLLVIEW_H

#include "Box.h"

class GfxUI;

class ScrollView : public Box {
public:
    int16_t scrollX = 0;
    int16_t scrollY = 0;

    ScrollView(GfxUI &ui);

    void layout(const Rect &parentContent, TFT_eSPI &tft) {
        Box::layout(parentContent, tft);
        // measure total content size
        _contentW = 0;
        _contentH = 0;
        for (uint8_t i = 0; i < _childCount; i++) {
            Widget *c = _children[i];
            int16_t right = c->_rect.x + c->_rect.w - _rect.x;
            int16_t bottom = c->_rect.y + c->_rect.h - _rect.y;
            if (right > _contentW) _contentW = right;
            if (bottom > _contentH) _contentH = bottom;
        }
    }

    void scrollBy(int16_t dx, int16_t dy) {
        scrollTo(scrollX + dx, scrollY + dy);
    }

    void scrollTo(int16_t x, int16_t y) {
        int16_t viewW = _rect.w - padding.left - padding.right;
        int16_t viewH = _rect.h - padding.top - padding.bottom;
        int16_t maxX = _contentW - viewW;
        int16_t maxY = _contentH - viewH;
        if (maxX < 0) maxX = 0;
        if (maxY < 0) maxY = 0;
        if (x < 0) x = 0; else if (x > maxX) x = maxX;
        if (y < 0) y = 0; else if (y > maxY) y = maxY;
        if (scrollX == x && scrollY == y) return;
        scrollX = x;
        scrollY = y;
        setDirty();
    }

    void scrollToVisible(Widget *child) {
        if (!child) return;
        int16_t cx = child->_rect.x - _rect.x - padding.left;
        int16_t cy = child->_rect.y - _rect.y - padding.top;
        int16_t cw = child->_rect.w;
        int16_t ch = child->_rect.h;
        int16_t viewW = _rect.w - padding.left - padding.right;
        int16_t viewH = _rect.h - padding.top - padding.bottom;

        int16_t nx = scrollX, ny = scrollY;
        if (cx < scrollX) nx = cx;
        else if (cx + cw > scrollX + viewW) nx = cx + cw - viewW;
        if (cy < scrollY) ny = cy;
        else if (cy + ch > scrollY + viewH) ny = cy + ch - viewH;
        scrollTo(nx, ny);
    }

protected:
    void draw(TFT_eSPI &tft) override {
        Box::draw(tft);

        // clip rect for children
        Rect clipRect(
            _rect.x + padding.left,
            _rect.y + padding.top,
            _rect.w - padding.left - padding.right,
            _rect.h - padding.top - padding.bottom
        );

        // render children with clipping and scroll offset
        for (uint8_t i = 0; i < _childCount; i++) {
            _children[i]->renderClipped(tft, clipRect, -scrollX, -scrollY);
        }
    }

private:
    int16_t _contentW = 0, _contentH = 0;
    GfxUI   *_ui;
};

#endif
