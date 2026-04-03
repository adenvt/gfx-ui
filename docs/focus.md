# Focus Management

## Overview

`GfxUI` manages focus for interactive widgets. Focusable widgets (like `Button`, `TextInput`) auto-register when constructed.

## API

```cpp
ui.focusNext();          // cycle forward
ui.focusPrev();          // cycle backward
ui.focus(&widget);       // focus specific widget
ui.clearFocus();         // clear focus
ui.isFocused(&widget);   // check if focused
ui.focused();            // get currently focused widget
ui.click();              // dispatch press to focused widget
```

## Focusable Widgets

Widgets with `focusable = true` are added to the focus cycle.

```cpp
Button btn(ui);  // auto-registers (focusable = true)

// custom focusable widget
class MyWidget : public Widget {
public:
    MyWidget(GfxUI &ui) { focusable = true; ui.addFocusable(this); }
};
```

## Focus Order

Order follows construction/registration order.

```cpp
Button a(ui);  // focus index 0
Button b(ui);  // focus index 1
Button c(ui);  // focus index 2
```

## Focus Callbacks

```cpp
input.onFocus = [](Widget &self) {
    // gained focus
};

input.onBlur = [](Widget &self) {
    // lost focus
};
```

## Keyboard Auto-Show

When a `TextInput` is focused, the keyboard auto-shows (if `ui.setKeyboard()` was called). DONE button or `ui.hideKeyboard()` hides it.

## Rotary Encoder Example

```cpp
void loop() {
    if (encoderRight) { ui.focusNext(); ui.render(); }
    if (encoderLeft)  { ui.focusPrev(); ui.render(); }
    if (buttonPressed) {
        ui.click();  // dispatch to focused widget
    }
}
```

## ScrollView Integration

When a widget inside a `ScrollView` is focused, the scroll view auto-scrolls to make it visible.

```cpp
ScrollView scroll(ui);
// ... add children ...

ui.focusNext();  // auto-scrolls if focused widget is inside scroll
```

## Configuration

```cpp
#define GFX_UI_MAX_FOCUSABLE 24  // max focusable widgets
```
