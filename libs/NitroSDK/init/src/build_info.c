#include "build_info.h"

// The block list: it follows the static data in the image.
extern u8 data_020f8e60[];
extern u8 data_020f8e78[];
extern u8 ARM9_BSS_START[];

// End of the .bss, the end of the range the startup code clears.
#define ARM9_BSS_END 0x020fa3a0

#pragma define_section INIT_TEXT ".text"                                                                               \
                                 ".bss" abs32 RWX
#pragma section INIT_TEXT begin

BuildInfoLayout BuildInfo = {
    data_020f8e60, data_020f8e78, ARM9_BSS_START, ARM9_BSS_START,          (void *) ARM9_BSS_END, 0,
    0x02027533,    0xdec00621,    0x2106c0de,     "[SDK+NINTENDO:BACKUP]",
};

#pragma section INIT_TEXT end
