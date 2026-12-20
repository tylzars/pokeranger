#pragma once

#include "types.h"
#include "linked_list_ops.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

void func_020bf8c4(void *a);

#ifdef __cplusplus
}
#endif
struct Unk020f5ab0 {
    /* 000 */ OSThread mUnk_00;
    /* 094 */ u8 pad_94[0x494 - 0x94];
    /* 494 */ u16 mUnk_494;
    /* 496 */ u8 pad_496[2];
    /* 498 */ OSMutex mUnk_498;
    /* 4ac */ NNSFndList mUnk_4ac;
};
typedef struct Unk020f5ab0 Unk020f5ab0;
