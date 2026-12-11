#include "overlay_rom_loader.h"

extern u32 is_init;
void FSi_InitRom(u32 dmaNo);

void FS_Init(u32 dmaNo) {
    if (is_init != 0) {
        return;
    }
    is_init = 1;
    FSi_InitRom(dmaNo);
}
