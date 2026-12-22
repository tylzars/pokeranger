#include "overlay_rom_loader.h"
#include "code_020cbf14.h"

extern u32 is_init;

void FS_Init(u32 dmaNo) {
    if (is_init != 0) {
        return;
    }
    is_init = 1;
    FSi_InitRom(dmaNo);
}
