# Build Notes

## Current status
- Desktop prototype: SDL2-based source in `src/`.
- PS4 preparation: `.github/workflows/ps4-preflight.yml` downloads the OpenOrbis SDL2 PS4 release and inspects its archive and toolchain.
- This workflow is a **preflight only**: it does not compile the game, create `eboot.bin`, or produce a PKG.

## Next steps to reach a real PS4 package
1. Confirm the downloaded SDL2 release archive's actual folder structure, headers, and libraries in the Actions log.
2. Build SDL2-linked source with PS4 target flags and validate the linker dependencies.
3. Add PS4 package metadata (`param.sfo`, icon, GP4 project structure).
4. Generate `eboot.bin` / fake SELF with OpenOrbis tools.
5. Build the PKG with LibOrbisPkg and upload it as a GitHub Actions artifact.
6. Test installation and runtime on a compatible PS4 homebrew environment.

No playable PS4 PKG is confirmed yet.
