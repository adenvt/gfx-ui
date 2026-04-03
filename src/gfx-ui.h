#ifndef GFX_UI_H
#define GFX_UI_H

#include "Config.h"
#include "Types.h"
#include "Widget.h"
#include "State.h"
#include "Computed.h"
#include "Bindable.h"
#include "Event.h"
#include "Box.h"
#include "Text.h"

template <typename T>
void State<T>::_notify() {
    for (uint8_t i = 0; i < _computedCount; i++)
        _computed[i]->recompute();
    for (uint8_t i = 0; i < _listenerCount; i++)
        _listeners[i]->setDirty();
}

class ScrollView;
class Keyboard;
class TextInput;
class Button;

class GfxUI : public Box, public EventBus {
public:
    Box      content;
    Keyboard *keyboard = nullptr;
    bool     keyboardVisible = false;
    bool     useSprite = false;

    GfxUI(TFT_eSPI &tft) : _tft(tft), _focused(nullptr), _focusableCount(0), _focusIndex(-1), _scrollView(nullptr), _sprite(nullptr), _firstRender(true) {
        Box::direction = FlexDirection::Column;
        Box::addChild(&content);
        content.flexGrow = 1;
    }

    ~GfxUI() {
        if (_sprite) delete _sprite;
    }

    void initSprite() {
        _sprite = new TFT_eSprite(&_tft);
        _sprite->createSprite(_tft.width(), _tft.height());
        useSprite = true;
        _firstRender = true;
    }

    void freeSprite() {
        if (_sprite) {
            _sprite->deleteSprite();
            delete _sprite;
            _sprite = nullptr;
        }
        useSprite = false;
    }

    void setKeyboard(Keyboard *kb);

    void showKeyboard();

    void hideKeyboard();

    void render() {
        Rect screen(0, 0, _tft.width(), _tft.height());
        layout(screen, _tft);

        if (useSprite && _sprite) {
            // first render: clear entire sprite
            if (_firstRender) {
                _sprite->fillSprite(bgColor);
                _firstRender = false;
            }

            // track dirty rect
            Rect dirtyRect(32767, 32767, 0, 0);

            // render with dirty rect tracking
            Widget::render(*_sprite, dirtyRect);

            // push sprite if any widget was dirty
            if (dirtyRect.w > 0 && dirtyRect.h > 0) {
                _sprite->pushSprite(0, 0);
            }
        } else {
            Widget::render(_tft);
        }
    }

    void update(uint32_t now);

    void addChild(Widget *w) {
        content.addChild(w);
        if (w->focusable) addFocusable(w);
    }

    void setScrollView(ScrollView *sv) { _scrollView = sv; }

    void addFocusable(Widget *w) {
        if (_focusableCount < GFX_UI_MAX_FOCUSABLE)
            _focusable[_focusableCount++] = w;
    }

    void focusNext() { _moveFocus(1);  }
    void focusPrev() { _moveFocus(-1); }

    void focus(Widget *w);

    void clearFocus() {
        if (_focused) _focused->setDirty();
        _focused = nullptr; _focusIndex = -1;
        emitFocusChange(nullptr);
        hideKeyboard();
    }

    Widget *focused()                  const { return _focused; }
    bool    isFocused(const Widget *w) const { return _focused == w; }
    TFT_eSPI &tft()                          { return _tft; }

    void click();

private:
    void _moveFocus(int8_t dir) {
        if (_focusableCount == 0) return;
        if (_focusIndex < 0) _focusIndex = 0;
        else _focusIndex = (_focusIndex + dir + _focusableCount) % _focusableCount;
        focus(_focusable[_focusIndex]);
    }

    TFT_eSPI &_tft;
    Widget   *_focused;
    Widget   *_focusable[GFX_UI_MAX_FOCUSABLE];
    uint8_t   _focusableCount;
    int8_t    _focusIndex;
    ScrollView *_scrollView;
    TFT_eSprite *_sprite;
    bool        _firstRender;
};

#include "Button.h"
#include "ScrollView.h"
#include "TextInput.h"
#include "Keyboard.h"

inline void GfxUI::setKeyboard(Keyboard *kb) {
    keyboard = kb;
    keyboard->focusable = false;
}

inline void GfxUI::showKeyboard() {
    if (keyboard && !keyboardVisible) {
        keyboardVisible = true;
        Box::addChild(keyboard);
        setDirty();
    }
}

inline void GfxUI::hideKeyboard() {
    if (keyboard && keyboardVisible) {
        keyboardVisible = false;
        for (uint8_t i = 0; i < _childCount; i++) {
            if (_children[i] == keyboard) {
                for (uint8_t j = i; j < _childCount - 1; j++)
                    _children[j] = _children[j + 1];
                _childCount--;
                break;
            }
        }
        setDirty();
    }
}

inline void GfxUI::update(uint32_t now) {
    if (_focused) {
        TextInput *ti = static_cast<TextInput *>(_focused);
        if (ti) ti->update(now);
    }
}

inline void GfxUI::focus(Widget *w) {
    if (_focused == w) return;
    if (_focused) {
        _focused->setDirty();
        if (_focused->onBlur) _focused->onBlur(*_focused);
    }
    _focused = w;
    if (_focused) {
        _focused->setDirty();
        if (_focused->onFocus) _focused->onFocus(*_focused);
    }
    for (uint8_t i = 0; i < _focusableCount; i++)
        if (_focusable[i] == w) { _focusIndex = i; break; }
    if (_scrollView && _focused) _scrollView->scrollToVisible(_focused);
    emitFocusChange(_focused);
    if (_focused && _focused->focusable) showKeyboard();
}

inline void GfxUI::click() {
    if (_focused) {
        emitPress(_focused);
        Button *btn = static_cast<Button *>(_focused);
        if (btn) btn->press();
    }
}

inline Button::Button(GfxUI &ui) : _ui(&ui) {
    focusable = true;
    ui.addFocusable(this);
    Box::addChild(&label);
}

inline ScrollView::ScrollView(GfxUI &ui) : _ui(&ui) {
    ui.setScrollView(this);
}

#endif
