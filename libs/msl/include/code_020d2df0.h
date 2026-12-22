#pragma once

#include "types.h"
#include "print_memory_multibyte_write.h"
#include "sound_archive_load.h"

typedef struct FileLock {
    /* 00 */ OSMutex mMutex;
    /* 14 */ u8 pad_14[4];
} FileLock;

typedef struct LocaleTime {
    /* 00 */ char *mAmPm;
    /* 04 */ char *mDateTime;
    /* 08 */ char *mTime12;
    /* 0c */ char *mDate;
    /* 10 */ char *mTime;
    /* 14 */ char *mDayNames;
    /* 18 */ char *mMonthNames;
    /* 1c */ char *mUnk_1c;
} LocaleTime;

typedef struct LocaleCollate {
    /* 00 */ s32 mFirst;
    /* 04 */ s32 mCharCount;
    /* 08 */ void *mUnk_08;
    /* 0c */ u16 *mOrder;
} LocaleCollate;

typedef struct EncodingTable {
    /* 00 */ s32 (*mToWide)(u16 *a, const u8 *b, u32 c);
    /* 04 */ int (*mFromWide)(char *dst, u16 wc);
} EncodingTable;

typedef struct LocaleTables {
    /* 00 */ LocaleTime *mTime;
    /* 04 */ LocaleCollate *mSort;
    /* 08 */ EncodingTable *mEncoding;
} LocaleTables;

extern FileLock data_020f9f98[];
extern FILE data_020f11f0[];
extern FILE data_020f123c;
extern FILE data_020f1288;

#ifdef __cplusplus
extern "C" {
#endif

void ConvertNewlinesNop(u8 *a, u32 *b);
u32 FwriteBody(const u8 *source, u32 size, u32 count, FILE *file);
u32 func_020d30c0(const u8 *source, u32 size, u32 count, FILE *file);
s32 func_020d31f0(FILE *file);
u32 func_020d32d8(u8 *dest, const u16 *source, u32 limit);
u32 WideCharToBytes(u8 *dest, u16 wide);

#ifdef __cplusplus
}
#endif
