# gfx-ui

Minimum UI framework for TFT_eSPI.

> **AI Assistants**: Read `AI_CONTEXT.md` and `STEERING.md` before making changes.

## Installation

**Arduino Library Manager** — search for `gfx-ui`

**PlatformIO** — add to `platformio.ini`:
```ini
lib_deps = <username>/gfx-ui
```

## Quick Start

```cpp
#include <TFT_eSPI.h>
#include <gfx-ui.h>

TFT_eSPI tft;
GfxUI    ui(tft);

Box      card;
Text     label;
Button   btnOk(ui);

State<int> count(0);

Computed countText([](char *buf) {
    snprintf(buf, GFX_UI_COMPUTED_BUF, "Count: %d", (int)count.value);
}, count);

void setup() {
    tft.init();
    tft.setRotation(1);

    ui.bgColor    = TFT_NAVY;
    ui.direction  = FlexDirection::Column;
    ui.padding    = EdgeInsets(16);
    ui.gap        = 8;

    card.bgColor      = TFT_WHITE;
    card.borderRadius = 8;
    card.padding      = EdgeInsets(12);
    card.margin       = EdgeInsets(4);

    label.text      = countText;
    label.color     = TFT_BLACK;
    label.textAlign = TextAlign::Center;

    btnOk.label.text     = "OK";
    btnOk.label.textSize = 2;
    btnOk.bgColor        = TFT_DARKGREY;
    btnOk.padding        = EdgeInsets(8, 16);
    btnOk.borderRadius   = 6;

    card.addChild(&label);
    ui.addChild(&card);
    ui.addChild(&btnOk);

    ui.focusNext();
    ui.render();
}

void loop() {
    if (encoderRight) { ui.focusNext(); ui.render(); }
    if (encoderLeft)  { ui.focusPrev(); ui.render(); }

    if (buttonPressed) {
        count.value = count.value + 1;
        ui.render();
    }
}
```

## Documentation

- [Flex Layout](docs/flex-layout.md)
- [Reactive State](docs/state.md)
- [Widgets](docs/widgets.md)
- [Focus Management](docs/focus.md)
- [Architecture](docs/ARCHITECTURE.md)

## Testing

```bash
# PlatformIO
pio test -e native

# Or with make
make test
```

## For AI Assistants

Before modifying code:
1. Read `AI_CONTEXT.md` for project overview
2. Read `STEERING.md` for design principles
3. Follow patterns in existing widgets
4. Keep changes minimal and embedded-friendly

## License

MIT
