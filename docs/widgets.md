# Widgets

## Box

Container with background and border.

```cpp
Box box;
box.bgColor      = TFT_WHITE;
box.borderColor  = TFT_BLACK;
box.borderWidth  = 1;
box.borderRadius = 8;
box.padding      = EdgeInsets(12);
```

Bindable: `bgColor`, `borderColor`, `borderWidth`

## Text

Text label with alignment.

```cpp
Text label;
label.text      = "Hello";
label.color     = TFT_WHITE;
label.textSize  = 2;
label.textAlign = TextAlign::Center;
```

Bindable: `text`, `color`, `textSize`, `textAlign`

## Button

Focusable button — Box with Text child.

```cpp
Button btn(ui);  // pass GfxUI reference
btn.label.text      = "OK";
btn.label.textSize  = 2;
btn.label.textAlign = TextAlign::Center;
btn.bgColor         = TFT_DARKGREY;
btn.padding         = EdgeInsets(8, 16);
btn.borderRadius    = 6;

btn.onPress = [](Button &self) {
    // handle press
};
```

Colors invert automatically when focused.

Bindable on `label`: `text`, `color`, `textSize`, `textAlign`

Bindable on button: `bgColor`, `borderColor`, `borderWidth`

## TextInput

Editable text input with cursor and horizontal scroll.

```cpp
TextInput input(ui);
input.value       = "initial";
input.placeholder = "Enter text...";
input.color       = TFT_WHITE;
input.textSize    = 2;
input.maxLength   = 32;
input.bgColor     = TFT_BLACK;
input.padding     = EdgeInsets(8);
input.borderRadius = 4;

// one-way binding
input.value = myState;

// two-way binding shortcut
input.syncValue(myState);

// change callback
input.onChange = [](TextInput &self) {
    Serial.println(self.value);
};
```

Bindable: `value`, `placeholder`, `color`, `textSize`, `maxLength`

Callbacks: `onChange`

## ScrollView

Scrollable container that clips children.

```cpp
ScrollView scroll(ui);
scroll.bgColor   = TFT_NAVY;
scroll.padding   = EdgeInsets(8);
scroll.width     = 200;
scroll.height    = 150;

scroll.addChild(&widget1);
scroll.addChild(&widget2);

// manual scroll
scroll.scrollBy(0, 20);
scroll.scrollTo(0, 100);

// auto-scroll to focused widget
// (happens automatically when GfxUI.focus() is called)
```

## Keyboard

Virtual keyboard with mode toggle.

```cpp
Keyboard keyboard(ui);
ui.setKeyboard(&keyboard);

// keyboard auto-shows when TextInput focused
// DONE button hides keyboard

// mode toggle built-in: ABC/abc/123
```

Modes: `Keyboard::ABC`, `Keyboard::abc`, `Keyboard::NUM`, `Keyboard::SYM`

## Nesting

```cpp
Box card;
Text title;
Button action(ui);

card.addChild(&title);
card.addChild(&action);
ui.addChild(&card);
```
