# Stage 9 — Title Screen & Elevator Anomaly

## Implemented in source
- Added a title screen for `FLOOR 13` with subtitle and start prompt.
- Start input: Enter or Space on keyboard; controller A.
- Added an elevator anomaly triggered when forward movement reaches 0.88.
- Event duration is about 1.8 seconds: elevator/door opens, red overlay, warning text, screen shake, and a low synthesized tone.
- Event resets the forward position to 0.38 after the scare, allowing continued play.

## Limitations
- This remains an SDL2 corridor pseudo-3D prototype, not a full 3D game.
- Font glyph coverage is limited; title/prompt were kept within currently supported characters.
- Stage 9 changes have not been compiled or run in this environment.
- PS4 OpenOrbis build and PKG are still not validated.
