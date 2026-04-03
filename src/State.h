#ifndef GFX_UI_STATE_H
#define GFX_UI_STATE_H

#include "Config.h"

class Widget;

struct IComputed {
    virtual void recompute() = 0;
};

template <typename T>
class State {
public:
    struct Value {
        Value(State &s) : _state(s) {}

        operator const T &() const { return _state._value; }

        Value &operator=(const T &newValue) {
            if (_state._value == newValue) return *this;
            _state._value = newValue;
            _state._notify();
            return *this;
        }

    private:
        State &_state;
    } value;

    State(T initial) : value(*this), _value(initial), _listenerCount(0), _computedCount(0) {}

    void subscribe(Widget *w) {
        if (_listenerCount < GFX_UI_MAX_LISTENERS)
            _listeners[_listenerCount++] = w;
    }

    void subscribe(IComputed *c) {
        if (_computedCount < GFX_UI_MAX_LISTENERS)
            _computed[_computedCount++] = c;
    }

private:
    void _notify();

    T          _value;
    Widget    *_listeners[GFX_UI_MAX_LISTENERS];
    uint8_t    _listenerCount;
    IComputed *_computed[GFX_UI_MAX_LISTENERS];
    uint8_t    _computedCount;
};

#endif
