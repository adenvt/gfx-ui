#ifndef GFX_UI_TEXTINPUT_H
#define GFX_UI_TEXTINPUT_H

#include "Box.h"
#include "Text.h"
#include "Event.h"
#include "State.h"
#include "Bindable.h"

class TextInput : public Box, public EventListener {
public:
    Bindable<const char *> value       {this, ""};
    Bindable<const char *> placeholder {this, ""};
    Bindable<uint32_t>     color       {this, TFT_WHITE};
    Bindable<uint8_t>      textSize    {this, 1};
    Bindable<uint8_t>      maxLength   {this, 32};
    bool        showCursor     = true;
    uint16_t    cursorBlinkMs  = 500;
    void (*onChange)(TextInput &self) = nullptr;

    TextInput(GfxUI &ui) : _ui(&ui), _scrollX(0), _cursorVisible(true), _lastBlink(0), _syncState(nullptr) {
        focusable = true;
        ui.addFocusable(this);
        ui.subscribe(this);
    }

    void syncValue(State<const char *> &state) {
        _syncState = &state;
        value = state;
        state.subscribe(this);
    }

    void update(uint32_t now) {
        if (showCursor && _ui->isFocused(this)) {
            if (now - _lastBlink >= cursorBlinkMs) {
                _cursorVisible = !_cursorVisible;
                _lastBlink = now;
                setDirty();
            }
        }
    }

    void onEvent(const Event &e) override {
        if (e.type == EventType::KeyPress) {
            char k = e.keyPress.key;
            bool changed = false;
            const char *txt = value;
            char *t = (char *)txt;

            if (k == '\b') {
                uint8_t len = strlen(t);
                if (len > 0) {
                    t[len - 1] = '\0';
                    changed = true;
                }
            } else if (k >= 32 && k <= 126 && strlen(t) < (uint8_t)maxLength) {
                uint8_t len = strlen(t);
                t[len] = k;
                t[len + 1] = '\0';
                changed = true;
            }

            if (changed) {
                if (_syncState) _syncState->value = (const char *)value;
                setDirty();
                if (onChange) onChange(*this);
            }
        }
    }

protected:
    void draw(TFT_eSPI &tft) override {
        uint32_t bg = bgColor;
        uint32_t fg = color;

        if (borderRadius > 0) {
            tft.fillRoundRect(_rect.x, _rect.y, _rect.w, _rect.h, borderRadius, bg);
            tft.drawRoundRect(_rect.x, _rect.y, _rect.w, _rect.h, borderRadius, fg);
        } else {
            tft.fillRect(_rect.x, _rect.y, _rect.w, _rect.h, bg);
            tft.drawRect(_rect.x, _rect.y, _rect.w, _rect.h, fg);
        }

        const char *txt = value;
        const char *ph = placeholder;
        if (strlen(txt) == 0 && strlen(ph) > 0) {
            tft.setTextColor(TFT_DARKGREY, bg);
            txt = ph;
        } else {
            tft.setTextColor(fg, bg);
        }

        tft.setTextSize((uint8_t)textSize);

        int16_t viewW = _rect.w - padding.left - padding.right - 2;
        int16_t textW = tft.textWidth(txt);

        int16_t cursorX = textW - _scrollX;
        if (cursorX > viewW) _scrollX = textW - viewW;
        if (cursorX < 0) _scrollX = textW;
        if (_scrollX < 0) _scrollX = 0;

        int16_t tx = _rect.x + padding.left - _scrollX;
        int16_t ty = _rect.y + (_rect.h - tft.fontHeight()) / 2;

        int16_t clipX = _rect.x + padding.left;
        int16_t clipW = _rect.w - padding.left - padding.right;

        if (tx < clipX + clipW && tx + textW > clipX) {
            tft.setCursor(tx, ty);
            tft.print(txt);
        }

        if (showCursor && _ui->isFocused(this) && _cursorVisible) {
            int16_t cx = _rect.x + padding.left + textW - _scrollX;
            if (cx >= clipX && cx < clipX + clipW) {
                tft.fillRect(cx, ty, 2, tft.fontHeight(), fg);
            }
        }
    }

private:
    GfxUI              *_ui;
    int16_t             _scrollX;
    bool                _cursorVisible;
    uint32_t            _lastBlink;
    State<const char *> *_syncState;
};

#endif
