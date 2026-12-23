#include "main/code_020058f0.h"
#include "main/code_02006e80.h"
#include "main/code_020b62ac.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_020585a8.h"
#include "main/code_02046e8c.h"
#include "main/code_02006d48.h"
#include "main/code_020651f8.h"
#include "main/code_0200568c.h"
#include "main/code_02002398.h"
#include "main/code_02003260.h"
#include "main/code_020075cc.h"

static u32 gNextCharacterSerial = 1;

#pragma thumb on

inline Billboard::Billboard() {
    ConstructTextureVram(&mTexture);
    InitPaletteBlend(&mPaletteBlend);
    InitAnimPlayer(&mAnim);
    InitBillboard(this);
}

inline CharacterHandleKey::CharacterHandleKey() {
    mSerial = gNextCharacterSerial;
    gNextCharacterSerial++;
    if (gNextCharacterSerial == 0) {
        gNextCharacterSerial++;
    }
}

inline TPTargetCharacter::TPTargetCharacter() {
    mTouchOwner = 0;
}

Character::Character(Map *b) : CollCommon(0, (s32) this), MapAccess(b), MapColl(0x1000) {
    mUnk_37c = 0;
    mUnk_380 = 0;
    mCharacterHeading = 0;
    mUnk_3d0 = 0;
    mUnk_3d4 = 0x7fffffff;
    mUnk_3d8 = 0;
    mTurnPerFrame = 0;
    mUnk_3e0 = 0x1000;
    mUnk_3e4 = 0x1000;
    mBodyRadius = 0x1000;
    mUnk_3ec = 0;
    mUnk_3f0 = 0;
    mFacing = 0;
    mAnimation = 0;
    mUnk_3fc = 0;
    mUnk_400 = 0;
    mUnk_404 = 0;
    mUnk_408 = 0x400;
    mUnk_40c = 0;
    mUnk_40e = 0x7fff;
    mUnk_410 = 0x7fff;
    mUnk_412 = 0;
    mUnk_414 = 0;
    mCharacterFlags = 0;
    mUnk_41c = 0;
    mUnk_41e = 0xff;
    mAlpha = 0x1e;
    ConstructColorFadeEx((ColorFade *) &mUnk_420, 0, 0);
    ConstructColorFadeEx((ColorFade *) &mUnk_434, 0, 0);
    mUnk_44b = 0;
    mUnk_44c.mUnk_00 = 0;
    mUnk_44c.mUnk_04 = 0;
    mUnk_454.mUnk_00 = 0;
    mUnk_454.mUnk_04 = 0;
    mUnk_45c = 0;
    mControl = 0;
    mUnk_468 = 0;
    mUnk_46c = 0;
    mUnk_470 = 0;
    mUnk_474 = 0;
    mUnk_478 = 0;
    AddActiveCharacter(gCharacterMgr, (Unk02003260A *) this);
    mPos.x = mPos.y = mPos.z = 0;
    mUnk_390.x = mUnk_390.y = mUnk_390.z = 0;
    mUnk_39c.x = mUnk_39c.y = mUnk_39c.z = 0;
    mBodyOffsetX = mBodyOffsetY = mBodyOffsetZ = 0;
    mUnk_3b4.x = mUnk_3b4.y = mUnk_3b4.z = 0;
    mUnk_3c0 = mUnk_3c4 = mUnk_3c8 = 0;
    mScale.x = 0x1000;
    mScale.y = 0x1000;
    mScale.z = 0x1000;
    mCharacterFlags = 0x1c00;
    ClearPaletteAnim();
}
