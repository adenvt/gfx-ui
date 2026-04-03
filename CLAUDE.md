# gfx-ui - AI Assistant Guide

Read `AI_CONTEXT.md` and `STEERING.md` before making changes.

## Quick Reference

- Header-only UI framework for TFT_eSPI
- React-like state management
- Flexbox-inspired layout
- Rotary encoder + button input

## Constraints

- No heap allocation in hot paths
- Fixed arrays with configurable limits
- Embedded-friendly (Arduino Uno compatible)

## Before Changing Code

1. Check existing widget patterns
2. Use `Bindable<T>` for properties
3. Override `draw()`, `measureWidth()`, `measureHeight()`
4. Update docs if user-facing
5. Run tests with `pio test -e native` after changes
