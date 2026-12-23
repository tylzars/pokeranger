#include "Pokemon/view_points.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/hit_rate.h"
#include "Character/character.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/focus_position.h"
#include "Math/map_random.h"

#pragma thumb on

s32 Pokemon::GetPointQuadrant(Vec3 *point) {
    if (GetPosition()->x < point->x) {
        if (GetPosition()->z < point->z) {
            return 1;
        }
        return 0;
    }
    if (GetPosition()->z < point->z) {
        return 2;
    }
    return 3;
}

// Picks a point just outside the view around the focus position.
Vec3 PickOffViewPoint(Pokemon *actor) {
    Vec3 point = GetFocusPosition(actor);
    point.z -= actor->GetPosition()->y;
    s32 quadrant;
    if (actor->IsInView() != FALSE) {
        quadrant = MapRandomBelow(4);
    } else {
        quadrant = (actor->GetPointQuadrant(&point) + 2) & 3;
    }
    s32 margin = actor->mRecord->mSize;
    margin = margin + margin;
    switch (quadrant) {
        case 0:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += -(margin + 0x80) << 9;
                point.z += (margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += -(MapRandomBelow(0x80) + margin) << 9;
                point.z += (margin + 0x60) << 9;
            }
            break;
        case 1:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += -(margin + 0x80) << 9;
                point.z += -(margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += -(MapRandomBelow(0x80) + margin) << 9;
                point.z += -(margin + 0x60) << 9;
            }
            break;
        case 2:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += (margin + 0x80) << 9;
                point.z += -(margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += (MapRandomBelow(0x80) + margin) << 9;
                point.z += -(margin + 0x60) << 9;
            }
            break;
        default:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += (margin + 0x80) << 9;
                point.z += (margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += (MapRandomBelow(0x80) + margin) << 9;
                point.z += (margin + 0x60) << 9;
            }
            break;
    }
    return point;
}
