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
    CTRDGModuleInfo *moduleInfo;

    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    return moduleInfo->mIsAgbCartridge;
}

u32 GetAgbIdWord(void) {
    u32 idWord;

    idWord = 0;
    if (CTRDG_IsExisting() != 0) {
        idWord = ReadAgbIdWord();
    }
    return idWord;
}

u32 ReadAgbIdWord(void) {
    u32 idWord;
    CTRDGModuleInfo *moduleInfo;

    idWord = 0;
    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
        idWord = moduleInfo->mIdWord;
    }
    return idWord;
}

u16 GetAgbMakerCode(void) {
    u16 makerCode;

    makerCode = 0;
    if (CTRDG_IsExisting() != 0) {
        makerCode = ReadAgbMakerCode();
    }
    return makerCode;
}

u16 ReadAgbMakerCode(void) {
    u16 makerCode;
    CTRDGModuleInfo *moduleInfo;

    makerCode = 0;
    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (CTRDGi_IsAgbCartridgeAtInit() != 0) {
        makerCode = moduleInfo->mMakerCode;
    }
    return makerCode;
}
