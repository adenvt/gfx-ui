#ifndef GFX_UI_BINDABLE_H
#define GFX_UI_BINDABLE_H

#include "State.h"

class Widget;

template <typename T>
struct Bindable {
    Bindable(Widget *owner, T initial) : _owner(owner), _state(nullptr), _value(initial) {}

    operator T() const { return _state ? (T)_state->value : _value; }

    Bindable &operator=(const T &v)  { _state = nullptr; _value = v; return *this; }
    Bindable &operator=(State<T> &s) { _state = &s; s.subscribe(_owner); return *this; }
    Bindable &operator=(State<T> *s) { _state = s;  s->subscribe(_owner); return *this; }

private:
    Widget   *_owner;
    State<T> *_state;
    T         _value;
};

#endif
