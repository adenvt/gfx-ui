# Contributing to gfx-ui

## Development Setup

### Prerequisites
- PlatformIO or Arduino IDE
- TFT_eSPI library installed
- Target device (ESP32 recommended for development)

### Building
```bash
# PlatformIO
pio run

# Arduino IDE
# Open src/gfx-ui.h, verify TFT_eSPI is installed
```

## Code Style

- **Naming**: `camelCase` methods, `PascalCase` classes, `_prefix` private members
- **Files**: One class per `.h` file, header-only library
- **Memory**: No heap allocation in hot paths, use fixed arrays
- **Templates**: Only for `State<T>` and `Bindable<T>`

## Adding a New Widget

1. Create `src/MyWidget.h`
2. Inherit from `Widget` or `Box`
3. Override `draw(TFT_eSPI &tft)`
4. Override `measureWidth()` / `measureHeight()` if needed
5. Add bindable properties with `Bindable<T>`
6. Include in `gfx-ui.h`
7. Add documentation in `docs/widgets.md`

Example:
```cpp
class MyWidget : public Box {
public:
    Bindable<uint32_t> myProp {this, 0};

    MyWidget(GfxUI &ui) {
        focusable = true;
        ui.addFocusable(this);
    }

protected:
    void draw(TFT_eSPI &tft) override {
        // drawing code
    }
};
```

## Testing

Currently no automated tests. Manual testing on target device required.

Test checklist:
- [ ] Widget renders correctly
- [ ] Focus state works (if focusable)
- [ ] Bindable properties update
- [ ] No memory leaks (monitor heap)
- [ ] Layout responds to parent resize

## Pull Request Process

1. Update CHANGELOG.md
2. Update relevant docs in `docs/`
3. Test on actual hardware
4. Keep changes minimal and focused

## Questions?

Open an issue for discussion before large changes.
