# FLOOR 13 Technical Direction

## Initial rendering/runtime choice
Use SDL2 on the OpenOrbis PS4 toolchain for the first prototype. The OpenOrbis toolchain includes an SDL2 sample, which makes this a more realistic starting point than designing a custom graphics stack immediately.

## Prototype milestones
1. Build and verify an SDL2 sample package before adding gameplay.
2. Create a 2D corridor prototype using a fixed camera and textured walls as a performance/compatibility test.
3. Add player movement, collision, flashlight overlay, and interaction prompt.
4. Add ambient audio and one story note.
5. Only after the above is verified on hardware, evaluate 3D rendering options.

## Constraints
- No playable build or PKG is confirmed at this stage.
- Hardware testing is required; GitHub Actions can build only after a reproducible toolchain setup is established.
- Prefer a small, testable slice and original/licensed assets.
