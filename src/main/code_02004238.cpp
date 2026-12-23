#include "main/code_02004238.h"
#include "main/code_01ff8000.h"
#include "main/code_02003260.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_020043f4.h"
#include "main/code_02006fc8.h"
#include "main/code_02002398.h"

#pragma thumb on

void UpdateCharacterInView(Character *character) {
    if (character->IsPointInView(character->vfunc_08(), character->mViewExtent) != 0) {
        character->mCharacterFlags &= 0xfdffffff;
    } else {
        character->mCharacterFlags |= 0x2000000;
    }
}

void Character::Draw() {
    u16 h;
    Vec3 *p;
    Billboard::Draw();
    if ((mCharacterFlags & 0x3e0) != 0) {
        s32 r = GetCharacterOutlinePalette(this);
        if (r != 0) {
            mPaletteOverride = r;
            p = &mBillboardPos;
            Vec3 v = *p;
            Vec3 w = v;
            h = GetBillboardColor(&(Billboard &) *this);
            SetBillboardColor(&(Billboard &) *this, 0x7fff);
            mOutlineOffset = gCharacterMgr->mUnk_2c;
            w.x = w.x + mOutlineOffset;
            SetBillboardPosition(&(Billboard &) *this, &w);
            Billboard::Draw();
            w.x = v.x;
            w.y = v.y;
            w.z = v.z;
            w.y = w.y + mOutlineOffset;
            SetBillboardPosition(&(Billboard &) *this, &w);
            Billboard::Draw();
            w.x = v.x;
            w.y = v.y;
            w.z = v.z;
            w.x = w.x - mOutlineOffset;
            SetBillboardPosition(&(Billboard &) *this, &w);
            Billboard::Draw();
            w.x = v.x;
            w.y = v.y;
            w.z = v.z;
            w.y = w.y - mOutlineOffset;
            SetBillboardPosition(&(Billboard &) *this, &w);
            Billboard::Draw();
            SetBillboardColor(&(Billboard &) *this, h);
            mPaletteOverride = 0;
            SetBillboardPosition(&(Billboard &) *this, &v);
        }
    }
}

void RefreshCharacterTouchable(Character *character) {
    if ((character->mCharacterFlags & 0xe000) != 0) {
        character->TPTarget::mTouchFlags &= ~2;
    } else {
        character->TPTarget::mTouchFlags |= 2;
    }
}
