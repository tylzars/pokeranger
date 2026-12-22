#include "main/code_020b62ac.h"
#include "main/code_020b5504.h"
#include "main/code_02001184.h"

#pragma thumb off

void InitVramRef(Unk020b5504B *ref, Unk020b5214B *block) {
    ref->mUnk_04 = block;
    ref->mUnk_00 = 0;
    ref->mUnk_0c = NULL;
    ref->mUnk_08 = NULL;
    ref->mUnk_10 = 0;
}

u32 func_020b64cc(Unk020b5504B *ref) {
    if (ref->mUnk_00 < 0xffff) {
        ref->mUnk_00 = ref->mUnk_00 + 1;
    }
    return ref->mUnk_00;
}

u32 RemoveVramRefUse(Unk020b5504B *ref) {
    if (ref->mUnk_00 != 0) {
        ref->mUnk_00 = ref->mUnk_00 - 1;
    }
    return ref->mUnk_00;
}

void func_020b6494(Unk020b6494 *handle) {
    handle->mUnk_00 = 0;
    handle->mUnk_04 = NULL;
    handle->mUnk_08 = NULL;
    handle->mUnk_00 = handle->mUnk_00 | 1;
}
#pragma thumb on

#pragma thumb off

Unk02007558 *func_020b6480(Unk02007558 *handle) {
    func_020b6468(handle);
    return handle;
}
#pragma thumb on

#pragma thumb off

void func_020b6468(Unk02007558 *handle) {
    func_020b641c((Unk020b6494 *) handle);
    func_020b63d0((Unk020b6494 *) handle);
}
#pragma thumb on

#pragma thumb off

void func_020b641c(Unk020b6494 *handle) {
    if (handle->mUnk_04 == NULL) {
        return;
    }
    if (RemoveVramRefUse(handle->mUnk_04) == 0) {
        ReleaseTextureRef(data_020f5004, handle->mUnk_04);
    }
    handle->mUnk_04 = NULL;
    handle->mUnk_00 &= ~4;
}
#pragma thumb on

#pragma thumb off

void func_020b63d0(Unk020b6494 *handle) {
    if (handle->mUnk_08 == NULL) {
        return;
    }
    if (RemoveVramRefUse(handle->mUnk_08) == 0) {
        ReleasePaletteRef(data_020f5004, handle->mUnk_08);
    }
    handle->mUnk_08 = NULL;
    handle->mUnk_00 &= ~8;
}
#pragma thumb on

#pragma thumb off

u32 func_020b63b8(Unk020b63a0 *handle) {
    Unk020b5504B *ref = handle->mUnk_04;
    if (ref != NULL) {
        return ref->mUnk_04->mUnk_00;
    }
    return 0;
}

u32 func_020b63a0(Unk020b63a0 *handle) {
    Unk020b5504B *ref = handle->mUnk_08;
    if (ref != NULL) {
        return ref->mUnk_04->mUnk_00;
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

u32 func_020b62ac(Unk020b62ac *handle, u32 textureSize, u32 paletteSize) {
    Unk020b5504B *ref;
    if ((handle->mUnk_00 & 0x20) == 0) {
        if (paletteSize > 0x80) {
            paletteSize = 0x80;
        }
    }
    func_020b6468((Unk02007558 *) handle);
    if (textureSize != 0 && handle->mUnk_04 == NULL) {
        if ((handle->mUnk_00 & 1) != 0) {
            ref = func_020b5958(data_020f5004, textureSize);
        } else {
            ref = func_020b589c(data_020f5004, textureSize);
        }
        if (ref == NULL) {
            return FALSE;
        }
        handle->mUnk_04 = ref;
        func_020b64cc(ref);
    }
    if (paletteSize != 0 && handle->mUnk_08 == NULL) {
        if ((handle->mUnk_00 & 1) != 0) {
            ref = func_020b578c(data_020f5004, paletteSize);
        } else {
            ref = func_020b56d0(data_020f5004, paletteSize);
        }
        if (ref == NULL) {
            return FALSE;
        }
        handle->mUnk_08 = ref;
        func_020b64cc(ref);
    }
    handle->mUnk_00 |= 2;
    return TRUE;
}
#pragma thumb on
