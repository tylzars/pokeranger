#include "code_020cbea0.h"
#include "code_020caef8.h"

extern FSArchive fsi_arc_rom;

// Copies the ROM archive tables into the given memory.
u32 FS_TryLoadTable(u32 mem, u32 size) {
    return func_020cb0a4(&fsi_arc_rom, mem, size);
}
