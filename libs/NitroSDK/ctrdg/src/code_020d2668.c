#include "code_020d2668.h"

s32 func_020d2720(void) {
    if (CTRDG_IsExisting() != 0) {
        if (func_020d2708() != 0) {
            return 1;
        }
    }
    return 0;
}

u8 func_020d2708(void) {
    CTRDGModuleInfo *m;

    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    return m->mIsAgbCartridge;
}

u32 func_020d26e0(void) {
    u32 r;

    r = 0;
    if (CTRDG_IsExisting() != 0) {
        r = func_020d26b8();
    }
    return r;
}

u32 func_020d26b8(void) {
    u32 r;
    CTRDGModuleInfo *m;

    r = 0;
    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (func_020d2708() != 0) {
        r = m->mIdWord;
    }
    return r;
}

u16 func_020d2690(void) {
    u16 r;

    r = 0;
    if (CTRDG_IsExisting() != 0) {
        r = func_020d2668();
    }
    return r;
}

u16 func_020d2668(void) {
    u16 r;
    CTRDGModuleInfo *m;

    r = 0;
    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (func_020d2708() != 0) {
        r = m->mMakerCode;
    }
    return r;
}
