#include "Character/move_controls_and_palette_anim.h"
#include "Character/palette_anim_clear.h"
#include "Sound/sound_mgr.h"
#include "Capture/flash_palette_and_table_includes.h"
#include "Map/map.h"
#include "code_020c1734.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Character/character_mgr.h"
#include "Script/script_commands.h"
#include "Character/script_control_and_microphone.h"
#include "Character/control_set_wait_all_and_moves.h"
#include "Sprite/billboard_anim_restart.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "Graphics/vram_upload.h"
#include "Sprite/billboard_get_texture.h"
#include "Character/character_handle_set.h"
#include "Sprite/anim_player.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "fixed_vector_math.h"
#include "code_020c1b28.h"
#include "Menu/menu_screens.h"
#include "Collision/hit_area_find.h"
#include "Character/outline_and_character_defaults.h"
#include "Player/player_states_and_movement.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Math/arc_cosine.h"

void Character::ClearPaletteAnim() {
    mPaletteAnim = NULL;
}

static inline s32 WrapHeading(s32 heading) {
    if (heading > RADIANS_HALF_TURN) {
        heading = heading - FX_DivS32(heading + RADIANS_HALF_TURN, RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
    } else if (heading < -RADIANS_HALF_TURN) {
        s32 magnitude = heading < 0 ? -heading : heading;
        heading = heading + FX_DivS32(magnitude + RADIANS_HALF_TURN, RADIANS_FULL_TURN) * RADIANS_FULL_TURN;
    }
    return heading;
}

// Steps the palette command list and copies 16-colour rows.
void AdvancePaletteAnim(Character *character) {
    PaletteAnim *paletteAnim = character->mPaletteAnim;
    if (paletteAnim == NULL) {
        return;
    }
    PaletteAnimCommand *commands = paletteAnim->mCommands;
    PaletteAnimPlayer *player = paletteAnim->mPlayer;
    if (commands == NULL) {
        return;
    }
    if ((player->mFlags & (PALETTE_ANIM_PAUSED | PALETTE_ANIM_DONE)) != 0) {
        return;
    }
    while (1) {
        if (player->mWaitTimer != 0) {
            player->mWaitTimer = player->mWaitTimer - 1;
            return;
        }
        PaletteAnimCommand *command = &commands[player->mCommandPos];
        switch (commands[player->mCommandPos].mCode) {
            case PALETTE_ANIM_OP_NOP:
                break;

            case PALETTE_ANIM_OP_WAIT:
                player->mWaitTimer = command->mValue;
                break;

            case PALETTE_ANIM_OP_LOOP_START:
                player->mLoopStartPos = player->mCommandPos;
                break;

            case PALETTE_ANIM_OP_LOOP_END:
                if ((player->mFlags & PALETTE_ANIM_IN_LOOP) != 0) {
                    if (player->mLoopRemaining == 1) {
                        player->mFlags = player->mFlags & ~PALETTE_ANIM_IN_LOOP;
                        player->mLoopRemaining = 0;
                        break;
                    }
                    if (player->mLoopRemaining != 0) {
                        player->mLoopRemaining = player->mLoopRemaining - 1;
                    }
                    player->mCommandPos = player->mLoopStartPos;
                } else {
                    player->mFlags = player->mFlags | PALETTE_ANIM_IN_LOOP;
                    player->mLoopRemaining = command->mValue;
                    player->mCommandPos = player->mLoopStartPos;
                }
                break;

            case PALETTE_ANIM_OP_JUMP:
                player->mCommandPos = command->mValue;
                player->mFlags = player->mFlags | PALETTE_ANIM_JUMPED;
                break;

            case PALETTE_ANIM_OP_SET_ROW: {
                Billboard &billboard = *character;
                TextureVram *billboardTexture = GetBillboardTexture(billboard);
                ObjDescEntry *data = character->Billboard::mData;
                u16 *destColors = data->mPalette->mColors + command->mValue * 16;
                u32 colorIndex;
                for (colorIndex = 0; colorIndex < 16; colorIndex++) {
                    destColors[colorIndex] = data->mPalette->mColors[(command->mSourceRow << 4) + colorIndex];
                }

                DC_FlushRange(destColors, 32);
                UploadVramPalette(billboardTexture, data->mPalette->mColors, data->mPalette->mSize);
                break;
            }

            case PALETTE_ANIM_OP_END:
                if ((player->mFlags & PALETTE_ANIM_REPEAT) != 0) {
                    player->mCommandPos = 0;
                    player->mFlags = player->mFlags | PALETTE_ANIM_JUMPED;
                } else {
                    player->mFlags |= PALETTE_ANIM_DONE;
                }
                break;
        }

        if ((player->mFlags & PALETTE_ANIM_DONE) != 0) {
            return;
        }
        if ((player->mFlags & PALETTE_ANIM_JUMPED) != 0) {
            player->mFlags = player->mFlags & ~PALETTE_ANIM_JUMPED;
        } else {
            player->mCommandPos = player->mCommandPos + 1;
        }
    }
}

// Runs every frame: turns the character toward a heading a step at a time, drifting a little the way it faces.
void ControlTurn::UpdateControl(Character *owner) {
    s32 angle;
    if (mStartPending != 0) {
        mHeading = owner->GetHeading();
        mStartPending = 0;
        // The heading asked for is rounded to one of eight directions on the first frame.
        angle = mTargetHeading;
        angle = WrapHeading(angle);
        if (angle > 0x2bfc) {
            angle = RADIANS_HALF_TURN;
        } else if (angle > 0x1f6b) {
            angle = 0x25b3;
        } else if (angle > 0x12da) {
            angle = RADIANS_QUARTER_TURN;
        } else if (angle > 0x649) {
            angle = RADIANS_EIGHTH_TURN;
        } else if (angle > -0x648) {
            angle = 0;
        } else if (angle > -0x12d9) {
            angle = -RADIANS_EIGHTH_TURN;
        } else if (angle > -0x1f6a) {
            angle = -RADIANS_QUARTER_TURN;
        } else if (angle > -0x2bfb) {
            angle = -0x25b3;
        } else {
            angle = RADIANS_HALF_TURN;
        }
        mTargetHeading = angle;
    }
    angle = mTargetHeading - owner->GetHeading();
    angle = WrapHeading(angle);
    // How close counts as done depends on the facing mode of the character.
    s32 doneRanges[7] = {0x324e, 0x652, 0xc9b, 0xc9b, 0xc9b, 0x192c, 0x324e};
    s32 directionMode = owner->mFacingMode;
    if (angle < 0) {
        angle = -angle;
    }
    if (angle < doneRanges[directionMode]) {
        mDone = 1;
    }
    angle = mTargetHeading - mHeading;
    angle = WrapHeading(angle);
    s32 maxTurn = mTurnPerFrame;
    if (angle > maxTurn) {
        mHeading = mHeading + maxTurn;
    } else if (angle < -maxTurn) {
        mHeading = mHeading - maxTurn;
    } else {
        mHeading = mTargetHeading;
        if (mAtTargetFrames < 300) {
            mAtTargetFrames = mAtTargetFrames + 1;
        } else if (mDone == 0) {
            mDone = 1;
        }
    }
    s32 heading = mHeading;
    s32 trig;
    trig = LookupSin(heading);
    mMoveX = -MUL_FIXED12_ROUNDED(trig, 0x155);
    trig = LookupCos(mHeading);
    mMoveY = MUL_FIXED12_ROUNDED(trig, 0x155);
}

void ControlTurnChar::UpdateControl(Character *owner) {
    Vec3 position;
    Vec3 toTarget;
    if (IsCharacterHandleValid(&mTargetHandle) != FALSE) {
        position = *owner->GetPosition();
        toTarget = *GetCharacterHandlePosition(&mTargetHandle);
        SubtractFromVec(&toTarget, position);
        if (IsZeroVec(&toTarget) == FALSE) {
            NormalizeVec(&toTarget);
            mTargetHeading = FX_Atan2(-toTarget.x, -toTarget.z);
            ControlTurn::UpdateControl(owner);
            if (mTurnsOnce != 0 && mDone != 0) {
                SetCharacterHandle(&mTargetHandle, 0);
            }
        } else {
            mDone = 1;
        }
    } else {
        mDone = 1;
    }
}

ControlMove::~ControlMove() {
    if (mProbeFrames == 0x5b && mSavedProbeDisabled == 0) {
        Character *owner = mOwnerHandle.GetCharacter();
        if (owner != NULL) {
            owner->mDisabled = 0;
        }
    }
}

void ControlMove::PlayMoveFgm(Character *character) {
    if (character != NULL && (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4) &&
        character->GetCharacterId() == SPECIES_DODO && character->mAnimation == POKEMON_ANIM_WALK) {
        s32 prevCommandPos = mPrevCommandPos;
        s32 commandPos = character->mAnim.mCommandPos;
        if ((prevCommandPos != commandPos && commandPos == 1) || (prevCommandPos != commandPos && commandPos == 5)) {
            mFgmHandle.Play(SE_DOHDOH_STEP);
        }
        mPrevCommandPos = commandPos;
    } else {
        mPrevCommandPos = 0;
    }
}

// Runs every frame: walks the character straight to a point and finishes there.
void ControlMove::UpdateControl(Character *owner) {
    Vec3 toTarget;
    s32 distance;
    if (owner != NULL) {
        SetCharacterHandle(&mOwnerHandle, owner);
    }
    toTarget.x = mTargetPosition.x;
    toTarget.y = mTargetPosition.y;
    toTarget.z = mTargetPosition.z;
    SubtractVecCopy(&toTarget, *owner->GetPosition());
    toTarget.y = 0;
    distance = GetVecLengthXZ(&toTarget);
    if (mDistanceCount < 2) {
        mPrevDistance[mDistanceCount] = distance;
        mDistanceCount = mDistanceCount + 1;
    } else {
        mPrevDistance[0] = mPrevDistance[1];
        mPrevDistance[1] = distance;
    }
    if (mDistanceCount >= 2) {
        s32 distanceChange = mPrevDistance[1] - mPrevDistance[0];
        if (distanceChange < 0) {
            distanceChange = -distanceChange;
        }
        // A step longer than the distance left also ends the walk.
        if (distanceChange > distance) {
            mDone = 1;
        }
    }
    s32 timedOut = 0;
    if (mMoveFrames > 0x708) {
        timedOut = 1;
    } else {
        mMoveFrames = mMoveFrames + 1;
    }
    if (mDone != 0 || distance < mArriveDistance || timedOut != 0) {
        mMoveX = 0;
        mMoveY = 0;
        if (mDone == 0) {
            Vec3 endPosition = mTargetPosition;
            endPosition.y = owner->GetPosition()->y;
            owner->SetPosition(&endPosition);
        }
        mDone = 1;
    } else {
        NormalizeVec(&toTarget);
        mMoveX = toTarget.x;
        mMoveY = -toTarget.z;
    }
    if (mDone == 0) {
        // A walk that goes on too long turns the wall test of the character off.
        if (mProbeFrames < 0x5a) {
            mProbeFrames++;
        } else if (mProbeFrames == 0x5a) {
            mSavedProbeDisabled = owner->mDisabled;
            if (mSavedProbeDisabled == 0) {
                owner->mDisabled = 1;
            }
            mProbeFrames = 0x5b;
        }
    }
    PlayMoveFgm(owner);
}

void ControlWalk::UpdateControl(Character *owner) {
    ControlMove::UpdateControl(owner);
    s64 scaled = (s64) mMoveX * 0x955 + 0x800;
    mMoveX = scaled >> 12;
    scaled = (s64) mMoveY * 0x955 + 0x800;
    mMoveY = scaled >> 12;
}

void ControlRun::UpdateControl(Character *owner) {
    ControlMove::UpdateControl(owner);
    mMoveX = (((s64) mMoveX << 12) + 0x800) >> 12;
    mMoveY = (((s64) mMoveY << 12) + 0x800) >> 12;
    if (mRunSpeed != 0 && owner->mCharacterSpeed != 0) {
        s32 scale = MUL_FIXED12_ROUNDED(DivideFixed(mRunSpeed, owner->mCharacterSpeed), 0xd56) + 0x2aa;
        s32 factor = (scale << 12) / 0x1000;
        mMoveX = MUL_FIXED12_ROUNDED(mMoveX, factor);
        mMoveY = MUL_FIXED12_ROUNDED(mMoveY, factor);
    }
}

ControlWalkPoints::ControlWalkPoints(s32 pointIndex, s32 endPointIndex, s32 arriveDistance)
    : ControlMove(0, arriveDistance), mPointIndex(pointIndex), mEndPointIndex(endPointIndex) {
    mTargetPosition = GetMapMgrPointPosition(gMapMgr, mPointIndex);
}

void ControlWalkPoints::UpdateControl(Character *owner) {
    while (1) {
        ControlMove::UpdateControl(owner);
        if (mDone == 0) {
            break;
        }
        if (mPointIndex == mEndPointIndex) {
            return;
        }
        mDone = 0;
        if (mEndPointIndex > mPointIndex) {
            mPointIndex++;
        } else {
            mPointIndex--;
        }
        mTargetPosition = GetMapMgrPointPosition(gMapMgr, mPointIndex);
    }
    mMoveX = MUL_FIXED12_ROUNDED(mMoveX, 0x955);
    mMoveY = MUL_FIXED12_ROUNDED(mMoveY, 0x955);
}

ControlRunPoints::ControlRunPoints(s32 pointIndex, s32 endPointIndex, s32 runSpeed, s32 arriveDistance)
    : ControlMove(0, arriveDistance), mRunSpeed(runSpeed), mPointIndex(pointIndex), mEndPointIndex(endPointIndex) {
    mTargetPosition = GetMapMgrPointPosition(gMapMgr, mPointIndex);
}

void ControlRunPoints::UpdateControl(Character *owner) {
    s32 speedRatio;
    while (1) {
        ControlMove::UpdateControl(owner);
        if (mDone == 0) {
            break;
        }
        if (mPointIndex == mEndPointIndex) {
            return;
        }
        mDone = 0;
        if (mEndPointIndex > mPointIndex) {
            mPointIndex++;
        } else {
            mPointIndex--;
        }
        mTargetPosition = GetMapMgrPointPosition(gMapMgr, mPointIndex);
    }
    mMoveX = MUL_FIXED12_ROUNDED(mMoveX, 0x955);
    mMoveY = MUL_FIXED12_ROUNDED(mMoveY, 0x955);
    if (mRunSpeed != 0 && owner->mCharacterSpeed != 0) {
        speedRatio = DivideFixed(mRunSpeed, owner->mCharacterSpeed);
        mMoveX = MUL_FIXED12_ROUNDED(mMoveX, speedRatio);
        mMoveY = MUL_FIXED12_ROUNDED(mMoveY, speedRatio);
    }
}

void ControlRunCurve::UpdateControl(Character *owner) {
    if (mCurveDelayTimer > 0) {
        mCurveDelayTimer--;
    } else {
        s32 endHeading = mEndHeading;
        s32 difference = endHeading - mTargetHeading;
        if (difference > 214) {
            mTargetHeading += 214;
        } else if (difference < -214) {
            mTargetHeading -= 214;
        } else {
            mTargetHeading = endHeading;
        }
    }
    ControlTurn::UpdateControl(owner);
    mMoveX = MUL_FIXED12_ROUNDED(mMoveX, 0xcc33);
    mMoveY = MUL_FIXED12_ROUNDED(mMoveY, 0xcc33);
}

BOOL ControlTurn::IsDone() {
    return mDone;
}

s32 ControlTurn::GetMoveY() {
    return mMoveY;
}

s32 ControlTurn::GetMoveX() {
    return mMoveX;
}

BOOL ControlMove::IsDone() {
    return mDone;
}

s32 ControlMove::GetMoveY() {
    return mMoveY;
}

s32 ControlMove::GetMoveX() {
    return mMoveX;
}
