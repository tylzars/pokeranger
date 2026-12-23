#include "main/code_020079d4.h"
#include "main/code_0200f410.h"

#pragma thumb off

// Per-frame passes over the characters of a list.
void UpdateMapCharacters(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mUnk_484) {
        character->vfunc_ac();
    }
    for (character = list->mCharacter; character != NULL; character = character->mUnk_484) {
        ((UnkStruct_02007bc4 *) character)->CollideWithHitAreas();
    }
    for (character = list->mCharacter; character != NULL; character = character->mUnk_484) {
        character->vfunc_108();
    }
}

void MoveMapCharacters(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mUnk_484) {
        character->vfunc_10c();
    }
}

void UpdateMapCharactersAfterMove(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mUnk_484) {
        UpdateCharacterAfterMove(character);
    }
}

void AnimateMapCharacters(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mUnk_484) {
        character->vfunc_114();
    }
}

void DrawMapCharacters(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mUnk_484) {
        character->vfunc_118();
    }
}

void DrawMapCharacterShadows(CharacterHandle *list) {
    Unk02003260A *character;
    for (character = list->mCharacter; character != NULL; character = character->mUnk_484) {
        DrawCharacterShadow(character);
    }
}

Unk02007048B **Player::func_020023fc() {
    return mUnk_574;
}

void Player::func_02002458(s32 a, s32 b, s32 c) {
    Vec3 v;
    v.x = a;
    v.y = b;
    v.z = c;
    func_02002474(&v);
}

void Player::func_020022f8(s32 a) {
    if (mUnk_48c != 1) {
        mUnk_558 = a;
    }
}

s32 Player::func_020022f4() {
    return mUnk_558;
}

s32 Player::func_020022f0() {
    return 0;
}

s32 Player::func_020022e4() {
    return mUnk_48c == 2 ? mUnk_560 : -1;
}

s32 Player::func_020022cc() {
    return 0;
}

s32 Player::func_020022a4() {
    return mUnk_48c == 1 ? (s32) mUnk_554 : mUnk_55a;
}

s32 Player::func_02002290() {
    return mUnk_48c == 1 ? 1 : 2;
}
