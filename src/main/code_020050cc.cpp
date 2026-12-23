#include "main/code_02040018.h"
#include "main/code_020050cc.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206a390.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"

#pragma thumb on

void SetCondition8EffectHold(Unk02003260A *character, int enabled) {
    if (enabled) {
        if ((character->mUnk_41c & 8) == 0) {
            Vec3 offset;
            Vec3 position;
            Vec3 *characterPosition;
            Unk0206a318C effectHandle;
            character->mUnk_41c |= 8;
            character->mUnk_448 = 0;
            offset = character->vfunc_124();
            characterPosition = character->vfunc_130();
            position = *characterPosition;
            AddToVec(&position, &offset);
            SetEffectHandle(&effectHandle, SpawnEffect(&character->mUnk_2f8->mUnk_19b0, 0x7d, (Pokemon *) character,
                                                       &position, 0, 0, 0xffff, 0, 0, 6));
            character->mUnk_44c.mUnk_00 = effectHandle.mUnk_00;
            character->mUnk_44c.mUnk_04 = effectHandle.mUnk_04;
        }
    } else {
        character->mUnk_41c &= ~0xc;
        if (IsEffectAlive(&character->mUnk_44c) != 0) {
            StopEffect(&character->mUnk_44c);
        }
    }
}
