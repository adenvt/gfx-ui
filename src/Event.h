#ifndef GFX_UI_EVENT_H
#define GFX_UI_EVENT_H

#include "Config.h"
#include <stdint.h>

enum class EventType {
    Press,
    KeyPress,
    FocusChange,
    Scroll,
};

struct Event {
    EventType type;
    union {
        struct { void *target; } press;
        struct { char key; void *target; } keyPress;
        struct { void *focused; } focusChange;
        struct { int16_t x, y; void *target; } scroll;
    };
};

#ifndef GFX_UI_MAX_LISTENERS
#define GFX_UI_MAX_LISTENERS 8
#endif

class EventListener {
public:
    virtual void onEvent(const Event &e) = 0;
};

class EventBus {
public:
    void subscribe(EventListener *l) {
        if (_count < GFX_UI_MAX_LISTENERS) _listeners[_count++] = l;
    }

    void emit(const Event &e) {
        for (uint8_t i = 0; i < _count; i++)
            _listeners[i]->onEvent(e);
    }

    void emitPress(void *target) {
        Event e; e.type = EventType::Press; e.press.target = target;
        emit(e);
    }

    void emitKeyPress(char key, void *target = nullptr) {
        Event e; e.type = EventType::KeyPress; e.keyPress.key = key; e.keyPress.target = target;
        emit(e);
    }

    void emitFocusChange(void *focused) {
        Event e; e.type = EventType::FocusChange; e.focusChange.focused = focused;
        emit(e);
    }

private:
    EventListener *_listeners[GFX_UI_MAX_LISTENERS];
    uint8_t        _count = 0;
};

#endif
