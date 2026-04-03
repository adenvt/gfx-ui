# AI Context for gfx-ui

This file provides context for AI assistants working on gfx-ui.

## Project Summary

gfx-ui is a minimum UI framework for TFT_eSPI on embedded devices (Arduino/ESP32). It provides React-like reactive state, flexbox-inspired layout, and focus management for rotary encoder input.

## Key Files

| File | Purpose |
|------|---------|
| `src/gfx-ui.h` | Entry point, includes all headers, defines GfxUI class |
| `src/Widget.h` | Base class, flex layout engine, dirty tracking |
| `src/State.h` | Reactive state container with subscriber pattern |
| `src/Bindable.h` | Property wrapper for auto-subscription |
| `src/Box.h` | Container widget with background/border |
| `src/Text.h` | Text label widget |
| `src/Button.h` | Focusable button, inverts on focus |
| `src/TextInput.h` | Editable text with cursor, scroll, two-way binding |
| `src/Keyboard.h` | Virtual keyboard with mode toggle |
| `src/ScrollView.h` | Scrollable container with auto-scroll to focused |
| `test/test_all.cpp` | Unit tests for state, layout, and UI |
| `test/mocks/TFT_eSPI.h` | Mock TFT_eSPI for native testing |

## Architecture Patterns

### Widget Hierarchy
```
Widget (base)
├── Box (container)
│   ├── Button
│   ├── TextInput
│   ├── ScrollView
│   └── Keyboard
└── Text (leaf)
```

### State Management
- `State<T>` — reactive value, notifies subscribers on `.value = x`
- `Bindable<T>` — property that accepts raw value or `State<T>&`
- Assignment `widget.prop = state` auto-subscribes widget

### Event System
- `GfxUI` extends `EventBus`
- `EventListener::onEvent()` receives events
- `emitKeyPress()`, `emitPress()`, `emitFocusChange()`

### Focus Management
- `focusNext()` / `focusPrev()` cycle through `_focusable[]`
- `click()` dispatches press to focused widget
- Auto-show keyboard when TextInput focused

## Testing

- Test file: `test/test_all.cpp`
- Uses Unity framework with mock TFT_eSPI in `test/mocks/`
- **Run tests after every source file change**: `pio test -e native` or `make test`
- For coverage report: `make coverage`

## Common Tasks

### Add a new widget property
1. Add `Bindable<T> propName {this, defaultValue};` to class
2. Use `(T)propName` to read in `draw()`
3. Assignment auto-subscribes if bound to state

### Add a new event type
1. Add to `EventType` enum in `Event.h`
2. Add union member to `Event` struct
3. Add `emitXxx()` method to `EventBus`
4. Call from source, listen in `onEvent()`

### Add a new widget
1. Create `src/MyWidget.h`
2. Inherit from `Widget` or `Box`
3. Override `draw()`, optionally `measureWidth/Height()`
4. Add bindable properties
5. Include in `gfx-ui.h`

## Constraints

- **No heap allocation** in hot paths — use fixed arrays
- **Header-only** library — all code in `.h` files
- **No exceptions** — silent failures, bounds clamping
- **Embedded-first** — works on Arduino Uno, optimized for ESP32
- **Rotary encoder input** — focus-based navigation, single button for action

## Coding Conventions

- `camelCase` for methods/properties
- `PascalCase` for classes
- `_prefix` for private members
- `inline` for constructors defined after `GfxUI` (circular dependency)
- Placement `new` for fixed-array elements (e.g., Keyboard keys)

## Testing

- Test file: `test/test_all.cpp`
- Uses Unity framework with mock TFT_eSPI in `test/mocks/`
- **Run tests after every source file change**: `pio test -e native` or `make test`
- For coverage report: `make coverage`

## Documentation

- `README.md` — Getting started, quick example
- `docs/` — Detailed guides (flex-layout, state, widgets, focus)
- `ROADMAP.md` — Versioned feature plan
- `CHANGELOG.md` — Release history
- `STEERING.md` — Project vision and principles
- `CONTRIBUTING.md` — Development guide
- `docs/ARCHITECTURE.md` — Technical architecture

## Current Version: 0.1.0

Core framework complete. Next: v0.2 polish (cursor blink, keyboard modes, callbacks).
