# Project Instructions for AI Assistants

Before making any changes to this codebase, you MUST:

1. **Read `AI_CONTEXT.md`** — Understand project structure, patterns, and constraints
2. **Read `STEERING.md`** — Follow design principles and coding standards
3. **Check `ROADMAP.md`** — Align changes with planned features

## Key Constraints

- **No heap allocation** in hot paths — use fixed arrays
- **Header-only** library — all code in `.h` files
- **Embedded-first** — must work on Arduino Uno, optimized for ESP32
- **Rotary encoder input** — focus-based navigation

## Before Submitting Changes

- [ ] Update `CHANGELOG.md` if user-facing
- [ ] Update relevant `docs/` files
- [ ] Test on hardware if possible
- [ ] Keep changes minimal and focused

## Questions?

If unsure about architecture decisions, check `docs/ARCHITECTURE.md` or ask the user.
