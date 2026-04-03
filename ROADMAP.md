# gfx-ui Roadmap

## v0.1 — Core Framework ✅ COMPLETE

- [x] Flex layout engine (direction, justify, align, gap, flexGrow)
- [x] Box, Text, Button widgets
- [x] Reactive State + Bindable properties
- [x] Computed values
- [x] Focus management (focusNext/focusPrev)
- [x] ScrollView with auto-scroll to focused
- [x] Event bus (EventEmitter)
- [x] TextInput with cursor + horizontal scroll
- [x] Keyboard with show/hide, content resize

## v0.2 — Polish & Stability ✅ COMPLETE

- [x] Cursor blink animation in `TextInput`
- [x] `onFocus` / `onBlur` callbacks on widgets
- [x] `onPress` callback on `Button`
- [x] `onChange` callback on `TextInput`
- [x] Keyboard mode toggle (ABC/abc/NUM/SYM)
- [x] `syncValue()` two-way binding shortcut
- [x] Update docs for new widgets
- [x] AI assistant guides

## v0.3 — Performance & Polish ✅ COMPLETE

- [x] Sprite buffering — render to offscreen sprite, single blit
- [x] Dirty rect tracking — only redraw changed regions
- [x] Clip rect support — clip drawing to widget bounds
- [x] Layout optimization — skip layout if subtree not dirty
- [x] Benchmark example — measure layout/render performance

## v0.4 — More Input Widgets

- [ ] `Checkbox` / `Toggle` — boolean state widget
- [ ] `Slider` — value adjustment via rotary encoder
- [ ] `Dropdown` — select from list
- [ ] `onEnter` callback on `TextInput` (DONE key press)

## v0.5 — Layout Enhancements

- [ ] `flexWrap` — wrap children to next line on overflow
- [ ] `alignSelf` — per-child cross-axis alignment override
- [ ] `position: absolute` — escape flex flow, position relative to ancestor
- [ ] `zIndex` — draw order control

## v0.6 — More Widgets

- [ ] `Image` — display BMP/RAW from PROGMEM or SPIFFS
- [ ] `ProgressBar` — fill percentage with optional label
- [ ] `Divider` — horizontal/vertical line separator

## v0.7 — Animation

- [ ] Animation system — tween values over time (fade, slide, scale)
- [ ] Transition presets — fade in/out, slide up/down

## v0.8 — Advanced

- [ ] Touch input — tap to focus, swipe to scroll
- [ ] Gestures — long-press, double-tap detection
- [ ] Modal dialogs — overlay with backdrop
- [ ] Screen transitions — push/pop navigation stack
