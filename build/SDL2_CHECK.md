# SDL2 Prototype Compile Check Workflow

The GitHub Actions workflow `.github/workflows/sdl2-source-check.yml` compiles the source on Ubuntu against desktop SDL2 headers.

This is a **desktop compiler smoke check only**. It is not a PS4 build, does not produce an ELF/SELF or PKG, and does not validate console runtime compatibility.

The PS4 preflight is separate and currently only validates setup steps.
