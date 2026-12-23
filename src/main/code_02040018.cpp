#include "main/code_02040018.h"
#include "main/code_0203f27c.h"
#include "main/code_02006e80.h"
#include "main/code_02092d04.h"
#include "main/code_0204124c.h"
#include "main/code_02040d7c.h"
#include "main/code_02042b98.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_02058828.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_02007bc4.h"
#include "main/code_0204307c.h"
#include "main/code_020567c4.h"
#include "main/code_0205683c.h"
#include "main/code_0201dba4.h"

#pragma thumb on

static inline s32 GetFocusHeading(Pokemon *pokemon);

Vec3 GetPointPastFocus(Pokemon *a) {
    s32 d = a->mRecord->mSize;
    d = d + d;
    Vec3 p = GetFocusPosition(a);
    s32 s = GetPokemonPointHeading(a, p);
    d = 0x80 - d;
    s32 c;
    if (s >= 0) {
        c = gSinCosTable[(((s << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        c = -gSinCosTable[(((-s << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    p.x = p.x + d * -(c >> 3);
    if (s < 0) {
        s = -s;
    }
    s32 k = gSinCosTable[(((s << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    p.z = p.z + d * -(k >> 3);
    return p;
}

// Find the capture line end in sight, keeping to one already seen
BOOL FindLineEndInSight(Pokemon *character, Vec3 *outPosition, s32 *outHeading, s32 *outDistance) {
    s32 v3 = character->GetFarDistance();
    s32 d1;
    s32 d2;
    s32 g1;
    s32 g2;
    s32 f1 = 0;
    s32 f2 = 0;
    s32 e1;
    s32 e2;
    Vec3 *o1;
    Vec3 *o2;
    Vec3 v1;
    Vec3 v2;
    s32 m = character->mSightedLineEnd;
    if (GetLineTailMapPos(&v1) != 0) {
        v1.z = v1.z + character->mTargetHeight;
        o1 = character->GetPosition();
        d1 = ComputeLength2D(o1->x - v1.x, character->GetPosition()->z - v1.z);
        if (m != 0 || d1 < v3) {
            e1 = character->GetPosition()->z - v1.z;
            g1 = WrapRadians(FX_Atan2(character->GetPosition()->x - v1.x, e1));
            if (m != 0 || character->IsHeadingInView(g1) != 0) {
                f1 = 1;
            }
        }
    }
    if (GetLineHeadMapPos(&v2) != 0) {
        v2.z = v2.z + character->mTargetHeight;
        o2 = character->GetPosition();
        d2 = ComputeLength2D(o2->x - v2.x, character->GetPosition()->z - v2.z);
        if (m != 0 || d2 < v3) {
            e2 = character->GetPosition()->z - v2.z;
            g2 = WrapRadians(FX_Atan2(character->GetPosition()->x - v2.x, e2));
            if (m != 0 || character->IsHeadingInView(g2) != 0) {
                f2 = 1;
            }
        }
    }
    if (m == 0) {
        m = character->mRecord->mCaptureParams->mPreferredLineEnd;
    }
    switch (m) {
        case 1:
            if (f1 != 0 || f2 != 0) {
                outPosition->x = v1.x;
                outPosition->y = v1.y;
                outPosition->z = v1.z;
                *outHeading = g1;
                *outDistance = d1;
                character->mSightedLineEnd = m;
                return TRUE;
            }
            break;
        case 2:
            if (f1 != 0 || f2 != 0) {
                outPosition->x = v2.x;
                outPosition->y = v2.y;
                outPosition->z = v2.z;
                *outHeading = g2;
                *outDistance = d2;
                character->mSightedLineEnd = m;
                return TRUE;
            }
            break;
        default:
            if (f1 != 0 && f2 != 0) {
                if (d1 < d2) {
                    outPosition->x = v1.x;
                    outPosition->y = v1.y;
                    outPosition->z = v1.z;
                    *outHeading = g1;
                    *outDistance = d1;
                    character->mSightedLineEnd = 1;
                } else {
                    outPosition->x = v2.x;
                    outPosition->y = v2.y;
                    outPosition->z = v2.z;
                    *outHeading = g2;
                    *outDistance = d2;
                    character->mSightedLineEnd = 2;
                }
                return TRUE;
            } else if (f1 != 0) {
                outPosition->x = v1.x;
                outPosition->y = v1.y;
                outPosition->z = v1.z;
                *outHeading = g1;
                *outDistance = d1;
                character->mSightedLineEnd = 1;
                return TRUE;
            } else if (f2 != 0) {
                outPosition->x = v2.x;
                outPosition->y = v2.y;
                outPosition->z = v2.z;
                *outHeading = g2;
                *outDistance = d2;
                character->mSightedLineEnd = 2;
                return TRUE;
            }
            break;
    }
    return FALSE;
}

Vec3 PickWanderPoint(Pokemon *character) {
    Vec3 point;
    if (character->mKind == 0) {
        Vec3 t = character->mHomePosition;
        s32 g = character->GetHomeAreaExtent();
        point.y = t.y;
        s32 h = g >> 3;
        s32 z = t.z;
        do {
            point.x = t.x + (MapRandomSigned(h) << 3);
            point.z = z + (MapRandomSigned(h) << 3);
        } while (character->IsBlockedPosition(&point) != 0);
    } else if (character->mKind == 1) {
        point.x = character->mFollowPoint.x;
        point.y = character->mFollowPoint.y;
        point.z = character->mFollowPoint.z;
    } else if (character->mKind == 2) {
        s32 p;
        s32 q;
        s32 u;
        s32 v;
        switch (character->mRecord->mCaptureParams->mWanderAreaKind) {
            case 1:
                p = 0x40;
                q = 0x4a;
                u = 0xc0;
                v = 0xa2;
                break;
            case 2:
                p = 0x50;
                q = 0x46;
                u = 0xb0;
                v = 0x8e;
                break;
            case 3:
                p = 0x12;
                q = 0x5a;
                u = 0xee;
                v = 0xb4;
                break;
            case 4:
                p = 0x20;
                q = 0x50;
                u = 0xe0;
                v = 0xa2;
                break;
            default:
                p = 0x20;
                q = 0x3d;
                u = 0xe0;
                v = 0xaa;
                break;
        }
        point = GetMapOrigin(&character->mUnk_00);
        point.x = point.x + ((p + MapRandomBelow(u - p)) << 9);
        point.z = point.z + ((q + MapRandomBelow(v - q)) << 9);
    } else {
        Vec3 *g = &character->mHomePosition;
        point.x = g->x;
        point.y = g->y;
        point.z = g->z;
    }
    return point;
}

// Choose the next point to move to
void PickMoveTarget(Pokemon *a) {
    u32 v4;
    s32 i;
    u32 r;
    s32 v6;
    s32 v7;
    Vec3 q;
    Vec3 v;
    s32 f;
    if (a->GetNoInKind() == 0xd4 && a->mKind == 2 && a->mState == 11) {
        v = GetPointPastFocus(a);
    } else {
        a->GetMoveDistanceRange(&v6, &v7);
        f = 0;
        if (a->mKind == 0 || a->mKind == 2) {
            r = a->GetRandomTargetChance();
            if (r != 0) {
                if (MapRandomBelow(100) < r) {
                    if (a->mKind == 2 && IsFullyInView(a) == 0) {
                        v4 = a->mRecord->mCaptureParams->mRandomTargetChance[1];
                        if (v4 != 0) {
                            if (MapRandomBelow(100) < v4) {
                                f = 1;
                            }
                        }
                    } else {
                        f = 1;
                    }
                }
            }
        }
        if (f != 0) {
            v = PickOffViewPoint(a);
        } else {
            for (i = 0; i < 8; i++) {
                v = PickWanderPoint(a);
                s32 t = GetPokemonPointDistance(a, v);
                if (t >= v6 && t <= v7) {
                    if (a->mFlying != 0) {
                        break;
                    }
                    s32 s = a->GetTargetHeading();
                    q = *a->GetPosition();
                    s32 c;
                    if (s >= 0) {
                        c = gSinCosTable[(((s << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        c = -gSinCosTable[(((-s << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    q.x = q.x - c;
                    if (s < 0) {
                        s = -s;
                    }
                    q.z = q.z - gSinCosTable[(((s << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                    if (a->IsBlockedPosition(&q) == 0) {
                        break;
                    }
                }
                if (v6 == 0 && v7 == 0) {
                    a->mTurnOnly = 1;
                    break;
                }
                if (i == 7 && a->mKind == 0 && a->mKind == 2) {
                    Vec3 *g = &a->mHomePosition;
                    v.x = g->x;
                    v.y = g->y;
                    v.z = g->z;
                    v.x = v.x + (MapRandomSigned(v6 >> 3) << 8);
                    v.z = v.z + (MapRandomSigned(v6 >> 3) << 8);
                    break;
                }
            }
        }
    }
    a->mTarget.x = v.x;
    a->mTarget.y = v.y;
    a->mTarget.z = v.z;
}

Vec3 GetViewSidePoint(Pokemon *character, int farSide) {
    Vec3 position = *character->GetPosition();
    ScreenPoint screenPos = GetMapScreenPosition(&character->mUnk_00, &position);
    s32 screenX;
    if (farSide != 0) {
        if (screenPos.mX > 0x80) {
            screenX = 0x20;
        } else {
            screenX = 0xe0;
        }
    } else {
        if (screenPos.mX < 0x80) {
            screenX = 0x20;
        } else {
            screenX = 0xe0;
        }
    }
    position.x = position.x + ((screenX - screenPos.mX) << 9);
    if (screenPos.mY < 0x20) {
        position.z = position.z + ((0x20 - screenPos.mY) << 9);
    } else if (screenPos.mY > 0xa0) {
        position.z = position.z + ((0xa0 - screenPos.mY) << 9);
    }
    return position;
}

BOOL IsNearViewSide(Pokemon *character) {
    ScreenPoint screenPos = GetMapScreenPosition(&character->mUnk_00, character->GetPosition());
    if (screenPos.mX < 0x40 || screenPos.mX > 0xc0) {
        return TRUE;
    }
    return FALSE;
}

BOOL HasRisenOutOfView(Pokemon *character) {
    s32 margin = character->mRecord->mSize << 9;
    if (character->GetNoInKind() == 0x52) {
        margin = 0xc0;
    } else {
        margin = margin + (margin >> 1);
    }
    ScreenPoint screenPos = GetMapScreenPosition(&character->mUnk_00, character->GetPosition());
    if (screenPos.mY << 9 < -margin) {
        if (character->GetPosition()->y > 0xc000) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsHeadingOutOfView(Pokemon *character) {
    Vec3 origin = GetMapOrigin(&character->mUnk_00);
    Vec3 position = *character->GetPosition();
    if (position.x > origin.x + 0x5000 && position.x < origin.x + 0x1b000 && position.z > origin.z + 0x5000 &&
        position.z < origin.z + 0x13000) {
        return FALSE;
    }
    s32 turn = ComputeTurnStep(character->mHeading, WrapRadians(GetFocusHeading(character)), 0x3243);
    if (turn < 0) {
        turn = -turn;
    }
    if (turn < 0x10c1) {
        return FALSE;
    }
    return TRUE;
}

BOOL IsFullyInView(Pokemon *character) {
    Vec3 origin = GetMapOrigin(&character->mUnk_00);
    Vec3 position = *character->GetPosition();
    s32 radius = character->mRecord->mSize << 9;
    s32 margin = radius + (radius >> 1);
    if (position.x > origin.x + margin) {
        if (position.x < origin.x - margin + 0x20000) {
            if (position.z - position.y > origin.z + margin) {
                if (position.z - position.y < origin.z - margin + 0x18000) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

BOOL IsFlyingOrGrounded(Pokemon *a) {
    if (a->mFlying != 0) {
        return TRUE;
    }
    if (a->GetPosition()->y == 0) {
        return TRUE;
    }
    return FALSE;
}

u32 Map::GetTimeRemaining() {
    return 0;
}

static inline s32 GetFocusHeading(Pokemon *pokemon) {
    Vec3 position;
    {
        const Vec3 &focus = GetFocusPosition(pokemon);
        position.x = focus.x;
        position.y = focus.y;
        position.z = focus.z;
    }
    return pokemon->GetPointHeading(&position);
}

// The character's time or the map's time is running out, or it was told to leave
BOOL ShouldLeaveMap(Pokemon *a) {
    if (gModeMgr->IsTrialRequested(0) != 0) {
        return FALSE;
    }
    if (a->mUnk_00->GetTimeRemaining() < 60) {
        return TRUE;
    }
    if (a->mTimeLimitTimer == 0) {
        if (a->GetTimeLimitSeconds() != 0) {
            return TRUE;
        }
    }
    if (a->mLeaveRequested != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsNotInHiddenWait(Pokemon *a) {
    switch (a->mState) {
        case 21:
            return FALSE;
    }
    return TRUE;
}

void RequestStopFollowing(Pokemon *a) {
    a->mStopFollowingRequested = 1;
}

BOOL IsSpecies231Or233Or235Captured(Pokemon *a) {
    int v = a->GetCharacterId();
    if (v == 0xe7 || v == 0xe9 || v == 0xeb) {
        if (a->mCaptureOrder != 0) {
            if (a->GetCapturePercent() >= 100) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

Pokemon *SpawnPokemonFromCharacter(Pokemon *character, int species, Vec3 *position, int heading) {
    PokemonSpawnParams params;
    params.mSpecies = species;
    params.mKind = character->mKind;
    params.mPokemonFlags = 0;
    params.mPosition.x = position->x;
    params.mPosition.y = position->y;
    params.mPosition.z = position->z;
    params.mHeading = heading;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = 1;
    params.mUnk_2a = 0;
    params.mUnk_2c = character;
    return new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, character->mUnk_00);
}

Yakumono *SpawnYakumonoFromCharacter(Pokemon *character, int yakumonoId, Vec3 *position) {
    MapObjectSpawnParams params;
    params.mObjectId = yakumonoId;
    params.mPosition.x = position->x;
    params.mPosition.y = position->y;
    params.mPosition.z = position->z;
    params.mSpawnMapId = character->GetSpawnMapId();
    params.mSpawnId = character->GetSpawnId();
    Yakumono *yakumono = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&params, character->mUnk_00);
    SetSpawnSlotCharacter(character->mUnk_00->mSpawnMgr, yakumono, character->mSpawnId);
    yakumono->mSpawnCharacterId = character->mSpawnCharacterId;
    return yakumono;
}

// Effect flags that depend on mKind
u16 GetCharacterEffectFlags(Pokemon *a) {
    int g = 1;
    int v = a->mKind;
    if (v != 1 && v != 3) {
        g = 0;
    }
    u16 r = g ? 0 : 0x11;
    if (v == 3) {
        r = r | 4;
    }
    return r;
}

void SpawnCharacterEffect(Unk0206a318C *handle, Pokemon *character, u32 effectId, Vec3 *position, Vec3 *direction,
                          Vec3 *offset, u16 duration) {
    u16 u = GetCharacterEffectFlags(character);
    if (effectId == 0x123) {
        u = u | 6;
    }
    if (effectId - 0x19c <= 1) {
        u = 4;
    }
    EffectEmitter *r = SpawnEffect(&character->mUnk_00->mEffectMgr, effectId, character, position, direction, offset,
                                   duration, u, character->mEffectStrength, EFFECT_END_ANIM_LOOPS);
    SetEffectHandle(handle, r);
    SetEffectViewCull(handle, FALSE);
}

#pragma thumb off
