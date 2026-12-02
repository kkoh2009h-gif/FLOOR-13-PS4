# Source

The current gameplay prototype is in `corridor_prototype.c`.

## Runtime status
- SDL2 desktop prototype (2D perspective corridor mock-up).
- Includes flashlight, synthesized audio, corridor events, Watcher chase, blackout, and false exit.
- Not a true 3D renderer and not yet ported to PS4.

The PS4 toolchain preflight workflow is in `.github/workflows/ps4-preflight.yml`. It currently validates that its setup steps execute; it does not compile the game or create a PKG.
