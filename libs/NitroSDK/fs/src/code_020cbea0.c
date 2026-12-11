#include "code_020cbea0.h"

extern FSArchive fsi_arc_rom;
u32 func_020cb0a4(FSArchive *archive, u32 mem, u32 maxSize);

// Copies the ROM archive tables into the given memory.
u32 FS_TryLoadTable(u32 mem, u32 size) {
    return func_020cb0a4(&fsi_arc_rom, mem, size);
}
