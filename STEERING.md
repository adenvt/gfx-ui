# gfx-ui Steering Document

## Project Vision

gfx-ui is a **minimum** UI framework for TFT_eSPI on embedded devices. It provides a React-like reactive programming model with a flexbox-inspired layout engine, designed for resource-constrained microcontrollers (Arduino/ESP32/PlatformIO).

## Core Principles

### 1. Minimal & Lightweight
- No heap allocation in hot paths — use fixed arrays, placement new
- No external dependencies beyond TFT_eSPI
- Header-only library for easy integration
- Sensible defaults, minimal configuration required

### 2. React-like Mental Model
- Declarative UI: describe what, not how
- Reactive state: `State<T>` with `.value` getter/setter
- One-way data flow: state → UI
- Bindable properties: `widget.prop = state` auto-subscribes
- Explicit two-way binding via `syncValue()` or `onChange`

### 3. Performance First
- Dirty rerender: only redraw changed widgets
- No full-screen redraws unless necessary
- Layout is computed, not stored — recalc only when dirty
- Cursor blink uses timer, not per-frame redraw

### 4. Embedded-Friendly
- Works with rotary encoder + single button (no touch required)
- Virtual keyboard for text input
- Focus management built-in
- Memory-predictable: fixed limits via macros

### 5. Developer Experience
- Flat API: `widget.padding`, not `widget.style.padding`
- Consistent naming: `onPress`, `onChange`, `onFocus`, `onBlur`
- Clear ownership: user owns widgets, framework doesn't delete
- Single header include: `#include <gfx-ui.h>`

## Architecture Decisions

### Layout Engine
- Flexbox-inspired: `direction`, `justify`, `align`, `gap`, `flexGrow`
- Fit-content by default (width/height = 0)
- Box model: margin → border → padding → content
- No CSS grid, no absolute positioning (yet)

### Widget Hierarchy
```
Widget (base)
├── Box (container)
│   ├── Button (focusable, invert on focus)
│   ├── TextInput (editable text, cursor, scroll)
│   ├── ScrollView (clips children, scroll offset)
│   └── Keyboard (grid of buttons)
└── Text (leaf)
```

### State Management
- `State<T>` — reactive container, notifies subscribers on change
- `Bindable<T>` — property wrapper, auto-subscribes widget
- `Computed` — derived state from format function + watched sources
- No global state store — state is owned by user

### Event System
- `EventBus` — publish/subscribe for decoupled communication
- `EventType` — Press, KeyPress, FocusChange, Scroll
- `EventListener` — interface for widgets to receive events

### Focus Management
- `GfxUI` tracks focused widget
- `focusNext()` / `focusPrev()` cycle through focusables
- `click()` dispatches press to focused widget
- Auto-show keyboard when TextInput focused
- Auto-scroll ScrollView to focused widget

### Memory Management
- User owns all widgets (stack or static allocation)
- Fixed arrays for children, keys, listeners
- Placement new for keyboard keys (no heap fragmentation)
- No destructors needed (no owned resources)

## Coding Standards

### Naming
- `camelCase` for methods and properties
- `PascalCase` for classes and structs
- `UPPER_CASE` for macros and constants
- `_prefix` for private members

### File Structure
```
src/
├── Types.h       — Rect, EdgeInsets, enums
├── Widget.h      — base class, layout engine
├── Box.h         — container widget
├── Text.h        — text widget
├── Button.h      — button widget
├── TextInput.h   — text input widget
├── ScrollView.h  — scrollable container
├── Keyboard.h    — virtual keyboard
├── State.h       — reactive state
├── Bindable.h    — property wrapper
├── Computed.h    — derived state
├── Event.h       — event bus
└── gfx-ui.h      — entry point, includes all
```

### Code Style
- Minimal comments — code should be self-documenting
- Prefer composition over inheritance
- Avoid templates except for `State<T>` and `Bindable<T>`
- Use `inline` for constructors defined after class definition
- Keep methods short and focused

### Error Handling
- No exceptions (embedded environment)
- Bounds checking with clamping
- Silent failures for invalid operations
- User responsibility to stay within limits (e.g., `GFX_UI_MAX_CHILDREN`)

## Roadmap Priorities

1. **Stability** — fix bugs, edge cases, memory safety
2. **Polish** — cursor blink, keyboard modes, callbacks
3. **Widgets** — Checkbox, Slider, Dropdown
4. **Layout** — flexWrap, alignSelf, absolute positioning
5. **Performance** — partial redraw, sprite buffering
6. **Advanced** — touch input, gestures, animations

## Non-Goals

- Full CSS feature parity
- Touch-first design (encoder + button is primary input)
- Desktop/mobile platforms
- Heavy runtime features (virtual DOM, diffing)
- Dynamic memory allocation in user code

## Development Setup

### Testing
- Unit tests use Unity framework
- Native environment for host testing (no embedded hardware required)
- **Run `pio test -e native` (or `make test`) after every source change**
- Tests cover state management, layout, and UI interactions
- Mock TFT_eSPI for testing without display hardware

### Building
- PlatformIO for cross-platform builds
- Native build for testing
- ESP32 build for deployment
- Header-only library, no linking required

### Commits
- Follow semantic commit messages: `feat:`, `fix:`, `build:`, `ci:`, `docs:`, `chore:`, `refactor:`, `test:`
- Group related changes into a single commit by context
- Run tests before committing source changes
