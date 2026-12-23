#include "Pokemon/segment_chain.h"
#include "Pokemon/segment_desc_name.h"
#include "Pokemon/segment_chain_alloc.h"
#include "Runtime/string_append_and_compare.h"
#include "Runtime/string_copy.h"
#include "Pokemon/segment_anim_random.h"
#include "Map/map.h"
#include "Pokemon/segment_chain_species.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/segment_chain_data_get.h"
#include "Pokemon/segment_chain_data_119.h"
#include "Pokemon/segment_anim_set_get.h"
#include "types.h"
#include "Sprite/billboard_anim_restart.h"
#include "Sprite/billboard_animator_reset.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/segment_trail_points.h"
#include "Pokemon/pokemon_data_file_ref.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Sprite/billboard_set_data_restart.h"
#include "Sprite/billboard_animator.h"
#include "Sprite/billboard_animator_direction.h"
#include "Player/player.h"
#include "Math/vector_arithmetic.h"
#include "Runtime/array_construct.h"
#include "Player/player_state_update.h"
#include "Pokemon/segment_chain_destruct.h"
#include "Character/character_mgr.h"
#include "Sprite/billboard_pool_free.h"
#include "Collision/hit_area_remove_by_serial.h"
#include "Runtime/array_cleanup.h"
#include "Pokemon/segment_chain_animate.h"
#include "fixed_arctangent.h"
#include "Pokemon/segment_chain_draw.h"
#include "Character/control_stubs_and_toon_table.h"
#include "Sprite/billboard_get_color.h"
#include "Sprite/billboard_set_color.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "registers.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "Pokemon/segment_placement.h"
#include "Pokemon/segment_trail_sample.h"
#include "Pokemon/segment_trail_record.h"
#include "Sprite/billboard_position_colors.h"
#include "Sprite/anim_player_set.h"
#include "Pokemon/segment_chain_advance.h"
#include "Pokemon/segment_hit_areas.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_vector_operations.h"
#include "Pokemon/segment_trail_extend_old.h"
#include "Pokemon/segment_trail_start.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Collision/hit_area_add.h"
#include "Collision/hit_area_find.h"
#include "Pokemon/segment_set_animation.h"
#include "Pokemon/segment_position.h"

// Animation names by body part; sebire is the fourth, which alternates with body in the Haganeil chain.
static char gStandNeckName[] = "stand_neck";
static char gStandBodyName[] = "stand_body";
static char gStandTailName[] = "stand_tail";
static char gStandSebireName[] = "stand_sebire";
static char gAbilityTailName[] = "ability_tail";
static char gAbilityBodyName[] = "ability_body";
static char gAbilityNeckName[] = "ability_neck";
static char gAbilitySebireName[] = "ability_sebire";
static const char *gSegmentAnimNames[2][4] = {
    {gStandBodyName, gStandNeckName, gStandTailName, gStandSebireName},
    {gAbilityBodyName, gAbilityNeckName, gAbilityTailName, gAbilitySebireName},
};
static char gSegmentDescName[0x20];
SegmentChainSlot gSegmentChainSlots[3];

// Animation name of one body part for the stand or ability set.
char *BuildSegmentDescName(s32 animSet, s32 part) {
    strcpy(gSegmentDescName, gSegmentAnimNames[animSet][part]);
    strcat(gSegmentDescName, "ObjDesc");
    return gSegmentDescName;
}

u32 GetRandomAnimAdvanceCount() {
    return RandomBelow(&gMapMgr->mRandom, 0x200) >> 6;
}

BOOL HasSegmentChain(s32 kind) {
    if (kind == SPECIES_HAGANEIL) {
        return TRUE;
    }
    return FALSE;
}

const SegmentChainData *GetSegmentChainData(int kind) {
    if (kind == SPECIES_HAGANEIL) {
        return GetHaganeilChainData();
    }
    return NULL;
}

s32 GetSegmentAnimSet(s32 kind) {
    switch (kind) {
        case 0:
            return 0;
        case 5:
            return 1;
    }
    return 0;
}

static inline void SetScaleFromVec(Billboard *billboard, Vec3 *scale) {
    billboard->mScale.x = scale->x;
    billboard->mScale.y = scale->y;
    billboard->mScale.z = scale->z;
}

static inline void SetScaleXy(Billboard *billboard, s32 scale) {
    billboard->mScale.x = scale;
    billboard->mScale.y = scale;
    billboard->mScale.z = 0x1000;
}

static inline void InitSegmentAnimator(BillboardAnimator *animator, Billboard *billboard, ObjDescEntry **dataTable) {
    ResetBillboardAnimator(animator);
    animator->mBillboard = billboard;
    animator->mDataTable = dataTable;
}

static inline void StartSegmentAnimator(BillboardAnimator *animator) {
    if (animator->mBillboard != NULL && *animator->mDataTable != NULL) {
        SetBillboardDataAndRestart(*animator->mBillboard, *animator->mDataTable);
        animator->mAnimId = 0;
        animator->mPrevFrameIndex = -1;
        animator->mFrameIndex = 0;
        animator->mFrameFraction = 0;
        UpdateBillboardDirection(animator);
    }
}

// Builds the body segments of a Pokemon from its table entry, each at a random point of its animation.
SegmentChain::SegmentChain(Pokemon *character, s32 kind)
    : mOwner(character), mDistanceMoved(0), mOwnerAnimStepCount(0), mTrailHead(0), mFlags(0), mAnimSet(0),
      mHitTargetMask(HIT_AREA_TARGET_CAPTURE_LINE), mHitTypeBits(0) {
    unsigned long i;
    u32 j;
    Vec3 scale;
    if (kind == 0) {
        kind = character->GetCharacterId();
    }
    mData = GetSegmentChainData(kind);
    mFlags = mData->mFlags;
    mFlags |= SEGMENT_CHAIN_FILL_TRAIL;
    if (mData == NULL) {
        mFlags &= ~SEGMENT_CHAIN_ENABLED;
        return;
    }
    mFlags |= SEGMENT_CHAIN_HIT_AREAS_ENABLED;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            mAnimations[i][j] = character->FindPokemonDataFileRefEntry(BuildSegmentDescName(i, j));
        }
    }
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    for (i = 0; i < mData->mSegmentCount; i++) {
        u32 advanceCount;
        u32 step;
        mBillboards[i] = AllocBillboard(gBillboardPool);
        SetScaleFromVec(mBillboards[i], &scale);
        InitSegmentAnimator(&mSegments[i], mBillboards[i], &mAnimations[mAnimSet][mData->mSegmentDefs[i].mPart]);
        SetScaleXy(mSegments[i].mBillboard, mData->mSegmentDefs[i].mScale);
        StartSegmentAnimator(&mSegments[i]);
        advanceCount = GetRandomAnimAdvanceCount();
        UpdateBillboardDirection(&mSegments[i]);
        for (step = 0; step < advanceCount; step++) {
            AdvanceBillboardAnimator(&mSegments[i]);
        }
    }
    for (i = 0; i < 32; i++) {
        mHitAreaIds[i] = 0;
    }
    {
        Vec3 *ownerPos = character->GetPosition();
        mLastOwnerPos.x = ownerPos->x;
        mLastOwnerPos.y = ownerPos->y;
        mLastOwnerPos.z = ownerPos->z;
    }
}

SegmentChain::~SegmentChain() {
    HitAreaList *hitAreas;
    u32 i;
    if (gMapMgr != NULL && gMapMgr->mCurrentMap != NULL &&
        (hitAreas = &gMapMgr->mCurrentMap->mHitAreas.mActiveList) != NULL) {
        for (i = 0; i < 32; i++) {
            if (mHitAreaIds[i] != 0) {
                RequestHitAreaRemovalBySerial(hitAreas, mHitAreaIds[i]);
            }
        }
    }
    for (i = 0; i < mData->mSegmentCount; i++) {
        FreeBillboard(gBillboardPool, mBillboards[i]);
    }
}

// Keeps count of how far the owner has travelled and animates every body segment.
void AnimateSegmentChain(SegmentChain *chain, s32 animKind) {
    u8 flags = chain->mFlags;
    BOOL enabled;
    if ((flags & SEGMENT_CHAIN_ENABLED) == 0) {
        enabled = FALSE;
    } else {
        enabled = TRUE;
    }
    if (enabled != FALSE) {
        BOOL animating;
        if ((flags & SEGMENT_CHAIN_ANIM_PAUSED) == 0) {
            animating = TRUE;
        } else {
            animating = FALSE;
        }
        if (animating != FALSE) {
            Vec3 position = *chain->mOwner->GetPosition();
            s32 movedX;
            s32 animSet;
            BOOL setChanged;
            u32 index;
            BOOL noAdvance;
            s32 movedZ = chain->mLastOwnerPos.z - position.z;
            if (movedZ < 0) {
                movedZ = -movedZ;
            }
            movedX = chain->mLastOwnerPos.x - position.x;
            if (movedX < 0) {
                movedX = -movedX;
            }
            chain->mDistanceMoved = chain->mDistanceMoved + (movedX + movedZ);
            chain->mLastOwnerPos = position;
            // One species also counts its animation steps, starting over with each loop.
            if (chain->mOwner->GetCharacterKind() != 5 && chain->mOwner->GetNoInKind() == SPECIES_NO_GYARADOS_F) {
                chain->mOwnerAnimStepCount = chain->mOwnerAnimStepCount + chain->mOwner->mAnim.mStepsPerCall;
                Billboard &ownerBillboard = *chain->mOwner;
                if (ownerBillboard.mAnim.mCommandPos == 0 && ownerBillboard.mAnim.mFrameTimer == 10) {
                    chain->mOwnerAnimStepCount = 0;
                }
            }
            animSet = GetSegmentAnimSet(animKind);
            setChanged = animSet != chain->mAnimSet;
            noAdvance = FALSE;
            for (index = 0; index < chain->mData->mSegmentCount; index++) {
                if (setChanged != FALSE) {
                    SetSegmentAnimation(chain, animSet, index,
                                        (chain->mFlags & SEGMENT_CHAIN_RANDOM_ANIM_START) != 0 ? 1 : noAdvance);
                }
                UpdateBillboardDirection(&chain->mSegments[index]);
                AdvanceBillboardAnimator(&chain->mSegments[index]);
            }
        }
    }
}

// Which eighth of a full turn the (x, -z) direction falls in.
s32 ComputeOctant(s32 vecX, s32 vecZ) {
    s32 angle = FX_Atan2(vecX, -vecZ);
    if (angle > RADIANS_FULL_TURN) {
        angle -= RADIANS_FULL_TURN;
    }
    if (angle < 0) {
        angle += RADIANS_FULL_TURN;
    }
    return (angle << 3) / RADIANS_FULL_TURN;
}

// Draws the chain's segments with their owner's tint and alpha.
void DrawSegmentChain(SegmentChain *chain) {
    u16 color;
    s32 hiddenDefault;
    s32 fallbackHidden;
    s32 toonAttr;
    s32 plainAttr;
    u32 i;
    u32 hidden;
    s32 enabled = (chain->mFlags & SEGMENT_CHAIN_ENABLED) != 0;
    if (enabled) {
        reg_G3_POLYGON_ATTR = 0x101e00c0;
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        Vec3 lastPosition = *chain->mOwner->GetPosition();
        color = GetBillboardColor(*chain->mOwner);
        toonAttr = plainAttr = fallbackHidden = hiddenDefault = i = 0;
        for (; i < chain->mData->mSegmentCount; i++) {
            if (chain->mData != NULL && i <= chain->mData->mSegmentCount) {
                hidden =
                    ((chain->mSegments[i].mBillboard->mDrawFlags & BILLBOARD_FLAG_HIDDEN) == 0) ? hiddenDefault : 1;
            } else {
                hidden = fallbackHidden;
            }
            if (hidden > 0) {
                continue;
            }
            Vec3 position = *chain->mSegments[i].mBillboard->GetPosition();
            if (lastPosition.x == position.x && lastPosition.y == position.y && lastPosition.z == position.z) {
                continue;
            }
            lastPosition = position;
            SetBillboardColor(*chain->mSegments[i].mBillboard, color);
            Billboard *billboard = chain->mSegments[i].mBillboard;
            billboard->mPaletteBlend.mWhiteWeights = chain->mOwner->mColorOffset;
            billboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
            u8 alpha = chain->mOwner->mTintAlpha;
            billboard = chain->mSegments[i].mBillboard;
            billboard->mPaletteBlend.mTintColor = chain->mOwner->mTintColor;
            billboard->mPaletteBlend.mTintWeight = alpha;
            billboard->mDrawFlags |= BILLBOARD_FLAG_PALETTE_DIRTY;
            if (chain->mOwner->GetCharacterKind() != 5 && chain->mOwner->GetCharacterKind() != 3 &&
                chain->mOwner->mToonShaded != 0) {
                reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
                G3X_SetToonTable(GetToonTable());
                SetZSortPolygonAttr(*chain->mSegments[i].mBillboard, toonAttr, 2, 3, 16, chain->mOwner->mAlpha,
                                    toonAttr);
            } else {
                SetZSortPolygonAttr(*chain->mSegments[i].mBillboard, plainAttr, plainAttr, 3, 16, chain->mOwner->mAlpha,
                                    plainAttr);
            }
            DrawOrAddZSort(*chain->mSegments[i].mBillboard, position.z + (i - chain->mData->mSegmentCount - 1) * 100,
                           3);
        }
    }
}

void PlaceSegmentsAlongTrail(SegmentChain *chain) {
    s32 distance;
    s32 octant;
    s32 headOctant;
    Vec3 *position;
    u32 i;

    if ((chain->mFlags & SEGMENT_CHAIN_OLD_END_EXTENDED) == 0) {
        position = chain->mOwner->GetPosition();
        Vec3 ownerPosition = *position;
        chain->mHeadDistance = RecordTrailPoint(chain, &ownerPosition);
    }
    distance = 0;
    for (i = 0; i < chain->mData->mSegmentCount; i++) {
        Vec3 segmentPos;
        distance += chain->mData->mSegmentDefs[i].mSpacing;
        SampleTrail(chain, &distance, &segmentPos, &octant);
        SetBillboardPosition(*chain->mSegments[i].mBillboard, segmentPos);
        SetAnim(&chain->mSegments[i].mBillboard->mAnim, chain->mSegments[i].mBillboard->mData, octant);
    }
    if ((chain->mFlags & SEGMENT_CHAIN_OLD_END_EXTENDED) != 0) {
        Vec3 headPos;
        distance = chain->mHeadDistance;
        SampleTrail(chain, &distance, &headPos, &headOctant);
        chain->mOwner->SetPosition(&headPos);
    }
}

void AdvanceSegmentChain(SegmentChain *chain) {
    s32 enabled = (chain->mFlags & SEGMENT_CHAIN_ENABLED) != 0;
    if (enabled) {
        PlaceSegmentsAlongTrail(chain);
        UpdateSegmentHitAreas(chain);
    }
}

// Adds the position once it is over half a unit from the newest point; returns the distance, less half a unit if added.
s32 RecordTrailPoint(SegmentChain *chain, Vec3 *position) {
    if (chain->mFlags & SEGMENT_CHAIN_FILL_TRAIL) {
        chain->mFlags &= ~SEGMENT_CHAIN_FILL_TRAIL;
        FillTrail(chain, position);
        return 0;
    }
    Vec3 delta;
    VEC_Subtract(position, GetTrailPoint(chain, 0), &delta);
    s32 length = FX_Sqrt(MUL_FIXED12_ROUNDED(delta.z, delta.z) +
                         (MUL_FIXED12_ROUNDED(delta.x, delta.x) + MUL_FIXED12_ROUNDED(delta.y, delta.y)));
    if (length > 0x800) {
        PushTrailPoint(chain, position);
        length -= 0x800;
        chain->mFlags &= ~SEGMENT_CHAIN_OLD_END_EXTENDED;
    }
    return length;
}

void ExtendTrailTo(SegmentChain *chain, Vec3 *goal) {
    if (chain->mFlags & SEGMENT_CHAIN_FILL_TRAIL) {
        chain->mFlags &= ~SEGMENT_CHAIN_FILL_TRAIL;
        FillTrail(chain, goal);
        return;
    }
    Vec3 step;
    Vec3 point = *GetTrailPoint(chain, 0);
    VEC_Subtract(goal, &point, &step);
    s32 length = FX_Sqrt(MUL_FIXED12_ROUNDED(step.z, step.z) +
                         (MUL_FIXED12_ROUNDED(step.x, step.x) + MUL_FIXED12_ROUNDED(step.y, step.y)));
    if (length != 0 && length != 0) {
        u32 stepCount = length / 0x800;
        u32 i;
        VEC_Normalize(&step, &step);
        step.x >>= 1;
        step.y >>= 1;
        step.z >>= 1;
        for (i = 0; i < stepCount; i++) {
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            PushTrailPoint(chain, &point);
        }
    }
}

// Extends the oldest end of the trail toward the point; the owner is then moved along the trail.
void ExtendTrailOldEndTo(SegmentChain *chain, Vec3 *goal) {
    if (chain->mFlags & SEGMENT_CHAIN_FILL_TRAIL) {
        chain->mFlags &= ~SEGMENT_CHAIN_FILL_TRAIL;
        FillTrail(chain, goal);
    }
    Vec3 step;
    Vec3 point = *GetOldestTrailPoint(chain);
    VEC_Subtract(goal, &point, &step);
    s32 length = FX_Sqrt(MUL_FIXED12_ROUNDED(step.z, step.z) +
                         (MUL_FIXED12_ROUNDED(step.x, step.x) + MUL_FIXED12_ROUNDED(step.y, step.y)));
    if (length != 0 && length != 0) {
        u32 stepCount = length / 0x800;
        u32 i;
        VEC_Normalize(&step, &step);
        step.x >>= 1;
        step.y >>= 1;
        step.z >>= 1;
        chain->mFlags |= SEGMENT_CHAIN_OLD_END_EXTENDED;
        for (i = 0; i < stepCount; i++) {
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            PushOldestTrailPoint(chain, &point);
        }
    }
}

// The first trail zigzags in from +x to the start point, so the chain begins laid out on that side.
void LayOutStartTrail(SegmentChain *chain, Vec3 *start) {
    Vec3 point = *start;
    u32 i;
    int j;
    point.z += 0x100;
    point.x += 0x18000;
    ExtendTrailTo(chain, &point);
    point.x -= 0x11000;
    point.z += 0x1000;
    ExtendTrailTo(chain, &point);
    point.x -= 0x3000;
    point.z -= 0x2000;
    ExtendTrailTo(chain, &point);
    point.x -= 0x4000;
    point.z += 0x1000;
    ExtendTrailTo(chain, &point);
    j = 0;
    for (i = 0; i < 2; i++) {
        PlaceSegmentsAlongTrail(chain);
        AnimateSegmentChain(chain, j);
    }
}

// Interpolates the trail at a distance, half a unit per point, and gives the octant toward the older one.
void SampleTrail(SegmentChain *chain, s32 *distance, Vec3 *outPosition, s32 *outOctant) {
    s32 behind = *distance - chain->mHeadDistance;
    s32 index = behind >> 11;
    s32 fraction = behind & 0x7ff;
    Vec3 *newer = GetTrailPoint(chain, index);
    *outPosition = *newer;
    Vec3 span = *GetTrailPoint(chain, index + 1);
    span.x -= outPosition->x;
    span.y -= outPosition->y;
    span.z -= outPosition->z;
    *outOctant = ComputeOctant(span.x, span.z);
    if (fraction != 0) {
        outPosition->x += MUL_FIXED12_ROUNDED(span.x, fraction) * 2;
        outPosition->y += MUL_FIXED12_ROUNDED(span.y, fraction) * 2;
        outPosition->z += MUL_FIXED12_ROUNDED(span.z, fraction) * 2;
    }
}

// Keeps a hit area at each set spot along the chain, on only while its owner can be captured.
void UpdateSegmentHitAreas(SegmentChain *chain) {
    if (chain->mOwner->GetCharacterKind() == 5) {
        return;
    }
    SegmentHitAreaDef *areaDef = chain->mData->mHitAreaDefs;
    s32 i = 0;
    s32 distance = 0;
    s32 capturable = chain->mOwner->IsCapturableNow();
    s32 strength;
    if (chain->mOwner->mHitKind == HIT_KIND_KNOCKBACK) {
        strength = ~0;
    } else {
        strength = 0;
    }
    for (; areaDef != NULL && areaDef->mExtent != 0; areaDef++, i++) {
        HitArea *area;
        distance += areaDef->mSpacing;
        area = FindHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, chain->mHitAreaIds[i]);
        if (area == NULL) {
            chain->mHitAreaIds[i] = AddHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, chain->mOwner, 0, 0,
                                               areaDef->mExtent, 0x1000, strength);
            area = FindHitArea(&gMapMgr->mCurrentMap->mHitAreas.mActiveList, chain->mHitAreaIds[i]);
        }
        if (area != NULL) {
            if ((chain->mFlags & SEGMENT_CHAIN_HIT_AREAS_ENABLED) != 0 && capturable != 0) {
                Vec3 position = *GetTrailPoint(chain, (distance - chain->mHeadDistance) >> 11);
                if (strength == ~0) {
                    if (chain->mOwner->GetCharacterKind() != 3) {
                        strength = chain->mOwner->mAttackStrength;
                    } else {
                        strength = 0;
                    }
                }
                area->mStrength = strength;
                area->mPos.x = position.x;
                area->mPos.y = position.y;
                area->mPos.z = position.z;
                area->mFlags |= HIT_AREA_FLAG_ENABLED;
                area->mKindBits = chain->mHitTypeBits;
                area->mTargetMask = chain->mHitTargetMask;
            } else {
                area->mFlags &= ~HIT_AREA_FLAG_ENABLED;
            }
        }
    }
}

void FillTrail(SegmentChain *chain, Vec3 *point) {
    u32 i;
    for (i = 0; i < 32; i++) {
        chain->mTrailPoints[i] = *point;
    }
}

void PushTrailPoint(SegmentChain *chain, Vec3 *point) {
    if (chain->mTrailHead < 31) {
        chain->mTrailHead++;
    } else {
        chain->mTrailHead = 0;
    }
    chain->mTrailPoints[chain->mTrailHead] = *point;
}

// Writes the point as the oldest entry of the ring.
void PushOldestTrailPoint(SegmentChain *chain, Vec3 *point) {
    chain->mTrailPoints[chain->mTrailHead] = *point;
    if (chain->mTrailHead == 0) {
        chain->mTrailHead = 31;
    } else {
        chain->mTrailHead--;
    }
}

Vec3 *GetTrailPoint(SegmentChain *chain, u32 stepsBack) {
    s32 slot;
    if (chain->mTrailHead < stepsBack) {
        stepsBack &= 31;
    }
    slot = chain->mTrailHead - stepsBack;
    if (slot < 0) {
        slot += 32;
    }
    return &chain->mTrailPoints[slot];
}

Vec3 *GetOldestTrailPoint(SegmentChain *chain) {
    u32 slot;
    if (chain->mTrailHead == 31) {
        slot = 0;
    } else {
        slot = chain->mTrailHead + 1;
    }
    return &chain->mTrailPoints[slot];
}

// With advance set, the new animation starts a random number of steps in.
void SetSegmentAnimation(SegmentChain *chain, s32 animSet, s32 index, BOOL advance) {
    Billboard *billboard;
    ObjDescEntry **animation;
    BillboardAnimator *animator;
    u32 i;
    u32 stepCount;
    chain->mAnimSet = animSet;
    animation = &chain->mAnimations[animSet][chain->mData->mSegmentDefs[index].mPart];
    billboard = chain->mBillboards[index];
    ResetBillboardAnimator(&chain->mSegments[index]);
    chain->mSegments[index].mBillboard = billboard;
    chain->mSegments[index].mDataTable = animation;
    if (advance != 0) {
        stepCount = GetRandomAnimAdvanceCount();
        animator = chain->mSegments;
        animator += index;
        UpdateBillboardDirection(animator);
        for (i = 0; i < stepCount; i++) {
            AdvanceBillboardAnimator(animator);
        }
    }
}

Vec3 *GetSegmentPosition(SegmentChain *chain, u32 index) {
    if (chain->mData != NULL && index <= chain->mData->mSegmentCount) {
        Billboard *billboard = chain->mSegments[index].mBillboard;
        if (billboard != NULL) {
            return billboard->GetPosition();
        }
    }
    return NULL;
}

void *AllocSegmentChain(u32 size) {
    u32 i;
    for (i = 0; i < 3; i++) {
        SegmentChainSlot *slot = &gSegmentChainSlots[i];
        if (slot->mChain == NULL) {
            slot->mChain = slot->mStorage;
            return slot->mStorage;
        }
    }
    return NULL;
}

void FreeSegmentChain(SegmentChain *chain) {
    u32 i;
    for (i = 0; i < 3; i++) {
        SegmentChainSlot *slot = &gSegmentChainSlots[i];
        if (slot->mChain == chain) {
            slot->mChain = NULL;
            break;
        }
    }
}
