#pragma once

#include "types.h"

typedef struct Unk020da588 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
} Unk020da588;

typedef struct Unk020da588B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 *mUnk_08;
    /* 0c */ Unk020da588 *mUnk_0c;
    /* 10 */ Unk020da588 *mUnk_10;
    /* 14 */ u32 mUnk_14;
} Unk020da588B;

typedef struct Unk020da588C {
    /* 00 */ u32 mUnk_00[16];
    /* 40 */ u32 mUnk_40;
    /* 44 */ u32 mUnk_44;
    /* 48 */ u32 mUnk_48;
    /* 4c */ u16 mUnk_4c;
    /* 4e */ u8 mUnk_4e;
    /* 4f */ u8 mUnk_4f;
    /* 50 */ u8 mUnk_50;
} Unk020da588C;

typedef struct Unk020da588D {
    /* 00 */ const u8 *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ void (*mUnk_08)(s32, s32);
    /* 0c */ struct CatchRecord *mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ u8 *mUnk_14;
    /* 18 */ u8 *mUnk_18;
    /* 1c */ Unk020da588C mUnk_1c;
} Unk020da588D;

typedef struct Unk020da588E {
    /* 00 */ Unk020da588B mUnk_00;
    /* 18 */ Unk020da588D mUnk_18;
} Unk020da588E;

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

u8 GetCurrentCode(Unk020da588E *a);

#ifdef __cplusplus
}
#endif
