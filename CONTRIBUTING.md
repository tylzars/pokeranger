# Contributing

## Layout
| Path | Contents |
| --- | --- |
| `config/usa/` | `dsd` configuration per module: symbols, relocations and file boundaries (`delinks.txt`) |
| `src/<Area>/` | Game code, one folder per subject (`Player`, `Map`, `Effect`), main and overlays alike |
| `src/main/` | Startup code and BIOS calls in assembly |
| `include/` | Shared headers (`types.h`, `registers.h`) and the game headers, mirroring `src/` |
| `libs/<name>/` | Library code, each with `src/` and `include/` (an SDK has one folder per module) |
| `tools/` | Build scripts and analysis tools; `tools/project.py` has the game's settings |
| `docs/` | Notes on the compiler and on decompiling |
| `progress/` | The progress graph and its history |
| `extract/`, `build/` | Your ROM, its extracted files and the build output (never committed) |

## Headers
- Each file's header declares what that file defines and the types it uses; a .c or .cpp includes its own header
  first.
- A declaration enters a header only when the code uses it.

## Naming
- Placeholders until a name is known: `func_<addr>`, `data_<addr>`, `Unk<addr>` and `UnkStruct_<addr>` types,
  `mUnk_<offset>` members.
- Members start with m and a capital letter.
- Files are named in snake_case for what they hold; a file's module is the `delinks.txt` that lists it.

## Adding A Translation Unit
- Write the functions in one new file, in descending address order (the compiler emits the last definition first).
- Add the file and its address range to the module's delinks.txt; a unit is marked complete once every function in
  it matches.

## Commits
- Plain subjects with an imperative verb that say what the commit changes, for example "Add main functions around
  0x02003260".

## Before Committing
- `ninja check` must pass.
- tools/check_calls.py, tools/check_protos.py, tools/check_signatures.py and tools/check_units.py report nothing.
