#pragma once

#include "types.h"
#include "code_020c6950.h"
#include "sound_archive_load.h"

typedef struct Unk020cbf14 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
} Unk020cbf14;

static inline const CARDRomRegion *func_0206a820_inline1(void) {
    return (const CARDRomRegion *) 0x027ffe40;
}

static inline const CARDRomRegion *func_0206a820_inline2(void) {
    return (const CARDRomRegion *) 0x027ffe48;
}

#ifdef __cplusplus
extern "C" {
#endif

void FSi_InitRom(u32 dmaNo);

#ifdef __cplusplus
}
#endif

extern u32 is_init;
extern u32 fsi_card_lock_id;
extern u32 fsi_default_dma_no;
extern Unk020cbf14 fsi_ovt9;
extern Unk020cbf14 fsi_ovt7;
extern FSArchive fsi_arc_rom;
