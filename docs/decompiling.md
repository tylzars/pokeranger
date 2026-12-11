# Decompiling Notes
Compiler versions and flags: [compiler.md](compiler.md).

## Workflow
- Read the function in the disassembly (`ninja dis` writes it to build/usa/asm/), write it as C or C++ in its unit and
  compile it with the project's compiler and flags until the bytes match.
- tools/probe_compilers.py compares one function or a whole unit: mark each function with
  `// PROBE: <symbol> <module> <address>`, then `probe_compilers.py probe.c --unit <source path> --show` probes with
  the compiler and flags the build uses for that path.
- `ninja report` writes build/usa/report.json; tools/unmatched.py lists the functions that do not match yet, and their
  `// non-matching:` comments say what still differs.
- A file defines its functions in descending address order (functions come out in reverse definition order).
  `tools/reorder_functions.py <unit> [--write]` puts them in that order.

## Units
- A unit is one source file with its address ranges (.text and its data sections) in the module's delinks.txt under
  config/usa/arm9/.
- A .text range starts at a function and is 4-byte aligned at both ends; tools/check_units.py checks every range
  against the functions and the compiled object (run `ninja report` first).
- Data ranges in delinks.txt are written by `tools/data_ranges.py <unit> --write`. Edits the unit ranges cannot
  express go in config/usa/arm9/lcf_edits.txt; tools/lcf_force_active.py lists the kinds.
- tools/link_check.py says per unit whether it can link; tools/try_link.py links matching units in batches and keeps
  those that leave the ROM matching; tools/mark_complete.py adds or removes a unit's `complete` line.

## Placeholders
- func_<addr>, func_ov<NNN>_<addr>: functions; data_<addr>: data; Unk<addr> and UnkStruct_<addr>: structs and
  classes; mUnk_<offset>: members.
