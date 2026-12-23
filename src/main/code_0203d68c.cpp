#include "main/code_0203d68c.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02040018.h"
#include "main/code_0203ce74.h"
#include "main/code_0203d61c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203f27c.h"
#include "main/code_02041f44.h"
#include "main/code_02042ab4.h"
#include "main/code_0204307c.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0204487c.h"
#include "main/code_02058084.h"
#include "main/code_02090a0c.h"
#include "main/code_0206b4ac.h"
#include "main/code_0206eb40.h"
#include "main/code_0206ec18.h"
#include "main/code_02022808.h"
#include "main/code_0206efd8.h"
#include "main/code_02047210.h"

#pragma thumb on

void UnkStruct_020346f0::SpawnOrbitEffects() {
    for (s32 slot = 0; slot < mUnk_5f0; slot++) {
        Vec3 *source = vfunc_80();
        Vec3 position;
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        if (IsEffectAlive(&mUnk_574[slot]) == 0) {
            Unk0206a318C effect;
            SpawnKindFlagEffect(&effect, this, 0x127, &position, 0, 0xffff);
            mUnk_574[slot].mUnk_00 = effect.mUnk_00;
            mUnk_574[slot].mUnk_04 = effect.mUnk_04;
        }
    }
}

void UnkStruct_020346f0::UpdateMoveEffects(Vec3 *velocity) {
    if (mUnk_418 & 0x10) {
        UpdateOrbitEffects();
        if (mSlowed != 0 && (mUpdateFrames & 31) == 0) {
            SpawnSlowedEffect();
        }
        if (mUnk_626 != 0) {
            UpdateHiddenGroundEffect();
        } else {
            UpdateTerrainAndKindEffects(velocity);
            UpdateShadowAlpha();
        }
    }
}

void UnkStruct_020346f0::UpdateTerrainAndKindEffects(Vec3 *velocity) {
    s32 onClipTerrain = 0;
    s32 skipKindEffect = 0;
    s32 terrain = GetProbeTerrainAt(&mUnk_2fc, vfunc_76());
    switch (terrain) {
        case 0x100:
            if (vfunc_76()->y == 0) {
                if ((mUpdateFrames & 15) == 0) {
                    SpawnEffect53Pair();
                }
                onClipTerrain = 1;
                skipKindEffect = onClipTerrain;
            }
            break;
        case 8:
        case 16:
            if (vfunc_76()->y == 0) {
                if (mMoveKind != 26) {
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
            if (vfunc_76()->y == 0) {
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
            case 11:
                if (mKind != 1) {
                    SpawnMoveKind11Effect(velocity);
                }
                break;
            case 9:
                SpawnMoveKind9Effect(velocity, mUpdateFrames);
                break;
        }
    }
    if (mKind == 2 && mMoveKind == 39 && (mUpdateFrames & 31) == 0) {
        Vec3 effectOffset;
        SetVec(&effectOffset, 0, GetEffectHeight(), 4);
        Vec3 *source = vfunc_76();
        Vec3 position;
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        Unk0206a318C effect;
        SpawnPlainEffect(&effect, this, 0x148, &position, 0, &effectOffset, 0xffff);
    }
    if (mKind == 2 && vfunc_4() == 137) {
        if (mUnk_706 != 0) {
            mUnk_706--;
            if (mUnk_706 == 0) {
                mUnk_706 = mUnk_704;
                mUnk_704 += mUnk_704 * 100 / 110;
                if (mUnk_704 > 0x320) {
                    mUnk_704 = 0x320;
                }
                Vec3 *seriesSource = vfunc_76();
                Vec3 seriesPos;
                seriesPos.x = seriesSource->x;
                seriesPos.y = seriesSource->y;
                seriesPos.z = seriesSource->z;
                Unk0206a318C seriesEffect;
                SpawnKindFlagEffect(&seriesEffect, this, 0x11e, &seriesPos, 0, 0xffff);
                Unk0206a318C secondEffect;
                SpawnKindFlagEffect(&secondEffect, this, 0x187, &seriesPos, 0, 0xffff);
            }
        }
    }
    UpdateClipAndShadow(onClipTerrain);
    if (vfunc_7() == 82) {
        if (mAnimation == 12) {
            s32 depth = -vfunc_76()->y << 7 >> 16;
            mUnk_8a = depth;
            mUnk_8c |= 2;
            if (depth >= -96 && (mUpdateFrames & 15) == 0) {
                s32 posX = vfunc_76()->x;
                s32 posZ = vfunc_76()->z + 0x1000;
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
            mUnk_8c &= ~2;
        }
    }
}

void UnkStruct_020346f0::SpawnMoveKind11Effect(Vec3 *velocity) {
    s32 effectId = 0;
    switch (vfunc_7()) {
        case 55:
            effectId = 100;
            break;
        case 56:
            effectId = 0x176;
            break;
        case 117:
            effectId = 0x13f;
            break;
        case 118:
            effectId = 0x179;
            break;
    }
    if (effectId != 0) {
        if ((mUpdateFrames & 31) == 0) {
            if (velocity->x != 0 || velocity->z != 0) {
                if (vfunc_76()->y == 0) {
                    s32 angle = FX_Atan2(velocity->x, velocity->z);
                    angle = WrapRadians(angle + (MapRandomBelow(2) != 0 ? 0x1922 : -0x1922));
                    s32 distance = MapRandomBelow(0x400);
                    Vec3 *source = vfunc_76();
                    Vec3 position;
                    position.x = source->x;
                    position.y = source->y;
                    position.z = source->z;
                    s32 sine;
                    if (angle >= 0) {
                        sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    position.x += -(distance * sine) >> 12;
                    if (angle < 0) {
                        angle = -angle;
                    }
                    position.z += -(distance * gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12;
                    Unk0206a318C effect;
                    SpawnKindFlagEffect(&effect, this, effectId, &position, 0, 0xffff);
                }
            }
        }
    } else {
        switch (vfunc_7()) {
            case 72:
            case 73:
                if (vfunc_76()->y == 0) {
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

void UnkStruct_020346f0::SpawnMoveKind9Effect(Vec3 *velocity, int frames) {
    s32 scatters = 0;
    if (vfunc_76()->y == 0) {
        switch (vfunc_7()) {
            case 28:
            case 29:
                scatters = 1;
                break;
            default:
                if (mKind != 1 && mHidden != 0) {
                    scatters = 1;
                }
                break;
        }
    }
    if (scatters != 0 && (frames & 7) == 0) {
        if (velocity->x != 0 || velocity->z != 0) {
            s32 angle = FX_Atan2(velocity->x, velocity->z);
            angle = WrapRadians(angle + (MapRandomBelow(2) != 0 ? 0x1922 : -0x1922));
            s32 distance = MapRandomBelow(0x800);
            Vec3 *source = vfunc_76();
            Vec3 position;
            position.x = source->x;
            position.y = source->y;
            position.z = source->z;
            s32 sine;
            if (angle >= 0) {
                sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            position.x += -(distance * sine) >> 12;
            if (angle < 0) {
                angle = -angle;
            }
            position.z += -(distance * gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 12;
            Unk0206a318C effect;
            SpawnPlainEffect(&effect, this, 0x65, &position, 0, 0, 0xffff);
        }
    }
}

void UnkStruct_020346f0::UpdateShadowAlpha() {
    if (mUnk_520.mHidden == 0) {
        s32 height = vfunc_76()->y;
        if (mMoveKind == 20) {
            height = 0;
        } else if (mPokemonFlags & 0x80) {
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
            SetShadowAlphaRate(&mUnk_520, alpha);
        }
    }
}

void UnkStruct_020346f0::UpdateClipAndShadow(int onClipTerrain) {
    mUnk_665 = 0;
    u8 hidden = mHidden;
    if (hidden != 0 || onClipTerrain != 0) {
        if (hidden != 0) {
            mUnk_8c |= 1;
        } else if (mRecord->mUnk_13 == 1) {
            s32 terrainHeight = GetRampedTerrainHeight(&mUnk_2fc, vfunc_76());
            s32 clipHeight = terrainHeight - (vfunc_76()->y >> 9);
            if (clipHeight > 0) {
                mUnk_8a = clipHeight;
                mUnk_8c |= 2;
            } else {
                mUnk_8c &= ~2;
            }
            mUnk_8c &= ~1;
        } else {
            mUnk_8c |= 1;
            mUnk_665 = 1;
        }
        mUnk_520.mHidden = 1;
    } else {
        mUnk_8c &= ~2;
        mUnk_8c &= ~1;
        u32 state = mState;
        if (state == 43 || state == 52 || state == 54) {
            mUnk_520.mHidden = 1;
        } else {
            mUnk_520.mHidden = 0;
        }
    }
    if (mUnk_8c & 2) {
        if (IsEffectAlive(&mUnk_554) == 0) {
            SpawnEffectBelow(&mUnk_554);
        }
        if (IsEffectAlive(&mUnk_554) != 0) {
            Vec3 offset;
            SetVec(&offset, 0, mUnk_8a << 9, 0);
            SetEffectOffset(&mUnk_554, &offset);
        }
    } else if (IsEffectAlive(&mUnk_554) != 0) {
        StopEffectBySerial(&mUnk_2f8->mUnk_19b0, &mUnk_554);
        EffectEmitter *cleared = NULL;
        mUnk_554.mUnk_00 = cleared;
        if (cleared != 0) {
            mUnk_554.mUnk_04 = cleared->mSerial;
        } else {
            mUnk_554.mUnk_04 = (s32) cleared;
        }
    }
}

void UnkStruct_020346f0::UpdateHiddenGroundEffect() {
    if (mHidden != 0) {
        mUnk_8c |= 1;
        mUnk_520.mHidden = 1;
    } else {
        mUnk_8c &= ~1;
        if (mMoveKind != 28) {
            mUnk_520.mHidden = 0;
        }
    }
    if (mHidden != 0) {
        if (vfunc_76()->y <= 0) {
            if ((mUpdateFrames & 31) == 0) {
                SetGroundEffect(1);
            }
            SetGroundEffectLevel(mAlpha);
        }
    }
}

void UnkStruct_020346f0::UpdateOrbitEffects() {
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 angle;
    s32 slot;
    for (slot = 0; slot < mUnk_5f0; slot++) {
        Vec3 *source = vfunc_80();
        posX = source->x;
        posY = source->y;
        posZ = source->z;
        if (IsEffectAlive(&mUnk_574[slot]) != 0) {
            Vec3 position;
            position.x = posX;
            position.y = posY;
            position.z = posZ;
            angle = WrapRadians(mUnk_5ec + slot * (0x6488 / mUnk_5f0));
            s32 sine;
            if (angle >= 0) {
                sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            position.x += -(sine * 0x3000) >> 12;
            if (angle < 0) {
                angle = -angle;
            }
            position.z += -(gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1800) >> 12;
            Unk0206a318C *effect = (Unk0206a318C *) ((u8 *) mUnk_574 + slot * 8);
            position.y = GetEffectPos(effect)->y;
            SetEffectPos(effect, &position);
        }
    }
    mUnk_5ec = WrapRadians(mUnk_5ec + 0x8e);
}

void UnkStruct_020346f0::UpdateActionEffect(Vec3 *velocity) {
    if (mUnk_680 != 0) {
        if (mMoveKind == 18) {
            UpdateAlphaFadeOutIn();
            return;
        }
        switch (GetIdleAction()) {
            case 8:
                if ((mUpdateFrames & 3) == 0) {
                    AdvanceFade();
                }
                break;
            case 9:
                DecrementActionEffectTimer(this);
                break;
        }
    }
}

void UnkStruct_020346f0::UpdateAlphaFadeOutIn() {
    if ((mUpdateFrames & 3) == 0) {
        u32 alpha = mAlpha;
        switch (mUnk_680) {
            case 1:
                if (alpha > 1) {
                    mAlpha = alpha - 1;
                    alpha = alpha - 1;
                    SetShadowAlphaRate(&mUnk_520, alpha);
                }
                if (alpha <= 1) {
                    mUnk_680 = 2;
                }
                break;
            case 2:
                if (alpha < 31) {
                    mAlpha = alpha + 1;
                    alpha = alpha + 1;
                    SetShadowAlphaRate(&mUnk_520, alpha);
                }
                if (alpha >= 31) {
                    mAlpha = 30;
                    mUnk_680 = 0;
                }
                break;
        }
    }
}
