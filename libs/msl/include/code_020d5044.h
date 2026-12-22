#pragma once

#include "types.h"

typedef struct FmtSpec {
    /* 0x00 */ u8 mJustify;
    /* 0x01 */ u8 mSign;
    /* 0x02 */ u8 mHasPrecision;
    /* 0x03 */ u8 mAlt;
    /* 0x04 */ u8 mLen;
    /* 0x05 */ u8 mConv;
    /* 0x08 */ s32 mWidth;
    /* 0x0c */ s32 mPrec;
} FmtSpec;

extern const u16 gCharTypeFlags[128];

#ifdef __cplusplus
extern "C" {
#endif

u8 *ParseFormatSpec(u8 *format, u8 **args, FmtSpec *spec);

#ifdef __cplusplus
}
#endif
