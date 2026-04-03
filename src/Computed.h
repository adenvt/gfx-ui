#ifndef GFX_UI_COMPUTED_H
#define GFX_UI_COMPUTED_H

#include "Config.h"
#include "State.h"
#include <cstring>

class Computed : public State<const char *>, public IComputed {
public:
    using Formatter = void (*)(char *buf);

    // Computed(fn, state1, state2, ...)
    template <typename... Sources>
    Computed(Formatter fn, Sources &... sources) : State<const char *>(_buf), _fn(fn) {
        _buf[0] = '\0';
        int _[] = { (sources.subscribe((IComputed *)this), 0)... };
        (void)_;
        recompute();
    }

    void recompute() override {
        char next[GFX_UI_COMPUTED_BUF];
        _fn(next);
        if (strncmp(_buf, next, GFX_UI_COMPUTED_BUF) != 0) {
            strncpy(_buf, next, GFX_UI_COMPUTED_BUF);
            value = _buf;
        }
    }

private:
    Formatter _fn;
    char      _buf[GFX_UI_COMPUTED_BUF];
};

#endif
