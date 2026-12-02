# Build Notes

## Confirmed status
- Source prototype: `src/corridor_prototype.c`, SDL2 desktop mock-up.
- GitHub Actions desktop SDL2 compile smoke check exists in `.github/workflows/sdl2-source-check.yml`.
- PS4 preflight workflow exists in `.github/workflows/ps4-preflight.yml`.
- Latest PS4 preflight run **completed successfully** (setup, SDL2 archive download/extraction, and toolchain-container step execution).

## What this success does and does not mean
The successful preflight is only a setup check. It does **not** prove the PS4 compiler is installed correctly for the source, does not compile `corridor_prototype.c` for PS4, and does not create `eboot.bin` or a PKG.

## Remaining path to a real PS4 package
1. Inspect the actual SDL2 PS4 archive structure and identify usable headers and libraries.
2. Port/validate the SDL prototype against the PS4 SDL2 build and OpenOrbis SDK.
3. Compile and link for the PS4 target.
4. Create package metadata and project structure (including `param.sfo` and assets).
5. Generate executable and package with verified OpenOrbis/LibOrbisPkg tooling.
6. Upload a PKG artifact from GitHub Actions and test installation/runtime on console.

No playable PS4 PKG is confirmed yet.
