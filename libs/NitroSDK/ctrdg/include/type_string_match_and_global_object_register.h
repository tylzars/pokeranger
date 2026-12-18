#pragma once

#include "types.h"

typedef struct Unk020da984 {
    /* 00 */ struct Unk020da984 *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
} Unk020da984;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk020da984 *gGlobalDestructorChain;

void __register_global_object(u32 a, u32 b, Unk020da984 *c);

#ifdef __cplusplus
}
#endif
