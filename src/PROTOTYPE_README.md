# FLOOR 13 — Corridor Prototype v2

This version upgrades the corridor mock-up from a static scene to a movement-responsive prototype.

## Controls
- W / Up: move forward toward the hallway door
- S / Down: move backward
- A / Left and D / Right: move laterally
- Right stick: camera look (horizontal/vertical)
- F: flashlight toggle
- E: door toggle (only when close enough)
- N: inspect note (only when close enough)
- Esc: quit

## DualShock mapping
- Left stick: move
- Right stick: look
- Cross (A): interact with door
- Square (X): flashlight
- Triangle (Y): clue/note overlay
- Circle (B): exit

## Prototype limitations
Movement is represented by shifting the corridor drawing; it is not a true 3D camera or physics system. The note panel contains placeholder lines rather than readable text. The door interaction is distance-gated and a brief red overlay is used as a simple scare effect. No audio, enemy AI, assets, PS4 build, or PKG is included or verified.

## Build status
This is SDL2 source. The GitHub Actions workflow is a host-side compile check, not a PS4 build.
