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
        if ((mConditionFlags & CONDITION_FLAG_DAMAGE_FLASH) == 0) {
            mConditionFlags |= CONDITION_FLAG_DAMAGE_FLASH;
            mDamageFlashFrames = 0;
        }
    } else {
        mConditionFlags &= ~CONDITION_FLAG_DAMAGE_FLASH;
    }
}

static inline u16 MultiplyColors(s32 first, s32 second) {
    StartDivide((first & 31) * (second & 31), 31);
    EnumInt greenProduct = (EnumInt) (((first & 0x3e0) >> 5) * ((second & 0x3e0) >> 5));
    s32 red = GetDivideQuotient();
    StartDivide(greenProduct, 31);
    EnumInt blueProduct = (EnumInt) (((first & 0x7c00) >> 10) * ((second & 0x7c00) >> 10));
    s32 green = GetDivideQuotient();
    s32 blue = FX_DivS32(blueProduct, 31);
    return (blue << 10) | (red | green << 5);
}

// Rebuilds a character's tint each frame from the map and any flashes, and keeps condition effects.
void UpdateCharacterTintAndEffects(Character *character) {
    u16 frame;
    u16 elapsed;
    Vec3 offset;
    Vec3 pos;
    Vec3 emitOffset;
    Vec3 emitPos;
    EffectHandle handle;
    EffectHandle handle2;
    s32 cycleFrame;
    s32 color;
    s32 flags;
    u8 alpha;
    u8 isHidden;
    UpdateCharacterInView(character);
    character->mColorOffset = 0;
    character->mVertexColor = 0x7fff;
    if ((character->mCharacterFlags & CHARACTER_FLAG_MAP_TINT0_DISABLED) == 0) {
        color = GetMapTintColor0(&character->mAccessMap);
        character->mVertexColor = MultiplyColors(character->mVertexColor, color);
    }
    if ((character->mCharacterFlags & CHARACTER_FLAG_MAP_TINT3_DISABLED) == 0) {
        color = GetMapTintColor3(&character->mAccessMap);
        character->mVertexColor = MultiplyColors(character->mVertexColor, color);
    }
    character->mTintColor = 0;
    character->mTintAlpha = 0;
    alpha = 0;
    flags = character->mConditionFlags;
    // The tint pulses in a slow cycle: wait, fade in, hold, fade out.
    if ((flags & CONDITION_FLAG_CONDITION8_HOLD) != 0) {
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
    } else if ((flags & CONDITION_FLAG_CONDITION8_EFFECT) != 0) {
        // This condition blinks once, for two seconds, then turns into the pulsing one above.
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
    // A small effect is spawned at regular intervals while either lasts.
    if ((character->mConditionFlags & CONDITION_FLAGS_CONDITION8) > 0 && (character->mConditionFrames & 31) == 0 &&
        character->mEffectsHidden == 0) {
        offset = character->GetEffectOffset();
        pos = *character->GetPosition();
        AddToVec(&pos, offset);
        SetEffectHandle(&handle, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7d, character, &pos, NULL, NULL,
                                             0xffff, 0, 0, 6));
        character->mCondition8Effect.mEmitter = handle.mEmitter;
        character->mCondition8Effect.mSerial = handle.mSerial;
    }
    flags = character->mConditionFlags;
    if ((flags & CONDITION_FLAG_CONDITION4_HOLD) != 0) {
        character->mCondition4Frames++;
    } else if ((flags & CONDITION_FLAG_CONDITION4_EFFECT) != 0) {
        character->mCondition4Frames++;
        if (character->mCondition4Frames == 120) {
            SetCondition4EffectHold(character, 1);
        }
    }
    // The other pair of conditions keeps one effect alive that follows the character.
    if ((character->mConditionFlags & CONDITION_FLAGS_CONDITION4) > 0) {
        if (IsEffectAlive(&character->mCondition4Effect) == FALSE) {
            if (character->mEffectsHidden == 0) {
                emitOffset = character->GetEffectOffset();
                emitPos = *character->GetPosition();
                SetEffectHandle(&handle2, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7e, character, &emitPos,
                                                      NULL, &emitOffset, 0xffff, 0, 0, 6));
                character->mCondition4Effect.mEmitter = handle2.mEmitter;
                character->mCondition4Effect.mSerial = handle2.mSerial;
            }
        } else {
            SetEffectOffset(&character->mCondition4Effect, character->GetEffectOffset());
        }
    }
    // A short run of flashes after damage.
    if ((character->mConditionFlags & CONDITION_FLAG_DAMAGE_FLASH) != 0) {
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
    if (character->mEffectsHidden != ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0)) {
        character->mEffectsHidden = (character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0;
        isHidden = character->mEffectsHidden;
        SetEffectHidden(&character->mCondition8Effect, isHidden);
        SetEffectHidden(&character->mCondition4Effect, isHidden);
    }
}

// Sets this frame's velocity from whatever steers the character, within its speed limits.
void Character::UpdateVelocity() {
    s32 speed;
    s32 value;
    s32 heading;
    mCharacterVelocity.x = mCharacterVelocity.y = mCharacterVelocity.z = 0;
    // A control object comes first; a script steers only a character outside the party.
    if (*(s32 *) &mControl != 0) {
        mControl->func_v2(this);
        mMoveInputX = mControl->func_v3();
        mMoveInputY = mControl->func_v4();
    } else if (GetMemberIndex() == 0xff && (*(s32 *) &mScriptThread != 0 || mScriptControl != NULL)) {
        if (mScriptThread != NULL) {
            SetThreadOwnerAndExec(mScriptThread, this);
            mMoveInputX = mScriptThread->mMoveInputX;
            mMoveInputY = mScriptThread->mMoveInputY;
        } else if (mScriptControl != NULL) {
            mScriptControl->func_v2(this);
            mMoveInputX = mScriptControl->func_v3();
            mMoveInputY = mScriptControl->func_v4();
        } else {
            mMoveInputX = mMoveInputY = 0;
        }
    } else {
        UpdateMoveInput();
    }
    if (mMoveInputX != 0 || mMoveInputY != 0) {
        if ((mCharacterFlags & CHARACTER_FLAG_TURN_ENABLED) != 0) {
            TurnCharacterTowardHeading(this, GetMoveInputHeading());
        }
        speed = MUL_FIXED12_ROUNDED(mCharacterSpeed, mSpeedScale);
        heading = mCharacterHeading;
        value = LookupSin(heading);
        mCharacterVelocity.x = -(value * speed) >> 12;
        mCharacterVelocity.y = 0;
        speed = MUL_FIXED12_ROUNDED(mCharacterSpeed, mSpeedScale);
        value = LookupCos(mCharacterHeading);
        mCharacterVelocity.z = -(value * speed) >> 12;
    }
    value = VEC_Mag(&mCharacterVelocity);
    if (value > mVelocityMax) {
        VEC_Normalize(&mCharacterVelocity, &mCharacterVelocity);
        mCharacterVelocity.x = MUL_FIXED12_ROUNDED(mCharacterVelocity.x, mVelocityMax);
        mCharacterVelocity.y = MUL_FIXED12_ROUNDED(mCharacterVelocity.y, mVelocityMax);
        mCharacterVelocity.z = MUL_FIXED12_ROUNDED(mCharacterVelocity.z, mVelocityMax);
    } else if (value < mVelocityMin) {
        mCharacterVelocity.x = mCharacterVelocity.y = mCharacterVelocity.z = 0;
    }
    mAnimWritten = 0;
}
