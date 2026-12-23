#pragma once

#include "types.h"

// One function of the exception table; bit 0 of mSizeFlags: the frame data follows the entry.
typedef struct UnwindEntry {
    /* 00 */ u32 mFunction;
    /* 04 */ u32 mSizeFlags;
    /* 08 */ u32 mData;
} UnwindEntry;

typedef struct CatchBlock {
    /* 00 */ u32 mTypeName;
    /* 04 */ u32 mCodeOffset;
    /* 08 */ s32 mRecordOffset;
} CatchBlock;

typedef struct UnwindInfo {
    /* 00 */ u32 mFunction;
    /* 04 */ u8 *mFrameHeader;
    /* 08 */ u8 *mAction;
    /* 0c */ UnwindEntry *mTableStart;
    /* 10 */ UnwindEntry *mTableEnd;
    /* 14 */ u32 mUnk_14;
} UnwindInfo;

typedef struct FrameInfo {
    /* 00 */ u32 mRegisters[16];
    /* 40 */ u32 mUnk_40;
    /* 44 */ u32 mFrameSize;
    /* 48 */ u32 mFramePointerOffset;
    /* 4c */ u16 mSavedRegisters;
    /* 4e */ u8 mHasSavedArgs;
    /* 4f */ u8 mHasFramePointer;
    /* 50 */ u8 mFrameInLowRegister;
} FrameInfo;

typedef struct ThrowState {
    /* 00 */ const u8 *mTypeName;
    /* 04 */ u8 *mObject;
    /* 08 */ void (*mDestructor)(void *, s32);
    /* 0c */ struct CatchRecord *mCatchRecord;
    /* 10 */ u32 mReturnAddress;
    /* 14 */ u8 *mStackPointer;
    /* 18 */ u8 *mFramePointer;
    /* 1c */ FrameInfo mFrame;
} ThrowState;

typedef struct UnwindWalk {
    /* 00 */ UnwindInfo mInfo;
    /* 18 */ ThrowState mState;
} UnwindWalk;

#define FORMAT_MAX_LENGTH 0x1fd
#define FORMAT_SPEC_INVALID 0xff
#define FORMAT_FLOAT_DEFAULT_PRECISION 6
#define FORMAT_HEX_FLOAT_DEFAULT_PRECISION 0xd
#define FORMAT_POINTER_DIGITS 8
#define SCAN_SPEC_INVALID 0xff
#define FORMAT_WIDE_MAX_LENGTH 0x1fd
#define FORMAT_WIDE_SPEC_INVALID 0xffff
#define FORMAT_WIDE_FLOAT_DEFAULT_PRECISION 6
#define FORMAT_WIDE_POINTER_DIGITS 8
#define va_start(ap, parm) ((ap) = (va_list) (((unsigned) &(parm) & ~3) + 4))
#define offsetof(type, member) ((size_t) & ((type *) 0)->member)

#ifdef __cplusplus
extern "C" {
#endif

u8 GetCurrentCode(UnwindWalk *walk);

#ifdef __cplusplus
}
#endif
