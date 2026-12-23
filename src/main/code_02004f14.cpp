#include "main/code_02004f14.h"
#include "main/code_02004f54.h"

#pragma thumb on

struct Unk02004f14A {
    u32 v;
    Unk02004f14A() {}
    ~Unk02004f14A() {}
};

void SetCondition4Effect(Character *character, int enabled) {
    Unk02004f14A unused;
    if (enabled) {
        if ((*(const u16 *) &character->mConditionFlags & 0x300) <= 0) {
            character->mConditionFlags |= 0x100;
            character->mCondition4Frames = 0;
        }
    } else {
        SetCondition4EffectHold(character, 0);
    }
}
