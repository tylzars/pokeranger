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
    mTouchOwner = NULL;
}

Character::Character(Map *map) : CollCommon(0, this), MapAccess(map), MapColl(0x1000) {
    mMgrNext = NULL;
    mMgrPrev = NULL;
    mCharacterHeading = 0;
    mCharacterSpeed = 0;
    mVelocityMax = 0x7fffffff;
    mVelocityMin = 0;
    mTurnPerFrame = 0;
    mSpeedScale = 0x1000;
    mBodyRadiusScale = 0x1000;
    mBodyRadius = 0x1000;
    mViewExtent = 0;
    mAnimWritten = 0;
    mFacing = 0;
    mAnimation = 0;
    mMoveInputX = 0;
    mMoveInputY = 0;
    mFacingMode = 0;
    mOutlineOffset = 0x400;
    mColorOffset = 0;
    mVertexColor = 0x7fff;
    mTintColor = 0x7fff;
    mTintAlpha = 0;
    mUnk_414 = 0;
    mCharacterFlags = 0;
    mConditionFlags = 0;
    mMemberIndex = 0xff;
    mAlpha = 0x1e;
    ConstructColorFadeEx(&mConditionFade, 0, 0);
    ConstructColorFadeEx(&mDamageFlashFade, 0, 0);
    mEffectsHidden = 0;
    mCondition8Effect.mEmitter = NULL;
    mCondition8Effect.mSerial = 0;
    mCondition4Effect.mEmitter = NULL;
    mCondition4Effect.mSerial = 0;
    mDataFileRef = 0;
    mControl = NULL;
    mScriptControl = NULL;
    mTalkScriptId = 0;
    mTalkMessageId = 0;
    mScriptThread = NULL;
    mSpawnCharacterId = 0;
    AddActiveCharacter(gCharacterMgr, this);
    mPos.x = mPos.y = mPos.z = 0;
    mPrevPos.x = mPrevPos.y = mPrevPos.z = 0;
    mCollisionPos.x = mCollisionPos.y = mCollisionPos.z = 0;
    mBodyOffsetX = mBodyOffsetY = mBodyOffsetZ = 0;
    mCharacterVelocity.x = mCharacterVelocity.y = mCharacterVelocity.z = 0;
    mAddedVelocityX = mAddedVelocityY = mAddedVelocityZ = 0;
    mScale.x = 0x1000;
    mScale.y = 0x1000;
    mScale.z = 0x1000;
    mCharacterFlags = (CHARACTER_FLAG_ANIM_ADVANCES | CHARACTER_FLAG_ANIM_UPDATES | CHARACTER_FLAG_TURN_ENABLED);
    ClearPaletteAnim();
}
