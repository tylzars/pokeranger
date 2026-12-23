#include "main/code_02007610.h"
#include "main/code_02007818.h"

#pragma thumb on

s32 func_020077b8(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_44();
}

s32 func_020077a8(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_48();
}

void func_02007794(CharacterHandle *handle) {
    handle->mCharacter->vfunc_84();
}

void func_02007784(CharacterHandle *handle, s32 b, s32 c) {
    handle->mCharacter->vfunc_4c(b, c);
}

s32 func_02007774(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_50();
}

void func_02007764(CharacterHandle *handle) {
    handle->mCharacter->vfunc_54();
}

void func_02007754(CharacterHandle *handle) {
    handle->mCharacter->vfunc_58();
}

void func_02007748(CharacterHandle *handle, s32 b, s32 c, s32 d) {
    handle->mCharacter->vfunc_6c(b, c, d);
}

s32 func_02007738(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_60();
}

s32 func_02007728(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_64();
}

void func_02007718(CharacterHandle *handle) {
    handle->mCharacter->vfunc_70();
}

s32 func_02007708(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_78();
}

s32 func_020076f8(CharacterHandle *handle) {
    return handle->mCharacter->vfunc_30();
}

void SetCharacterKindOutline(CharacterHandle *handle, s32 enable) {
    if (IsCharacterHandleValid(handle) != 0) {
        Unk02003260A *character = handle->mCharacter;
        if (enable != 0) {
            character->mUnk_418 |= 0x20;
        } else {
            character->mUnk_418 &= ~0x20;
        }
    }
}

void SetCharacterCyanOutline(CharacterHandle *handle, s32 enable) {
    if (IsCharacterHandleValid(handle) != 0) {
        Unk02003260A *character = handle->mCharacter;
        if (enable != 0) {
            character->mUnk_418 |= 0x40;
        } else {
            character->mUnk_418 &= ~0x40;
        }
    }
}

void SetCharacterOrangeOutline(CharacterHandle *handle, s32 enable) {
    if (IsCharacterHandleValid(handle) != 0) {
        Unk02003260A *character = handle->mCharacter;
        if (enable != 0) {
            character->mUnk_418 |= 0x80;
        } else {
            character->mUnk_418 &= ~0x80;
        }
    }
}

void func_02007634(CharacterHandle *handle, s32 b) {
    if (IsCharacterHandleValid(handle) != 0) {
        handle->mCharacter->mUnk_34 = b;
    }
}

// An invalid handle counts as done
BOOL IsCharacterControlDone(CharacterHandle *handle) {
    if (IsCharacterHandleValid(handle) == 0 || handle->mCharacter->vfunc_b0() != 0) {
        return TRUE;
    }
    return FALSE;
}
