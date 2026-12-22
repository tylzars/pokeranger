#pragma once

#include "types.h"
#include "sound_archive_load.h"

typedef struct SyncReadParam {
    /* 00 */ FSArchive *mArc;
    /* 04 */ u32 mPos;
} SyncReadParam;

struct FSDirEntry {
    /* 00 */ FileCommandData mUnk_00;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ u8 mUnk_14[0x80];
};

// An FSFile up to mResult; func_020ca5c8 keeps one on its stack.
typedef struct Unk020ca5c8A {
    /* 00 */ FSFileLink mLink;
    /* 08 */ FSArchive *mArc;
    /* 0c */ u32 mStat;
    /* 10 */ u32 mCommand;
    /* 14 */ s32 mError;
    /* 18 */ u32 mQueue;
    /* 1c */ FileCommandData mProp;
    /* 28 */ u32 mPosition;
    /* 2c */ FileCommandData mArg;
    /* 38 */ const u8 *mPath;
    /* 3c */ u32 mFindDirectory;
    /* 40 */ FileCommandData *mResult;
} Unk020ca5c8A;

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
void func_020cadf0(SyncReadParam *ctx, void *dst, u32 len);

#ifdef __cplusplus
}
#endif
