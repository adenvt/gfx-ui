# Changelog

All notable changes to gfx-ui will be documented in this file.

## [0.3.0] - 2026-04-03

### Added
- Sprite buffering via `initSprite()` / `freeSprite()` — flicker-free rendering
- Dirty rect tracking — only redraw changed widgets
- Clip rect support for ScrollView — efficient clipped rendering
- Layout optimization — skip layout if subtree not dirty (`_layoutDirty` flag)
- Benchmark example (`examples/benchmark.ino`) — measure layout/render performance

### Changed
- `Widget::render()` has overload with dirty rect tracking
- `Widget::renderClipped()` for ScrollView clipping
- `Widget::_layoutDirty` flag separates layout from render dirty

### Performance
- Layout skipped entirely if no changes
- ScrollView only draws visible children
- Sprite persists between frames, only dirty widgets redrawn

## [0.2.0] - 2026-04-03

### Added
- Cursor blink animation in `TextInput` (configurable via `cursorBlinkMs`)
- `onFocus` / `onBlur` callbacks on `Widget`
- `onPress` callback on `Button`
- `onChange` callback on `TextInput`
- `syncValue()` method on `TextInput` for two-way binding shortcut
- Keyboard mode toggle (ABC/abc/NUM/SYM) with shift and mode buttons
- `update()` method on `GfxUI` for cursor blink timer
- AI assistant guides: `AI_CONTEXT.md`, `STEERING.md`, `CONTRIBUTING.md`
- `.kiro/INSTRUCTIONS.md`, `.cursorrules`, `CLAUDE.md` for AI tools
- `docs/ARCHITECTURE.md` for technical deep-dive

### Changed
- All `TextInput` properties are now `Bindable` (`value`, `placeholder`, `color`, `textSize`, `maxLength`)
- Keyboard uses fixed arrays instead of heap allocation
- Flattened `TextInput` API (no nested `label` property)

### Fixed
- Memory safety in Keyboard (placement new on fixed arrays)

## [0.1.0] - 2026-04-03

### Added
- Flex layout engine with direction, justify, align, gap, flexGrow
- `Box` widget — container with background, border, rounded corners
- `Text` widget — text label with alignment
- `Button` widget — focusable button with inverted colors on focus
- `TextInput` widget — text input with cursor and horizontal scroll
- `Keyboard` widget — virtual keyboard with show/hide
- `ScrollView` widget — scrollable container with auto-scroll to focused
- `State<T>` — reactive state container
- `Bindable<T>` — property wrapper for auto-subscription
- `Computed` — derived state from format function + watched sources
- `EventBus` — event emitter for decoupled communication
- Focus management (focusNext, focusPrev, click)
- Dirty rerender optimization
- Keyboard auto-shows when TextInput focused, content resizes

### Changed
- Flattened layout properties (no more `.style.` prefix)
- Combined Window and GfxUI into single class

### Fixed
- Memory safety in Keyboard (fixed arrays instead of heap allocation)
