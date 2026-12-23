# Compiler

## Result
- Game code (main and overlays): CodeWarrior for DS 1.2 sp3, `-O4,s`; Thumb (`-thumb` for `src/`), some ARM.
- Library code (`libs/`): CodeWarrior for DS 1.2 base, `-O4,p`, ARM; the C library in `libs/msl/` is 1.2 sp3.
- Common flags: `tools/project.py` CC_FLAGS. Flags not listed under Evidence are unverified.

## Evidence
- Family: 1129 Thumb functions (837 in main, 292 in overlays) push an odd number of registers and then pad the frame
  with `sub sp, #4`; no function pads by pushing r3. That frame padding is 1.2 codegen; 2.0 pushes r3 instead.
- Game code, 7 Thumb functions in main and overlay 2 (ModeMgr::PickLineupPokemon, ModeMgr::RequestMenuOpen,
  GetSegmentPosition, SetCharacterOrangeOutline, the TableStorage<Com> destructor, ModeField::RequestMapChangeByEntry,
  ModeField::AddMessagePair), one file, `-inline on,noauto` unless stated:
  - `-O4,s`, `-O3,s`, `-O2`, and `-O4,s -inline auto`: 1.2 sp3 and sp4 7/7; 1.2 base, b56, sp2, sp2p3 0/7; every 2.0
    and DSi build 0/7.
  - `-O4,p`: 1.2 sp3 and sp4 2/7; every other build 0/7.
- ARM game code, 6 functions in main and overlay 8 (StaffrollGlyph::StaffrollGlyph, QueueStaffrollBack,
  SetObjReverseParts, GetMapTerrainCaptureMapId, CreateMode of the check system mode's Factory,
  ObjLink<Pokemon>::IsLinked), `-inline on,noauto`:
  - `-O4,s` and `-O2`: 1.2 sp3 and sp4 6/6; 1.2 base, sp2, sp2p3 3/6; 1.2 b56 2/6; every 2.0 and DSi build 1/6.
  - `-O4,p`: 1.2 sp3 and sp4 5/6 (CreateMode differs).
  - An ARM game file is built without `-thumb` (an empty `PATH_ADD_FLAGS` entry, or `#pragma thumb off`).
- Library code, 6 ARM functions in main from the GX and FX modules (G3X_SetClearColor, G2S_GetBG2CharPtr,
  FX_GetDivResult, VEC_CrossProduct, GX_VBlankIntr, G3X_GetMtxStackLevelPV):
  - `-O4,p` and `-O4,s`: 1.2 base, b56, sp2, sp2p3 6/6; 1.2 sp3 and sp4 5/6 (VEC_CrossProduct 4 bytes shorter).
  - `-O2`: every 1.2 build 5/6 (VEC_CrossProduct differs).
  - `-O4,p`: every 2.0 build 0/6.
- Library code in `libs/` (219 functions in 18 modules of main and ITCM, from OS, FX, GX, file system, sound,
  wireless and others) builds to its bytes and links with 1.2 base `-O4,p`.
- `-str reuse` for all code: 156 strings that one game file uses several times are in the ROM once; the 4 that one file
  has twice (`capture_line.cpp`, `map_data.cpp`) belong to inline functions, which give the same data with
  either setting.
  Library code: `libs/msl/src/double_to_decimal_digits.c` only builds to its bytes with it, and no
  other library file changes.
- Game code is C++: Thumb static initializers in main construct global objects and register their destructors.

## Not Separated
- 1.2 sp3 vs sp4 for game code: sp3 is used until a function separates them.
- 1.2 base vs b56, sp2, sp2p3 for library code: base is used.
- `-O4,s` vs `-O3,s` vs `-O2` for game code; `-O4,p` vs `-O4,s` for the probed library functions (`-O4,p` is used).
- `-inline on,noauto` vs `-inline auto` (no probed function makes a same-file call).

## Open
- Library functions not yet in `libs/` are not checked against 1.2 base.

## Method
- Small functions are written as plain C or C++ and compiled with every installed build and flag set; a function
  matches when its bytes equal the ROM's with only relocated words masked (`tools/probe_compilers.py`).
- A miss that every build shares is a spelling of the probe, not a compiler signal, and is rewritten before counting.
