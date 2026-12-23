#include "main/code_02007610.h"
#include "main/code_02007818.h"

#pragma thumb on

s32 func_020077b8(CharacterHandle *a) {
    return a->mCharacter->vfunc_44();
}

s32 func_020077a8(CharacterHandle *a) {
    return a->mCharacter->vfunc_48();
}

void func_02007794(CharacterHandle *a) {
    a->mCharacter->vfunc_84();
}

void func_02007784(CharacterHandle *a, s32 b, s32 c) {
    a->mCharacter->vfunc_4c(b, c);
}

s32 func_02007774(CharacterHandle *a) {
    return a->mCharacter->vfunc_50();
}

void func_02007764(CharacterHandle *a) {
    a->mCharacter->vfunc_54();
}

void func_02007754(CharacterHandle *a) {
    a->mCharacter->vfunc_58();
}

void func_02007748(CharacterHandle *a, s32 b, s32 c, s32 d) {
    a->mCharacter->vfunc_6c(b, c, d);
}

s32 func_02007738(CharacterHandle *a) {
    return a->mCharacter->vfunc_60();
}

s32 func_02007728(CharacterHandle *a) {
    return a->mCharacter->vfunc_64();
}

void func_02007718(CharacterHandle *a) {
    a->mCharacter->vfunc_70();
}

s32 func_02007708(CharacterHandle *a) {
    return a->mCharacter->vfunc_78();
}

s32 func_020076f8(CharacterHandle *a) {
    return a->mCharacter->vfunc_30();
}

void func_020076c0(CharacterHandle *a, s32 b) {
    if (IsCharacterHandleValid(a) != 0) {
        Unk02003260A *p = a->mCharacter;
        if (b != 0) {
            p->mUnk_418 |= 0x20;
        } else {
            p->mUnk_418 &= ~0x20;
        }
    }
}

void func_02007688(CharacterHandle *a, s32 b) {
    if (IsCharacterHandleValid(a) != 0) {
        Unk02003260A *p = a->mCharacter;
        if (b != 0) {
            p->mUnk_418 |= 0x40;
        } else {
            p->mUnk_418 &= ~0x40;
        }
    }
}

void func_02007650(CharacterHandle *a, s32 b) {
    if (IsCharacterHandleValid(a) != 0) {
        Unk02003260A *p = a->mCharacter;
        if (b != 0) {
            p->mUnk_418 |= 0x80;
        } else {
            p->mUnk_418 &= ~0x80;
        }
    }
}

void func_02007634(CharacterHandle *a, s32 b) {
    if (IsCharacterHandleValid(a) != 0) {
        a->mCharacter->mUnk_34 = b;
    }
}

BOOL func_02007610(CharacterHandle *a) {
    if (IsCharacterHandleValid(a) == 0 || a->mCharacter->vfunc_b0() != 0) {
        return TRUE;
    }
    return FALSE;
}
