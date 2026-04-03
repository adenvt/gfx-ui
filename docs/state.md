# Reactive State

## State<T>

Reactive container that notifies widgets when value changes.

```cpp
State<int> count(0);

// read
int x = count.value;

// write — notifies all subscribers
count.value = 5;
```

## Bindable Properties

Widget properties accept either raw values or states:

```cpp
State<uint32_t> theme(TFT_NAVY);

box.bgColor = theme;     // bind state
box.bgColor = TFT_RED;   // raw value still works
```

Binding auto-subscribes the widget — no manual `subscribe()` needed.

## Computed

Derived state from format function + watched sources:

```cpp
State<int> a(0);
State<int> b(0);

Computed sum([](char *buf) {
    snprintf(buf, GFX_UI_COMPUTED_BUF, "%d", (int)(a.value + b.value));
}, a, b);  // watches a and b

label.text = sum;  // auto-subscribes
```

When `a` or `b` changes, `sum` recomputes and `label` is dirtied.

## Multiple Subscribers

A single state can drive multiple widgets:

```cpp
State<uint32_t> theme(TFT_NAVY);

box1.bgColor = theme;
box2.bgColor = theme;
box3.bgColor = theme;

theme.value = TFT_RED;  // all three dirtied
```

## Configuration

```cpp
#define GFX_UI_MAX_LISTENERS 16  // max subscribers per state
#define GFX_UI_COMPUTED_BUF  64  // buffer size for Computed
```
