# Flex Layout

## Box Model

```
[ margin ][ border ][ padding ][ content ][ padding ][ border ][ margin ]
```

## Layout Properties

All layout properties are flat on the widget:

| Property       | Type             | Default         | Description |
|----------------|------------------|-----------------|-------------|
| `direction`    | `FlexDirection`  | `Row`           | Main axis direction |
| `justify`      | `JustifyContent` | `Start`         | Main axis alignment |
| `align`        | `AlignItems`     | `Start`         | Cross axis alignment |
| `gap`          | `int16_t`        | `0`             | Spacing between children |
| `padding`      | `EdgeInsets`     | `0`             | Inner spacing |
| `margin`       | `EdgeInsets`     | `0`             | Outer spacing |
| `borderRadius` | `int16_t`        | `0`             | Corner radius |
| `width`        | `int16_t`        | `0` (fit-content) | Fixed width |
| `height`       | `int16_t`        | `0` (fit-content) | Fixed height |
| `flexGrow`     | `uint8_t`        | `0`             | Grow to fill space |

## EdgeInsets

```cpp
EdgeInsets(8);           // all sides
EdgeInsets(8, 16);       // vertical, horizontal
EdgeInsets(1, 2, 3, 4);  // top, right, bottom, left
```

## FlexDirection

- `Row` — children laid out horizontally
- `Column` — children laid out vertically

## JustifyContent

- `Start` — pack to start
- `Center` — pack to center
- `End` — pack to end
- `SpaceBetween` — equal space between children
- `SpaceAround` — equal space around children

## AlignItems

- `Start` — align to start (fit-content on cross axis)
- `Center` — align to center
- `End` — align to end
- `Stretch` — stretch to fill cross axis

## Examples

```cpp
// row with centered children
box.direction = FlexDirection::Row;
box.justify   = JustifyContent::Center;
box.align     = AlignItems::Center;
box.gap       = 8;

// child that grows to fill remaining space
child.flexGrow = 1;

// fixed size
child.width  = 100;
child.height = 50;
```
