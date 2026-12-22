#include "code_020d2668.h"

s32 IsAgbCartridgeExisting(void) {
    if (CTRDG_IsExisting() != 0) {
        if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
            return 1;
        }
    }
    return 0;
}

BOOL CTRDGi_IsAgbCartridgeAtInit(void) {
    CTRDGModuleInfo *m;

    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    return m->mIsAgbCartridge;
}

u32 GetAgbIdWord(void) {
    u32 r;

    r = 0;
    if (CTRDG_IsExisting() != 0) {
        r = ReadAgbIdWord();
    }
    return r;
}

u32 ReadAgbIdWord(void) {
    u32 r;
    CTRDGModuleInfo *m;

    r = 0;
    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
        r = m->mIdWord;
    }
    return r;
}

u16 GetAgbMakerCode(void) {
    u16 r;

    r = 0;
    if (CTRDG_IsExisting() != 0) {
        r = ReadAgbMakerCode();
    }
    return r;
}

u16 ReadAgbMakerCode(void) {
    u16 r;
    CTRDGModuleInfo *m;

    r = 0;
    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
        r = m->mMakerCode;
    }
    return r;
}
