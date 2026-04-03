#ifndef GFX_UI_KEYBOARD_H
#define GFX_UI_KEYBOARD_H

#include "Config.h"
#include "Box.h"
#include "KeyboardButton.h"
#include <new>

class Keyboard : public Box {
public:
    enum Mode { ABC, abc, NUM, SYM };

    Keyboard(GfxUI &ui) : _ui(&ui), _keyCount(0), _mode(ABC) {
        focusable = false;
        Box::direction = FlexDirection::Column;
        Box::gap = 4;
        Box::padding = EdgeInsets(4);
        Box::height = 140;

        _buildKeys(ui);
    }

    ~Keyboard() {
        for (uint8_t i = 0; i < _keyCount; i++) {
            _keys[i].~KeyboardButton();
        }
    }

    void setMode(Mode m) {
        _mode = m;
        _buildKeys(*_ui);
        setDirty();
    }

    Mode mode() const { return _mode; }

protected:
    void draw(TFT_eSPI &tft) override { Box::draw(tft); }

private:
    static void _onKeyPress(KeyboardButton &btn) {
        GfxUI *ui = (GfxUI *)btn.userData;
        char key = (char)(intptr_t)btn._keyData;
        ui->emitKeyPress(key);
    }

    static void _onBackspace(KeyboardButton &btn) {
        GfxUI *ui = (GfxUI *)btn.userData;
        ui->emitKeyPress('\b');
    }

    static void _onSpace(KeyboardButton &btn) {
        GfxUI *ui = (GfxUI *)btn.userData;
        ui->emitKeyPress(' ');
    }

    static void _onDone(KeyboardButton &btn) {
        GfxUI *ui = (GfxUI *)btn.userData;
        ui->emitKeyPress('\n');
        ui->hideKeyboard();
    }

    void _buildKeys(GfxUI &ui) {
        for (uint8_t i = 0; i < _keyCount; i++) {
            _keys[i].~KeyboardButton();
        }
        _childCount = 0;
        _keyCount = 0;
        _rowCount = 0;

        const char *row1, *row2, *row3;

        switch (_mode) {
            case ABC:  row1 = "QWERTYUIOP"; row2 = "ASDFGHJKL"; row3 = "ZXCVBNM"; break;
            case abc:  row1 = "qwertyuiop"; row2 = "asdfghjkl"; row3 = "zxcvbnm"; break;
            case NUM:  row1 = "1234567890"; row2 = "-/:;()$&@\""; row3 = "_?!#'., "; break;
            default:   row1 = "[\\]^_`"; row2 = "{|}~"; row3 = "<>=";
        }

        _addRow(ui, row1);
        _addRow(ui, row2);
        _addRow(ui, row3);

        Box *row = &_rows[_rowCount++];
        row->direction = FlexDirection::Row;
        row->gap = 4;
        row->padding = EdgeInsets(2);
        row->focusable = false;

        // Mode toggle buttons - simplified
        _addModeToggle(ui, row, _mode == ABC ? "abc" : "ABC");
        _addNumToggle(ui, row, _mode == NUM ? "ABC" : "123");
        _addSpace(ui, row);
        _addBackspace(ui, row);
        _addDone(ui, row);

        Box::addChild(row);
    }

    void _addRow(GfxUI &ui, const char *keys) {
        Box *row = &_rows[_rowCount++];
        row->direction = FlexDirection::Row;
        row->gap = 4;
        row->padding = EdgeInsets(2);
        row->focusable = false;

        for (int i = 0; keys[i]; i++) {
            char buf[2] = {keys[i], '\0'};
            KeyboardButton *btn = new (&_keys[_keyCount++]) KeyboardButton(ui);
            btn->label.text = buf;
            btn->label.textSize = 2;
            btn->bgColor = TFT_DARKGREY;
            btn->padding = EdgeInsets(4, 8);
            btn->borderRadius = 4;
            btn->userData = &ui;
            btn->_keyData = (void*)(intptr_t)keys[i];
            btn->onPress = (void (*)(Button &))_onKeyPress;
            row->addChild(btn);
        }

        Box::addChild(row);
    }

    void _addSpace(GfxUI &ui, Box *row) {
        KeyboardButton *btn = new (&_keys[_keyCount++]) KeyboardButton(ui);
        btn->label.text = "SPACE";
        btn->label.textSize = 1;
        btn->bgColor = TFT_DARKGREY;
        btn->padding = EdgeInsets(4, 16);
        btn->borderRadius = 4;
        btn->userData = &ui;
        btn->onPress = (void (*)(Button &))_onSpace;
        row->addChild(btn);
    }

    void _addBackspace(GfxUI &ui, Box *row) {
        KeyboardButton *btn = new (&_keys[_keyCount++]) KeyboardButton(ui);
        btn->label.text = "\x7F";
        btn->label.textSize = 2;
        btn->bgColor = TFT_RED;
        btn->padding = EdgeInsets(4, 8);
        btn->borderRadius = 4;
        btn->userData = &ui;
        btn->onPress = (void (*)(Button &))_onBackspace;
        row->addChild(btn);
    }

    void _addDone(GfxUI &ui, Box *row) {
        KeyboardButton *btn = new (&_keys[_keyCount++]) KeyboardButton(ui);
        btn->label.text = "DONE";
        btn->label.textSize = 1;
        btn->bgColor = TFT_GREEN;
        btn->padding = EdgeInsets(4, 16);
        btn->borderRadius = 4;
        btn->userData = &ui;
        btn->onPress = (void (*)(Button &))_onDone;
        row->addChild(btn);
    }

    void _addModeToggle(GfxUI &ui, Box *row, const char *text) {
        KeyboardButton *btn = new (&_keys[_keyCount++]) KeyboardButton(ui);
        btn->label.text = text;
        btn->label.textSize = 1;
        btn->bgColor = TFT_DARKGREY;
        btn->padding = EdgeInsets(4, 8);
        btn->borderRadius = 4;
        btn->userData = this;
        btn->onPress = [](Button &b) { 
            Keyboard *kb = (Keyboard*)b.userData;
            kb->setMode(kb->_mode == ABC ? abc : ABC); 
        };
        row->addChild(btn);
    }

    void _addNumToggle(GfxUI &ui, Box *row, const char *text) {
        KeyboardButton *btn = new (&_keys[_keyCount++]) KeyboardButton(ui);
        btn->label.text = text;
        btn->label.textSize = 1;
        btn->bgColor = TFT_DARKGREY;
        btn->padding = EdgeInsets(4, 8);
        btn->borderRadius = 4;
        btn->userData = this;
        btn->onPress = [](Button &b) { 
            Keyboard *kb = (Keyboard*)b.userData;
            kb->setMode(kb->_mode == NUM ? ABC : NUM); 
        };
        row->addChild(btn);
    }

    GfxUI   *_ui;
    alignas(KeyboardButton) char _keysMem[GFX_UI_MAX_KEYS * sizeof(KeyboardButton)];
    KeyboardButton* _keys = reinterpret_cast<KeyboardButton*>(_keysMem);
    Box     _rows[6];
    uint8_t _keyCount;
    uint8_t _rowCount = 0;
    Mode    _mode;
};

#endif
