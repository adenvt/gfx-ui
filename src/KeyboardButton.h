#ifndef GFX_UI_KEYBOARD_BUTTON_H
#define GFX_UI_KEYBOARD_BUTTON_H

#include "Button.h"

class KeyboardButton : public Button {
public:
    void *_keyData = nullptr;

    KeyboardButton(GfxUI &ui) : Button(ui) {}
};

#endif
