#include "Pokemon/face_heading.h"
#include "Pokemon/state_captured.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/state_set.h"
#include "Character/character_mgr.h"
#include "Sprite/billboard_anim_restart.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/focus_position.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/ground_effect_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/segment_trail_points.h"
#include "Weather/pulse_kiri_switch.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/state_captured_end.h"
#include "Capture/capture_line_class.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

// Held by a closed capture line: either vanish or break free
void Pokemon::UpdateCapturedState(Vec3 *velocity) {
    int timerOrHeading;
    int value;
    int pivotY;
    u32 i;
    Vec3 *position;
    switch (mStep) {
        case 0:
            SetGroundEffect(FALSE);
            if (mOrbitEffectCount != 0) {
                mStep = 40;
                break;
            }
            velocity->y = velocity->y + (-(mAnim.mOffsetY >> 8) << 9);
            mFgmHandle[0].Play(SE_LINE_SUCCESS);
            if (mGrown != 0) {
                ResetGrowth();
            }
            mCapturable = 0;
            mHidden = 0;
            if ((mPokemonFlags & POKEMON_FLAG_CAPTURE_BLOCKED) == 0) {
                SetRecordAnim();
            }
            ClearCaptureBlockedFlag();
            FaceHeading();
            StopEffects();
            mCaptureRingVisible = 1;
            mRingScale = 0x1000;
            mCaptureSucceeded = 0;
            mAngle = 0;
            pivotY = mBodyOffsetZ;
            i = mBodyOffsetX;
            mPivotX = i;
            mPivotY = pivotY;
            mStateValue = 2;
            mStateExtraValue = 0;
            value = GetCapturePercent();
            if (value < 10) {
                timerOrHeading = 60;
            } else if (value <= 39) {
                timerOrHeading = 70;
            } else if (value <= 59) {
                timerOrHeading = 80;
            } else if (value <= 69) {
                timerOrHeading = 90;
            } else if (value <= 79) {
                timerOrHeading = 100;
            } else if (value <= 89) {
                timerOrHeading = 110;
            } else {
                timerOrHeading = 120;
            }
            if (IsCaptureRollWon() != FALSE) {
                mCaptureSucceeded = 1;
                timerOrHeading = 120;
                if (GetCharacterId() == SPECIES_ENTEI_SPAWN_FLANKS) {
                    RequestOtherCaptureLeave();
                }
            }
            mStateTimer = timerOrHeading + (mCaptureOrder - 1) * 8;
            mStep = 1;
            break;
        case 1:
            UpdateWobble();
            if (IsFullyInView(this) != FALSE) {
                if (mStateTimer == 0) {
                    mStep = 2;
                }
            } else {
                int fallSpeed = (gGameData->mTuningValues.mSpeedRate * 500) >> 12;
                Vec3 focusPosition = GetFocusPosition(this);
                timerOrHeading = GetPokemonPointHeading(this, focusPosition);
                if (GetPokemonPointDistance(this, focusPosition) > 0x2000) {
                    AddHeadingStep(velocity, 1000, timerOrHeading);
                }
                if (GetPosition()->y > 0x2000) {
                    velocity->y = -fallSpeed;
                }
            }
            break;
        case 2:
            mVelocityY = 0x1000;
            if (mCaptureSucceeded != 0) {
                mStep = 50;
                break;
            }
            mAngle = 0;
            if (GetNoInKind() != SPECIES_NO_GYARADOS_F) {
                mAfterimageSpacing = 4;
            }
            value = 0x64000 / mCaptureCountNeeded;
            value = (value * mCaptureCount) >> 12;
            if (value < 10) {
                mStateTimer = 0;
            } else if (value <= 39) {
                mStateTimer = 5;
            } else if (value <= 59) {
                mStateTimer = 10;
            } else if (value <= 69) {
                mStateTimer = 15;
            } else if (value <= 79) {
                mStateTimer = 20;
            } else if (value <= 89) {
                mStateTimer = 25;
            } else {
                mStateTimer = 30;
            }
            value = GetNoInKind();
            switch (value) {
                case SPECIES_NO_DIGDA:
                case SPECIES_NO_DAGTRIO:
                    mStateTimer = 0;
                    mStep = 35;
                    break;
                default:
                    if (mStateTimer != 0) {
                        PlayFgmByKind();
                        mStep = 20;
                    } else {
                        mStep = 30;
                    }
                    break;
            }
            break;
        case 20: {
            Vec3 liftPosition = *GetPosition();
            if (mStateTimer == 0) {
                mVelocityY = mVelocityY - 0x199;
            }
            liftPosition.y = liftPosition.y + mVelocityY;
            if (liftPosition.y <= 0) {
                liftPosition.y = 0;
                mVelocityY = 0x1000;
                mFgmHandle[0].Play(SE_CAP_MISS);
                mHidden = 0;
                mStep = 30;
            } else if (GetNoInKind() != SPECIES_NO_GYARADOS_F) {
                if (IsInView() != FALSE) {
                    mHidden = 0;
                } else {
                    mHidden = 1;
                    if (IsDeoxysOtherThanN() != FALSE && GetCapturePercent() >= 100 &&
                        GetAnimation() != POKEMON_ANIM_STAND_WALK) {
                        value = GetFacing();
                        if (value == POKEMON_FACING_UP_LEFT) {
                            value = POKEMON_FACING_DOWN_LEFT;
                        }
                        if (value == POKEMON_FACING_UP_RIGHT) {
                            value = POKEMON_FACING_DOWN_RIGHT;
                        }
                        mHeading = GetFacingHeading(value);
                        FaceHeading();
                        SetAnimation(POKEMON_ANIM_STAND_WALK);
                    }
                }
            }
            SetPosition(&liftPosition);
            break;
        }
        case 30: {
            Vec3 hopPosition = *GetPosition();
            mVelocityY = mVelocityY - 0x199;
            hopPosition.y = hopPosition.y + mVelocityY;
            if (hopPosition.y <= 0) {
                hopPosition.y = 0;
                mStep = 35;
                if (IsDeoxysOtherThanN() != FALSE && GetCapturePercent() >= 100) {
                    SetAnimation(POKEMON_ANIM_WALK);
                    mStep = 31;
                }
            }
            SetPosition(&hopPosition);
            break;
        }
        case 31:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_WALK_STAND);
                mStep = 35;
            }
            break;
        case 35:
            if (mAccessMap->IsCaptureActive() != FALSE) {
                position = GetShapePosition();
                Map *map = gMapMgr->mCurrentMap;
                if (map != NULL) {
                    if (map->mCaptureLine != NULL) {
                        SpawnYellowLineParticles(map->mCaptureLine, position);
                    }
                }
            }
            mCaptureRingVisible = 0;
            mFgmHandle[0].Play(SE_DAMAGE01);
            mStep = 40;
            if (IsDeoxysOtherThanN() != FALSE && GetCapturePercent() >= 100) {
                mStep = 36;
            }
            break;
        case 36:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 40;
            }
            break;
        case 40:
            EndCapturedState();
            break;
        case 50: {
            MapWeatherLayers *weather = &mAccessMap->mWeather;
            if (weather->mPulseKiriOn != 0) {
                SetMapWeatherPulseKiri(weather, FALSE, 30);
            }
            SpawnCaptureFullEffect();
            mCaptured = 1;
            mStateTimer = 30;
            mStep = 51;
            break;
        }
        case 51:
            UpdateWobble();
            if (mStateTimer == 0) {
                mAngle = 0;
                if (GetNoInKind() != SPECIES_NO_GYARADOS_F) {
                    mAfterimageSpacing = 4;
                }
                PlayFgmByKind();
                mCaptureFinished = 1;
                value = GetNoInKind();
                switch (value) {
                    case SPECIES_NO_DIGDA:
                    case SPECIES_NO_DAGTRIO:
                        mStep = 53;
                        break;
                    default:
                        mStep = 52;
                        break;
                }
            }
            break;
        case 52:
            position = GetPosition();
            if (position->y > 0x1a000 && HasRisenOutOfView(this) != FALSE) {
                if (mSegmentChain != NULL) {
                    for (i = 0; i < ((const SegmentChain *) mSegmentChain)->mData->mSegmentCount; i++) {
                        SegmentChain *chain = mSegmentChain;
                        if (chain->mData != 0 && i <= chain->mData->mSegmentCount) {
                            chain->mSegments[i].mBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                        }
                    }
                }
                mStep = 60;
            } else {
                Vec3 risePosition = *GetPosition();
                risePosition.y = risePosition.y + mVelocityY;
                SetPosition(&risePosition);
                if (GetNoInKind() != SPECIES_NO_GYARADOS_F) {
                    mHidden = IsInView() == FALSE ? 1 : 0;
                }
            }
            break;
        case 53: {
            if (IsInView() == FALSE) {
                mStep = 60;
                break;
            }
            Vec3 flyPosition = *GetPosition();
            flyPosition.z = flyPosition.z - mVelocityY;
            velocity->z = velocity->z - mVelocityY;
            SpawnHideWhileMovingEffect(velocity, mUpdateFrames & 1);
            velocity->z = velocity->z + mVelocityY;
            SetPosition(&flyPosition);
            break;
        }
        case 60:
            SetAnimation(POKEMON_ANIM_STAND);
            value = GetCharacterId();
            if (value != SPECIES_LIZAADON_A) {
                if (value == SPECIES_TIRUTARISU_PULSE_KIRI_ON) {
                    SetPokemonSpecies(this, SPECIES_TIRUTARISU_PULSE_KIRI_OFF);
                }
            } else {
                SetPokemonSpecies(this, 6);
            }
            mHidden = 1;
            mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
            mShadow.mHidden = 1;
            mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
            mFgmHandle[0].Play(SE_CAP_SUCCESS);
            SetState(POKEMON_STATE_OUT_OF_PLAY);
            break;
    }
}
