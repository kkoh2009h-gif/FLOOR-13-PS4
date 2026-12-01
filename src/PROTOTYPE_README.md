# FLOOR 13 — Corridor Prototype v3 (Audio)

The SDL2 corridor mock-up now includes procedural audio using SDL's audio callback. No audio files are bundled.

## Controls
- W / Up: forward
- S / Down: backward
- A / Left, D / Right: strafe
- Left stick: movement
- Right stick: look
- F / Square (X): flashlight
- E / Cross (A): door interact (requires proximity)
- N / Triangle (Y): clue overlay (requires proximity)
- Esc / Circle (B): exit

## Added in v3
- Generated footsteps while moving (simple square-wave pulse cadence)
- Flashlight toggle click tone
- Door open/close low tone
- Brief red overlay scare effect when closing door

## Limitations
Audio is intentionally basic synthesized tones, not realistic recorded sound. The scene remains a 2D perspective mock-up with movement represented by drawing shifts and size changes, not a true 3D camera/physics. The clue overlay uses placeholder bars instead of readable text. No PS4 build or PKG is validated yet.
