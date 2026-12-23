# Building

## Requirements
- Linux (the build runs the Windows compiler through wibo)
- Python 3 with `pyelftools`
- Ninja and Git
- CMake, clang, lld and libclang for building `wibo`
- Rust (`cargo`) for building `dsd`
- ARM binutils (`arm-none-eabi-objdump`, `arm-none-eabi-objcopy`, `arm-none-eabi-c++filt`; Debian/Ubuntu
  `binutils-arm-none-eabi`) for `probe_compilers.py --show`, `reorder_functions.py`, `mark_data.py` and reading
  disassembly

## Steps
1. Put your ROM at the path [extract/README.md](extract/README.md) gives and check its SHA-1.
2. Build the pinned `wibo` (the compiler needs Windows' 53-bit x87 precision for some switch statements; see the
   script) and the patched `dsd` (the standard release cannot read this repository's configuration):
   ```shell
   tools/build_wibo.sh
   tools/build_dsd.sh
   ```
3. Generate the build script and build:
   ```shell
   python3 tools/configure.py
   ninja
   ```
   The first run downloads the CodeWarrior compilers into `tools/`, extracts the ROM, splits it into
   objects, links it and checks the result against `pokeranger_usa.sha1`. objdiff is downloaded the first time a
   target needs it (`ninja report`, `ninja objdiff`).
4. Enable the repository hooks (the pre-push hook checks that the progress graph matches the current build):
   ```shell
   git config core.hooksPath .githooks
   ```

## Matching The Header
Optional: put your own ARM7 BIOS dump at `arm7_bios.bin` in the repository root and `dsd` writes the header field at
0x6C itself. Without it, `tools/fix_header.py` writes your base ROM's value there and recomputes the header checksum.
Either way the ROM matches.

## Useful Targets
| Command | Result |
| --- | --- |
| `ninja` | Build the ROM and verify its SHA-1 |
| `ninja objdiff` | Write `objdiff.json` for the objdiff GUI |
| `ninja report` | Write `build/usa/report.json` (matching progress) |
| `ninja check` | SHA-1 plus the symbol check |
| `ninja dis` | Disassembly for reading, in `build/usa/asm/` (never committed) |
