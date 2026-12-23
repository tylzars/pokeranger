#pragma once

#include "types.h"

typedef struct Unk020d93dc {
    /* 00 */ void *mObject;
    /* 04 */ u8 mTypeName[4];
    /* 08 */ void (*mDestructor)(void *a, s32 b);
} Unk020d93dc;

extern "C" void __end__catch(Unk020d93dc *p);
