#include "Pokemon/pokemon_effect_updates.h"
#include "fixed_arctangent.h"
#include "Character/character_mgr.h"
#include "Character/character_handle.h"
#include "Player/player_states_and_movement.h"
#include "Character/spawns_from_character.h"
#include "Pokemon/pre_state_update.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Pokemon/pokemon_record_values.h"
#include "Math/map_random.h"
#include "Math/wrap_radians.h"
#include "Collision/map_collision.h"
#include "Graphics/shadow_settings.h"
#include "Effect/effect_stop_by_serial.h"
#include "Effect/effect_handle.h"
#include "Capture/capture_line_class.h"
#include "Map/map.h"
#include "types.h"
#include "Math/vector_arithmetic.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Math/sin_cos.h"

void Pokemon::SpawnOrbitEffects() {
    for (s32 slot = 0; slot < mOrbitEffectCount; slot++) {
        Vec3 *source = GetShapePosition();
        Vec3 position;
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        if (IsEffectAlive(&mOrbitEffects[slot]) == FALSE) {
            EffectHandle effect;
            SpawnKindFlagEffect(&effect, this, 0x127, &position, 0, 0xffff);
            mOrbitEffects[slot].mEmitter = effect.mEmitter;
            mOrbitEffects[slot].mSerial = effect.mSerial;
        }
    }
}

void Pokemon::UpdateMoveEffects(Vec3 *velocity) {
    if (mCharacterFlags & CHARACTER_FLAG_IN_PLAY) {
        UpdateOrbitEffects();
        if (mSlowed != 0 && (mUpdateFrames & 31) == 0) {
            SpawnSlowedEffect();
        }
        if (mCanHide != 0) {
            UpdateHiddenGroundEffect();
        } else {
            UpdateTerrainAndKindEffects(velocity);
            UpdateShadowAlpha();
        }
    }
}

// Runs each frame: spawns footstep and other effects for the ground and the species.
void Pokemon::UpdateTerrainAndKindEffects(Vec3 *velocity) {
    BOOL onClipTerrain = FALSE;
    s32 skipKindEffect = 0;
    s32 terrain = GetProbeTerrainAt(*this, GetPosition());
    // Effects depend on the terrain underfoot, at ground level only.
    switch (terrain) {
        case 0x100:
            if (GetPosition()->y == 0) {
                if ((mUpdateFrames & 15) == 0) {
                    SpawnEffect53Pair();
                }
                onClipTerrain = TRUE;
                skipKindEffect = onClipTerrain;
            }
            break;
        case 8:
        case 16:
            if (GetPosition()->y == 0) {
                if (mMoveKind != POKEMON_MOVE_KIND_ABILITY_ANIM) {
                    if ((mUpdateFrames & 15) == 0) {
                        if (velocity->x != 0 || velocity->z != 0) {
                            SpawnEffect5fPair();
                        }
                    }
                    skipKindEffect = 1;
                }
            }
            break;
        default:
            if (GetPosition()->y == 0) {
                if (mFootstepsEnabled != 0) {
                    if ((mUpdateFrames & 15) == 0) {
                        if (velocity->x != 0 || velocity->z != 0) {
                            SpawnFootstepEffect();
                        }
                    }
                }
            }
            break;
    }
    if (skipKindEffect == 0) {
        switch (mMoveKind) {
            case POKEMON_MOVE_KIND_TRAIL_EFFECT:
                if (mKind != POKEMON_KIND_FOLLOWER) {
                    SpawnMoveTrailEffect(velocity);
                }
                break;
            case POKEMON_MOVE_KIND_HIDE_WHILE_MOVING:
                SpawnHideWhileMovingEffect(velocity, mUpdateFrames);
                break;
        }
    }
    if (mKind == POKEMON_KIND_CAPTURE && mMoveKind == 39 && (mUpdateFrames & 31) == 0) {
        Vec3 effectOffset;
        SetVec(&effectOffset, 0, GetEffectHeight(), 4);
        Vec3 *source = GetPosition();
        Vec3 position;
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        EffectHandle effect;
        SpawnPlainEffect(&effect, this, 0x148, &position, 0, &effectOffset, 0xffff);
    }
    // One species releases effect pairs at intervals that keep growing up to a limit.
    if (mKind == POKEMON_KIND_CAPTURE && GetCharacterId() == SPECIES_RAIKOU_SERIES_ON) {
        if (mEffectSeriesTimer != 0) {
            mEffectSeriesTimer--;
            if (mEffectSeriesTimer == 0) {
                mEffectSeriesTimer = mEffectSeriesInterval;
                mEffectSeriesInterval += mEffectSeriesInterval * 100 / 110;
                if (mEffectSeriesInterval > 0x320) {
                    mEffectSeriesInterval = 0x320;
                }
                Vec3 *seriesSource = GetPosition();
                Vec3 seriesPos;
                seriesPos.x = seriesSource->x;
                seriesPos.y = seriesSource->y;
                seriesPos.z = seriesSource->z;
                EffectHandle seriesEffect;
                SpawnKindFlagEffect(&seriesEffect, this, 0x11e, &seriesPos, 0, 0xffff);
                EffectHandle secondEffect;
                SpawnKindFlagEffect(&secondEffect, this, 0x187, &seriesPos, 0, 0xffff);
            }
        }
    }
    UpdateClipAndShadow(onClipTerrain);
    // One species is cut off at ground level in one animation, and stirs the surface unless well above it.
    if (GetNoInKind() == SPECIES_NO_GYARADOS_F) {
        if (mAnimation == POKEMON_ANIM_HOVER) {
            s32 depth = -GetPosition()->y << 7 >> 16;
            mClipHeight = depth;
            mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
            if (depth >= -96 && (mUpdateFrames & 15) == 0) {
                s32 posX = GetPosition()->x;
                s32 posZ = GetPosition()->z + 0x1000;
                Vec3 centerPos;
                SetVec(&centerPos, posX, 0, posZ);
                SpawnEffectPairAt(&centerPos);
                Vec3 leftPos;
                SetVec(&leftPos, posX - 0x2000, 0, posZ);
                SpawnEffectPairAt(&leftPos);
                Vec3 rightPos;
                SetVec(&rightPos, posX + 0x2000, 0, posZ);
                SpawnEffectPairAt(&rightPos);
            }
        } else {
            mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
        }
    }
}

// Some species leave effects on or beside their path while they move along the ground.
void Pokemon::SpawnMoveTrailEffect(Vec3 *velocity) {
    s32 effectId = 0;
    switch (GetNoInKind()) {
        case SPECIES_NO_BETBETER:
            effectId = 100;
            break;
        case SPECIES_NO_BETBETON:
            effectId = 0x176;
            break;
        case SPECIES_NO_MAGUMAGGU:
            effectId = 0x13f;
            break;
        case SPECIES_NO_MAGUKARUGO:
            effectId = 0x179;
            break;
    }
    if (effectId != 0) {
        if ((mUpdateFrames & 31) == 0) {
            if (velocity->x != 0 || velocity->z != 0) {
                if (GetPosition()->y == 0) {
                    s32 angle = FX_Atan2(velocity->x, velocity->z);
                    angle =
                        WrapRadians(angle + (MapRandomBelow(2) != 0 ? RADIANS_QUARTER_TURN : -RADIANS_QUARTER_TURN));
                    s32 distance = MapRandomBelow(0x400);
                    Vec3 *source = GetPosition();
                    Vec3 position;
                    position.x = source->x;
                    position.y = source->y;
                    position.z = source->z;
                    s32 sine;
                    sine = LookupSin(angle);
                    position.x += -(distance * sine) >> 12;
                    position.z += -(distance * LookupCos(angle)) >> 12;
                    EffectHandle effect;
                    SpawnKindFlagEffect(&effect, this, effectId, &position, 0, 0xffff);
                }
            }
        }
    } else {
        switch (GetNoInKind()) {
            case SPECIES_NO_HITODEMAN:
            case SPECIES_NO_STARMIE:
                if (GetPosition()->y == 0) {
                    if ((mUpdateFrames & 15) == 0) {
                        if (velocity->x != 0 || velocity->z != 0) {
                            SpawnEffect5fPair();
                        }
                    }
                }
                break;
        }
    }
}

void Pokemon::SpawnHideWhileMovingEffect(Vec3 *velocity, s32 frames) {
    s32 scatters = 0;
    if (GetPosition()->y == 0) {
        switch (GetNoInKind()) {
            case SPECIES_NO_DIGDA:
            case SPECIES_NO_DAGTRIO:
                scatters = 1;
                break;
            default:
                if (mKind != POKEMON_KIND_FOLLOWER && mHidden != 0) {
                    scatters = 1;
                }
                break;
        }
    }
    if (scatters != 0 && (frames & 7) == 0) {
        if (velocity->x != 0 || velocity->z != 0) {
            s32 angle = FX_Atan2(velocity->x, velocity->z);
            angle = WrapRadians(angle + (MapRandomBelow(2) != 0 ? RADIANS_QUARTER_TURN : -RADIANS_QUARTER_TURN));
            s32 distance = MapRandomBelow(0x800);
            Vec3 *source = GetPosition();
            Vec3 position;
            position.x = source->x;
            position.y = source->y;
            position.z = source->z;
            s32 sine;
            sine = LookupSin(angle);
            position.x += -(distance * sine) >> 12;
            position.z += -(distance * LookupCos(angle)) >> 12;
            EffectHandle effect;
            SpawnPlainEffect(&effect, this, 0x65, &position, 0, 0, 0xffff);
        }
    }
}

void Pokemon::UpdateShadowAlpha() {
    if (mShadow.mHidden == 0) {
        s32 height = GetPosition()->y;
        if (mMoveKind == POKEMON_MOVE_KIND_HOVER) {
            height = 0;
        } else if (mPokemonFlags & POKEMON_FLAG_REVEAL_FALL_ATTACK) {
            height = 0;
        }
        s32 alpha = 32 - (height >> 31);
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha > 32) {
            alpha = 32;
        }
        if ((u32) alpha < mAlpha) {
            SetShadowAlphaRate(&mShadow, alpha);
        }
    }
}

// Hides or clips the sprite when hidden or on covering terrain and decides whether its shadow shows.
void Pokemon::UpdateClipAndShadow(BOOL onClipTerrain) {
    mHiddenByTerrain = 0;
    u8 hidden = mHidden;
    if (hidden != 0 || onClipTerrain != 0) {
        // A hidden one vanishes; on covering terrain some species are cut off at its height and others vanish too.
        if (hidden != 0) {
            mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        } else if (mRecord->mClipsAtTerrainHeight == 1) {
            s32 terrainHeight = GetRampedTerrainHeight(*this, GetPosition());
            s32 clipHeight = terrainHeight - (GetPosition()->y >> 9);
            if (clipHeight > 0) {
                mClipHeight = clipHeight;
                mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
            } else {
                mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
            }
            mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
        } else {
            mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
            mHiddenByTerrain = 1;
        }
        mShadow.mHidden = 1;
    } else {
        mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
        mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
        u32 state = mState;
        if (state == POKEMON_STATE_WARP || state == POKEMON_STATE_SPAWN_PAIR || state == POKEMON_STATE_HIDDEN_RUN) {
            mShadow.mHidden = 1;
        } else {
            mShadow.mHidden = 0;
        }
    }
    if (mDrawFlags & BILLBOARD_FLAG_CLIPPED) {
        if (IsEffectAlive(&mClipEffect) == FALSE) {
            SpawnEffectBelow(&mClipEffect);
        }
        if (IsEffectAlive(&mClipEffect) != FALSE) {
            Vec3 offset;
            SetVec(&offset, 0, mClipHeight << 9, 0);
            SetEffectOffset(&mClipEffect, offset);
        }
    } else if (IsEffectAlive(&mClipEffect) != FALSE) {
        StopEffectBySerial(&mAccessMap->mEffectMgr, &mClipEffect);
        EffectEmitter *cleared = NULL;
        mClipEffect.mEmitter = cleared;
        if (cleared != NULL) {
            mClipEffect.mSerial = cleared->mSerial;
        } else {
            mClipEffect.mSerial = (s32) cleared;
        }
    }
}

void Pokemon::UpdateHiddenGroundEffect() {
    if (mHidden != 0) {
        mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        mShadow.mHidden = 1;
    } else {
        mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
        if (mMoveKind != POKEMON_MOVE_KIND_HIDDEN_NO_SHADOW) {
            mShadow.mHidden = 0;
        }
    }
    if (mHidden != 0) {
        if (GetPosition()->y <= 0) {
            if ((mUpdateFrames & 31) == 0) {
                SetGroundEffect(TRUE);
            }
            SetGroundEffectLevel(mAlpha);
        }
    }
}

// Places the effects evenly on a flat ellipse around the shape position; each keeps its own height.
void Pokemon::UpdateOrbitEffects() {
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 angle;
    s32 slot;
    for (slot = 0; slot < mOrbitEffectCount; slot++) {
        Vec3 *source = GetShapePosition();
        posX = source->x;
        posY = source->y;
        posZ = source->z;
        if (IsEffectAlive(&mOrbitEffects[slot]) != FALSE) {
            Vec3 position;
            position.x = posX;
            position.y = posY;
            position.z = posZ;
            angle = WrapRadians(mOrbitAngle + slot * (RADIANS_FULL_TURN / mOrbitEffectCount));
            s32 sine;
            sine = LookupSin(angle);
            position.x += -(sine * 0x3000) >> 12;
            position.z += -(LookupCos(angle) * 0x1800) >> 12;
            EffectHandle *effect = (EffectHandle *) ((u8 *) mOrbitEffects + slot * 8);
            position.y = GetEffectPos(effect)->y;
            SetEffectPos(effect, &position);
        }
    }
    mOrbitAngle = WrapRadians(mOrbitAngle + 0x8e);
}

void Pokemon::UpdateActionEffect(Vec3 *velocity) {
    if (mActionEffectTimer != 0) {
        if (mMoveKind == POKEMON_MOVE_KIND_WEAVE_FLY) {
            UpdateAlphaFadeOutIn();
            return;
        }
        switch (GetIdleAction()) {
            case POKEMON_IDLE_ACTION_FADE:
                if ((mUpdateFrames & 3) == 0) {
                    AdvanceFade();
                }
                break;
            case POKEMON_IDLE_ACTION_ACTION_EFFECT:
                DecrementActionEffectTimer(this);
                break;
        }
    }
}

void Pokemon::UpdateAlphaFadeOutIn() {
    if ((mUpdateFrames & 3) == 0) {
        u32 alpha = mAlpha;
        switch (mActionEffectTimer) {
            case 1:
                if (alpha > 1) {
                    mAlpha = alpha - 1;
                    alpha = alpha - 1;
                    SetShadowAlphaRate(&mShadow, alpha);
                }
                if (alpha <= 1) {
                    mActionEffectTimer = 2;
                }
                break;
            case 2:
                if (alpha < 31) {
                    mAlpha = alpha + 1;
                    alpha = alpha + 1;
                    SetShadowAlphaRate(&mShadow, alpha);
                }
                if (alpha >= 31) {
                    mAlpha = 30;
                    mActionEffectTimer = 0;
                }
                break;
        }
    }
}

// One fade step per call, out or in by the direction set.
void Pokemon::AdvanceFade() {
    u32 level = mAlpha;
    switch (mActionEffectTimer) {
        case 1:
            if (level > 1) {
                mAlpha = level - 1;
                SetShadowAlphaRate(&mShadow, level - 1);
                if (level - 1 == 0) {
                    mHidden = 1;
                }
            }
            break;
        case 2:
            if (level < 31) {
                mAlpha = level + 1;
                SetShadowAlphaRate(&mShadow, level + 1);
                if (level + 1 >= 31) {
                    mAlpha = 30;
                }
                mHidden = 0;
            }
            break;
    }
}
