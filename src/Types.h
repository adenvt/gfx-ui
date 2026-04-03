#ifndef GFX_UI_TYPES_H
#define GFX_UI_TYPES_H

#include <stdint.h>

struct Rect {
    int16_t x, y, w, h;
    Rect() : x(0), y(0), w(0), h(0) {}
    Rect(int16_t x, int16_t y, int16_t w, int16_t h) : x(x), y(y), w(w), h(h) {}
};

struct EdgeInsets {
    int16_t top, right, bottom, left;
    EdgeInsets() : top(0), right(0), bottom(0), left(0) {}
    EdgeInsets(int16_t all) : top(all), right(all), bottom(all), left(all) {}
    EdgeInsets(int16_t v, int16_t h) : top(v), right(h), bottom(v), left(h) {}
    EdgeInsets(int16_t top, int16_t right, int16_t bottom, int16_t left)
        : top(top), right(right), bottom(bottom), left(left) {}
};

enum class FlexDirection { Row, Column };
enum class JustifyContent { Start, Center, End, SpaceBetween, SpaceAround };
enum class AlignItems { Start, Center, End, Stretch };

#endif
