# Stage 8 — Readable Clue

## Implemented
- Added a self-contained 5x7 bitmap font helper header at `src/bitmap_font.h`.
- Added in-prototype rendering calls for a readable first clue overlay.
- Clue text: `FLOOR 13 - NOTE`, `DO NOT USE THE ELEVATOR`, `IT NEVER STOPS AT 13`.
- No external font or texture files required.

## Controls
- Keyboard N toggles the clue after approaching the note distance.
- Controller Y toggles the clue after approaching.

## Limitations / validation
- This is a primitive SDL2 prototype overlay, not final art.
- The font covers only a limited set of uppercase letters, digits, and punctuation; additional glyphs need to be added as the story text expands.
- Desktop build and PS4 build/package are not confirmed by this commit.
