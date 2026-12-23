#include "fixed_arctangent.h"
#include "Math/wrap_radians.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/pokemon_data_table.h"

#define APPROACH_FLAG_ALLOW_BLOCKED 2

#pragma thumb on

// Runs up to the object it was sent to and waits there to be told to act.
void Pokemon::UpdateApproachState(Vec3 *velocity) {
    if (IsCharacterHandleValid(&mApproachTarget) == FALSE || mApproachCancelled != 0) {
        SetState(POKEMON_STATE_DECIDE);
        return;
    }
    switch (mStep) {
        case 0:
            // One kind of move acts from where the Pokemon stands.
            if (GetWazaKind() == WAZA_KIND_JUMP_TWO) {
                mStep = 10;
            } else {
                PickApproachPoint();
                mStep = 1;
            }
            break;
        case 1:
            SetMoveAnimation();
            SetFacing(GetPokemonHeadingQuadrant(GetTargetHeading()));
            mAnim.mStepsPerCall = 2;
            mStep = 2;
            break;
        case 2: {
            s32 heading = GetTargetHeading();
            s32 runSpeed = GetRunSpeed();
            if (GetTargetDistance() < runSpeed * 2) {
                mStep = 10;
            } else {
                AddHeadingStep(velocity, runSpeed, heading);
            }
            break;
        }
        case 10: {
            mApproachFinished = 1;
            Vec3 *targetPosition = GetCharacterHandlePosition(&mApproachTarget);
            mTarget.x = targetPosition->x;
            mTarget.y = targetPosition->y;
            mTarget.z = targetPosition->z;
            mHeading = GetTargetHeading();
            FaceHeading();
            mAnim.mStepsPerCall = 1;
            mStep = 11;
            break;
        }
        case 11:
            if (mApproachActionRequested != 0) {
                SetTouchable(FALSE);
                switch (GetWazaKind()) {
                    case WAZA_KIND_HEAL:
                        SetState(POKEMON_STATE_HEAL);
                        break;
                    case WAZA_KIND_JUMP_TWO:
                        SetState(POKEMON_STATE_POLYGON_EFFECT);
                        break;
                    default:
                        SetState(POKEMON_STATE_RECORD_EFFECT);
                        break;
                }
            }
            break;
    }
}

// Picks where to stand before using a field move on an object; the object says which side.
void Pokemon::PickApproachPoint() {
    Vec3 point;
    Vec3 otherPoint;
    Vec3 minXCorner;
    Vec3 maxXCorner;
    Vec3 minZCorner;
    Vec3 maxZCorner;
    Vec3 minXMinZCorner;
    Vec3 maxXMinZCorner;
    Vec3 minXMaxZCorner;
    Vec3 maxXMaxZCorner;
    Vec3 sideMinXCorner;
    Vec3 sideMaxXCorner;
    point = *GetCharacterHandlePosition(&mApproachTarget);
    Character *character = mApproachTarget.GetCharacter();
    switch (character->GetReactionValue(GetWazaKind())) {
        // On the object's own spot.
        case YAKUMONO_REACTION_VALUE_ON_SPOT:
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        // Left of it.
        case YAKUMONO_REACTION_VALUE_LEFT: {
            minXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_LEFT);
            point.x = point.x + (minXCorner.x - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // Right of it.
        case YAKUMONO_REACTION_VALUE_RIGHT: {
            maxXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_RIGHT);
            point.x = point.x + (maxXCorner.x + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // Above it on screen.
        case YAKUMONO_REACTION_VALUE_ABOVE: {
            minZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_LEFT);
            point.z = point.z + (minZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // Below it.
        case YAKUMONO_REACTION_VALUE_BELOW: {
            maxZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_LOWER_LEFT);
            point.z = point.z + (maxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // The four corners.
        case YAKUMONO_REACTION_VALUE_UPPER_LEFT: {
            minXMinZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_LEFT);
            point.x = point.x + (minXMinZCorner.x - 0x3000);
            point.z = point.z + (minXMinZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case YAKUMONO_REACTION_VALUE_UPPER_RIGHT: {
            maxXMinZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_RIGHT);
            point.x = point.x + (maxXMinZCorner.x + 0x4000);
            point.z = point.z + (maxXMinZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case YAKUMONO_REACTION_VALUE_LOWER_LEFT: {
            minXMaxZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_LOWER_LEFT);
            point.x = point.x + (minXMaxZCorner.x - 0x3000);
            point.z = point.z + (minXMaxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case YAKUMONO_REACTION_VALUE_LOWER_RIGHT: {
            maxXMaxZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_LOWER_RIGHT);
            point.x = point.x + (maxXMaxZCorner.x + 0x4000);
            point.z = point.z + (maxXMaxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // Left or right, whichever is nearer.
        case YAKUMONO_REACTION_VALUE_NEARER_SIDE: {
            otherPoint = point;
            sideMinXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_LEFT);
            point.x = point.x + (sideMinXCorner.x - 0x3000);
            s32 distance = GetPointDistance(&point);
            sideMaxXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_RIGHT);
            otherPoint.x = otherPoint.x + (sideMaxXCorner.x + 0x4000);
            if (distance <= GetPointDistance(&otherPoint)) {
                mTarget.x = point.x;
                mTarget.y = point.y;
                mTarget.z = point.z;
            } else {
                mTarget.x = otherPoint.x;
                mTarget.y = otherPoint.y;
                mTarget.z = otherPoint.z;
            }
            break;
        }
        default:
            FindSidePointNearPlayer(&point, APPROACH_FLAG_ALLOW_BLOCKED);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
    }
}

// Take the point beside the other character that is nearest the player
BOOL Pokemon::FindSidePointNearPlayer(Vec3 *point, s32 flags) {
    Vec3 candidates[4];
    candidates[0].z = 0;
    candidates[0].y = 0;
    candidates[0].x = 0;
    candidates[1].z = 0;
    candidates[1].y = 0;
    candidates[1].x = 0;
    candidates[2].z = 0;
    candidates[2].y = 0;
    candidates[2].x = 0;
    candidates[3].z = 0;
    candidates[3].y = 0;
    candidates[3].x = 0;
    s32 angle;
    s32 bestDistance = 0x7fffffff;
    s32 bestIndex = -1;
    s32 deltaX;
    s32 deltaZ;
    s32 isFromPoint = flags & 1;
    s32 cornerIndex;
    s32 edgeX;
    s32 unusedCornerOffset;
    s32 maxZCornerIndex = CELL_CORNER_LOWER_LEFT;
    s32 unusedPointOffset;
    s32 notBlocked = 0;
    s32 j;
    s32 blocked = -1;
    s32 i;
    int distances[4];
    int blockedFlags[4];
    Vec3 probePoint;
    Vec3 cornerCopy;
    Vec3 corner;
    Vec3 facingOffset;
    Vec3 maxZCorner;
    Vec3 minXCorner;
    Vec3 minZCorner;
    Vec3 maxXCorner;
    flags = flags & APPROACH_FLAG_ALLOW_BLOCKED;
    for (i = 0; i < 4; i++) {
        if (isFromPoint == 0) {
            corner = mApproachTarget.GetCharacter()->GetCellRectCorner(i & 3);
            cornerIndex = i & 3;
            cornerCopy = corner;
            unusedCornerOffset = i * 12;
            CopyVec(&candidates[i], &cornerCopy);
            facingOffset = GetFacingPointOffset((i + 2) & 3);
            edgeX = facingOffset.x + candidates[i].x;
            switch (i) {
                case CELL_CORNER_LOWER_LEFT:
                case CELL_CORNER_UPPER_LEFT:
                    if (edgeX > -0x1000) {
                        candidates[i].x = candidates[i].x - (edgeX + 0x1000);
                    }
                    break;
                case CELL_CORNER_UPPER_RIGHT:
                case CELL_CORNER_LOWER_RIGHT:
                    if (edgeX < 0x1000) {
                        candidates[i].x = candidates[i].x + (0x1000 - edgeX);
                    }
                    break;
            }
            AddToVec(&candidates[i], *point);
            switch (cornerIndex) {
                case CELL_CORNER_LOWER_LEFT:
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
                case CELL_CORNER_UPPER_LEFT:
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case CELL_CORNER_UPPER_RIGHT:
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case CELL_CORNER_LOWER_RIGHT:
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
            }
        } else {
            unusedCornerOffset = i * 12;
            CopyVec(&candidates[i], point);
            switch (i & 3) {
                case 0:
                    maxZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(maxZCornerIndex);
                    candidates[i].z = candidates[i].z + maxZCorner.z;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    minXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_LEFT);
                    candidates[i].x = candidates[i].x + minXCorner.x;
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    break;
                case 2:
                    minZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_UPPER_RIGHT);
                    candidates[i].z = candidates[i].z + minZCorner.z;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case 3:
                    maxXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(CELL_CORNER_LOWER_RIGHT);
                    candidates[i].x = candidates[i].x + maxXCorner.x;
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    break;
            }
        }
        unusedPointOffset = i * 12;
        distances[i] =
            ComputeLength2D(GetPlayerPosition()->x - candidates[i].x, GetPlayerPosition()->z - candidates[i].z);
        blockedFlags[i] = notBlocked;
        if (flags == 0) {
            deltaX = candidates[i].x - GetPosition()->x;
            deltaZ = candidates[i].z - GetPosition()->z;
            angle = WrapRadians(FX_Atan2(deltaX, deltaZ));
            deltaX = (-LookupSin(angle)) / 2;
            deltaZ = (-LookupCos(angle)) / 2;
            probePoint.x = candidates[i].x;
            probePoint.y = candidates[i].y;
            probePoint.z = candidates[i].z;
            for (j = 0; j < 4; j++) {
                if (IsBlockedPosition(&probePoint) != FALSE) {
                    blockedFlags[i] = blocked;
                    break;
                }
                probePoint.x = probePoint.x + deltaX;
                probePoint.z = probePoint.z + deltaZ;
            }
        }
        if (blockedFlags[i] == 0) {
            if (distances[i] < bestDistance) {
                bestDistance = distances[i];
                bestIndex = i;
            }
        }
    }
    if (bestIndex >= 0) {
        CopyVec(point, &candidates[bestIndex]);
        return TRUE;
    }
    return FALSE;
}
