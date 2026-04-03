# Architecture Overview

## Core Concepts

### Widget Tree

All UI elements are `Widget` instances arranged in a tree:

```
GfxUI (root)
├── content (Box)
│   ├── Box (card)
│   │   └── Text (label)
│   └── TextInput
└── Keyboard (shown/hidden)
```

- `GfxUI` is the root container and event bus
- `content` holds user widgets, resizes when keyboard shows
- Each widget has layout properties (direction, padding, margin, etc.)

### Layout Flow

1. `GfxUI::render()` calls `layout(screen, tft)`
2. `Widget::layout()` resolves own rect from parent + style
3. `_layoutChildren()` computes child positions via flex algorithm
4. Recursively layouts children depth-first
5. `Widget::render()` calls `draw()` only if `_dirty`

### Dirty Flag System

- Each widget has `_dirty` bool
- `setDirty()` marks self + propagates up to root
- `render()` skips clean widgets
- State changes, focus changes, keyboard show/hide trigger `setDirty()`

### State & Binding

```
State<T> ──subscribe──> Widget
    │                       │
    │ .value = x            │ .prop = state
    └─── notifies ──────────┘
```

- `State<T>` holds value + listener list
- `Bindable<T>` wraps value or state pointer
- Assignment `widget.prop = state` auto-subscribes
- State change → widget.setDirty()

### Event Flow

```
Button.onPress ──> ui.emitKeyPress('A')
                          │
                          ▼
EventBus ──dispatch──> EventListener.onEvent()
                          │
                          ▼
TextInput.onEvent() ──> append char
```

- `EventBus` is base of `GfxUI`
- Widgets implement `EventListener` to receive events
- Keyboard emits `KeyPress` events
- TextInput listens and updates value

## Key Classes

### Widget (base)

- Layout properties (direction, justify, align, gap, padding, margin, borderRadius, width, height, flexGrow)
- Child management (`addChild`, `_children[]`, `_childCount`)
- Dirty tracking (`_dirty`, `setDirty()`, `isDirty()`)
- Virtual methods: `draw()`, `measureWidth()`, `measureHeight()`, `onEvent()`

### Box : Widget

- `bgColor`, `borderColor`, `borderWidth` (Bindable)
- Draws filled/stroked rect with optional rounded corners

### Text : Widget

- `text`, `color`, `textSize`, `textAlign` (Bindable)
- Measures width/height from TFT_eSPI font metrics

### Button : Box

- Contains `Text label` as child
- Inverts colors when focused
- `onPress` callback

### TextInput : Box, EventListener

- `value`, `placeholder`, `color`, `textSize`, `maxLength` (Bindable)
- Cursor with blink animation
- Horizontal scroll for long text
- `syncValue()` for two-way binding
- `onChange` callback

### ScrollView : Box

- `scrollX`, `scrollY` offset
- Clips children to content rect
- `scrollToVisible()` auto-scrolls to widget
- Clamps scroll to content bounds

### Keyboard : Box

- Fixed array of `Button` keys (no heap allocation)
- Mode toggle: ABC, abc, NUM, SYM
- Emits `KeyPress` events via `onPress`
- Fixed height (140px)

### GfxUI : Box, EventBus

- Root container
- `content` box for user widgets
- `keyboard` pointer (shown/hidden)
- Focus management (`_focused`, `_focusable[]`, `focusNext()`, `focusPrev()`)
- `update()` for cursor blink timer

## Memory Layout

```
GfxUI instance
├── _children[] (fixed array, max 16)
├── _focusable[] (fixed array, max 16)
├── content (Box member)
└── keyboard* (pointer to external Keyboard)

Keyboard instance
├── _keys[48] (fixed array of Button)
└── _rows[6] (fixed array of Box)
```

- All arrays are fixed-size, configured via macros
- No dynamic allocation after construction
- User responsible for widget lifetime (stack/static)

## Performance Characteristics

- **Layout**: O(n) where n = total widgets
- **Render**: O(d) where d = dirty widgets only
- **State change**: O(1) for setDirty, O(n) for render
- **Memory**: Predictable, no fragmentation
- **Redraw**: Only dirty widgets + ancestors
