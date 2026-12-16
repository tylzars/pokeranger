#pragma once

#include "types.h"

typedef struct Unk020c6d00B {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ struct Unk020c6d00B *mUnk_0c;
    /* 10 */ struct Unk020c6d00B *mUnk_10;
} Unk020c6d00B;

typedef struct Unk020c6d00 {
    /* 00 */ u8 pad_00[0x7c];
    /* 7c */ Unk020c6d00B *mUnk_7c;
    /* 80 */ Unk020c6d00B *mUnk_80;
} Unk020c6d00;

#ifdef __cplusplus
extern "C" {
#endif

Unk020c6d00B *func_020c6d00(Unk020c6d00 *a);
void func_020c6d28(Unk020c6d00 *a, Unk020c6d00B *b);
void func_020c6d4c(Unk020c6d00 *a, Unk020c6d00B *b);

#ifdef __cplusplus
}
#endif
