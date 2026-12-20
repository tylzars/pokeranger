#pragma once

#include "types.h"
#include "sound_archive_load.h"

typedef struct Unk020ca5c8 {
    /* 00 */ FSArchive *mUnk_00;
    /* 04 */ u32 mUnk_04;
} Unk020ca5c8;

struct FSDirEntry {
    /* 00 */ FileCommandData mUnk_00;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ u8 mUnk_14[0x80];
};

#ifdef __cplusplus
extern "C" {
#endif

s32 func_020ca5c8(FSFile *file);
s32 func_020ca988(FSFile *file);
s32 func_020caba4(FSFile *file);
s32 func_020cacb4(FSFile *file);
s32 func_020cad4c(FSFile *file);
s32 func_020cad84(FSFile *file);
s32 func_020cadbc(FSFile *file, u32 index);
void func_020cadf0(Unk020ca5c8 *ctx, void *dst, u32 len);

#ifdef __cplusplus
}
#endif
