#include "main/code_02004768.h"
#include "main/code_020051a8.h"
#include "main/code_020054e0.h"
#include "main/code_0209b2f0.h"
#include "fixed_vector_math_4.h"
#include "fixed_vector_math.h"
#include "main/code_02004238.h"
#include "main/code_02004f54.h"
#include "main/code_020050cc.h"
#include "main/code_020075cc.h"
#include "main/code_01ff8000.h"
#include "main/code_0206a390.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eb40.h"
#include "main/code_0205611c.h"
#include "main/code_020b11c4.h"
#include "main/code_02002e6c.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_0209b0fc.h"
#include "main/code_02002398.h"

#pragma thumb on

void Character::SetDamageFlash(s32 isOn) {
    if (isOn) {
        if ((mConditionFlags & 0x1000) == 0) {
            mConditionFlags |= 0x1000;
            mDamageFlashFrames = 0;
        }
    } else {
        mConditionFlags &= ~0x1000;
    }
}

enum Unk02004a24A { Unk02004a24A_0 };

static inline u16 MultiplyColors(s32 first, s32 second) {
    StartDivide((first & 31) * (second & 31), 31);
    Unk02004a24A greenProduct = (Unk02004a24A) (((first & 0x3e0) >> 5) * ((second & 0x3e0) >> 5));
    s32 red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    Unk02004a24A blueProduct = (Unk02004a24A) (((first & 0x7c00) >> 10) * ((second & 0x7c00) >> 10));
    s32 green = GetDivideQuotient();
    s32 blue = FX_DivS32(blueProduct, 31);
    return (blue << 10) | (red | green << 5);
}

void UpdateCharacterTintAndEffects(Character *character) {
    u16 frame;
    u16 elapsed;
    Vec3 offset;
    Vec3 pos;
    Vec3 emitOffset;
    Vec3 emitPos;
    Unk0206a318C handle;
    Unk0206a318C handle2;
    s32 cycleFrame;
    s32 color;
    s32 flags;
    u8 alpha;
    u8 isHidden;
    UpdateCharacterInView(character);
    character->mColorOffset = 0;
    character->mVertexColor = 0x7fff;
    if ((character->mCharacterFlags & 0x10000) == 0) {
        color = GetMapTintColor0(&character->mAccessMap);
        character->mVertexColor = MultiplyColors(character->mVertexColor, color);
    }
    if ((character->mCharacterFlags & 0x20000) == 0) {
        color = GetMapTintColor3(&character->mAccessMap);
        character->mVertexColor = MultiplyColors(character->mVertexColor, color);
    }
    character->mTintColor = 0;
    character->mTintAlpha = 0;
    alpha = 0;
    flags = character->mConditionFlags;
    if ((flags & 8) != 0) {
        character->mConditionFrames++;
        character->mTintColor = 0x5014;
        frame = gConditionTintPhase;
        if (frame > 30) {
            elapsed = frame - 30;
            if (elapsed <= 60) {
                alpha = (elapsed * 30) / 60;
            } else {
                elapsed = frame - 90;
                if (elapsed <= 5) {
                    alpha = 30;
                } else {
                    elapsed = frame - 95;
                    if (elapsed <= 60) {
                        alpha = 30 - (elapsed * 30) / 60;
                    }
                }
            }
        }
        character->mTintAlpha = alpha;
    } else if ((flags & 4) != 0) {
        if (character->mConditionFrames == 120) {
            SetCondition8EffectHold(character, 1);
        } else {
            cycleFrame = character->mConditionFrames % 120;
            if (cycleFrame == 0) {
                StartColorFade(&character->mConditionFade, 0x5014, 31, 60);
            } else if (cycleFrame == 60) {
                StartColorFade(&character->mConditionFade, 0x5014, 0, 60);
            }
            AdvanceColorFade(&character->mConditionFade);
            character->mConditionFrames++;
            character->mTintColor = character->mConditionFade.mEndColor;
            character->mTintAlpha = character->mConditionFade.mAlpha;
        }
    }
    if ((character->mConditionFlags & 0xc) > 0 && (character->mConditionFrames & 31) == 0 &&
        character->mEffectsHidden == 0) {
        offset = character->func_02002434();
        pos = *character->GetPosition();
        AddToVec(&pos, offset);
        SetEffectHandle(&handle, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7d, character, &pos, NULL, NULL,
                                             0xffff, 0, 0, 6));
        character->mCondition8Effect.mEmitter = handle.mEmitter;
        character->mCondition8Effect.mUnk_04 = handle.mUnk_04;
    }
    flags = character->mConditionFlags;
    if ((flags & 0x200) != 0) {
        character->mCondition4Frames++;
    } else if ((flags & 0x100) != 0) {
        character->mCondition4Frames++;
        if (character->mCondition4Frames == 120) {
            SetCondition4EffectHold(character, 1);
        }
    }
    if ((character->mConditionFlags & 0x300) > 0) {
        if (IsEffectAlive(&character->mCondition4Effect) == 0) {
            if (character->mEffectsHidden == 0) {
                emitOffset = character->func_02002434();
                emitPos = *character->GetPosition();
                SetEffectHandle(&handle2, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7e, character, &emitPos,
                                                      NULL, &emitOffset, 0xffff, 0, 0, 6));
                character->mCondition4Effect.mEmitter = handle2.mEmitter;
                character->mCondition4Effect.mUnk_04 = handle2.mUnk_04;
            }
        } else {
            SetEffectOffset(&character->mCondition4Effect, character->func_02002434());
        }
    }
    if ((character->mConditionFlags & 0x1000) != 0) {
        if (character->mDamageFlashFrames == 0x20) {
            character->SetDamageFlash(FALSE);
        } else {
            cycleFrame = character->mDamageFlashFrames % 16;
            if (cycleFrame == 0) {
                StartColorFade(&character->mDamageFlashFade, 31, 31, 8);
            } else if (cycleFrame == 8) {
                StartColorFade(&character->mDamageFlashFade, 31, 0, 8);
            }
            AdvanceColorFade(&character->mDamageFlashFade);
            character->mDamageFlashFrames++;
            character->mTintColor = character->mDamageFlashFade.mEndColor;
            character->mTintAlpha = character->mDamageFlashFade.mAlpha;
        }
    }
    if (character->mEffectsHidden != ((character->mCharacterFlags & 0xe000) != 0)) {
        character->mEffectsHidden = (character->mCharacterFlags & 0xe000) != 0;
        isHidden = character->mEffectsHidden;
        SetEffectHidden(&character->mCondition8Effect, isHidden);
        SetEffectHidden(&character->mCondition4Effect, isHidden);
    }
}

void UpdateCharacterVelocity(Character *character) {
    s32 speed;
    s32 value;
    s32 heading;
    character->mCharacterVelocity.x = character->mCharacterVelocity.y = character->mCharacterVelocity.z = 0;
    if (*(s32 *) &character->mControl != 0) {
        character->mControl->func_v2(character);
        character->mMoveInputX = character->mControl->func_v3();
        character->mMoveInputY = character->mControl->func_v4();
    } else if (character->GetMemberIndex() == 0xff &&
               (*(s32 *) &character->mScriptThread != 0 || character->mScriptControl != 0)) {
        if (character->mScriptThread != NULL) {
            SetThreadOwnerAndExec(character->mScriptThread, character);
            character->mMoveInputX = character->mScriptThread->mMoveInputX;
            character->mMoveInputY = character->mScriptThread->mMoveInputY;
        } else if (character->mScriptControl != NULL) {
            character->mScriptControl->func_v2(character);
            character->mMoveInputX = character->mScriptControl->func_v3();
            character->mMoveInputY = character->mScriptControl->func_v4();
        } else {
            character->mMoveInputX = character->mMoveInputY = 0;
        }
    } else {
        character->UpdateMoveInput();
    }
    if (character->mMoveInputX != 0 || character->mMoveInputY != 0) {
        if ((character->mCharacterFlags & 0x1000) != 0) {
            TurnCharacterTowardHeading(character, character->GetMoveInputHeading());
        }
        speed = MUL_FIXED12_ROUNDED(character->mCharacterSpeed, character->mSpeedScale);
        heading = character->mCharacterHeading;
        if (heading >= 0) {
            value = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            value = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        character->mCharacterVelocity.x = -(value * speed) >> 12;
        character->mCharacterVelocity.y = 0;
        speed = MUL_FIXED12_ROUNDED(character->mCharacterSpeed, character->mSpeedScale);
        heading = character->mCharacterHeading;
        if (heading < 0) {
            heading = -heading;
        }
        value = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        character->mCharacterVelocity.z = -(value * speed) >> 12;
    }
    value = VEC_Mag(&character->mCharacterVelocity);
    if (value > character->mVelocityMax) {
        VEC_Normalize(&character->mCharacterVelocity, &character->mCharacterVelocity);
        character->mCharacterVelocity.x = MUL_FIXED12_ROUNDED(character->mCharacterVelocity.x, character->mVelocityMax);
        character->mCharacterVelocity.y = MUL_FIXED12_ROUNDED(character->mCharacterVelocity.y, character->mVelocityMax);
        character->mCharacterVelocity.z = MUL_FIXED12_ROUNDED(character->mCharacterVelocity.z, character->mVelocityMax);
    } else if (value < character->mVelocityMin) {
        character->mCharacterVelocity.x = character->mCharacterVelocity.y = character->mCharacterVelocity.z = 0;
    }
    character->mAnimWritten = 0;
}
