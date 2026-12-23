#include "main/code_02057214.h"
#include "main/code_02008c90.h"
#include "main/code_02057ffc.h"
#include "main/code_020b132c.h"
#include "main/code_020b126c.h"
#include "main/code_020b12fc.h"
#include "main/code_02058084.h"
#include "main/code_02058510.h"
#include "main/code_020586a8.h"

#pragma thumb off

static inline s32 func_02057214_inline(MapColl *probe, Vec3 *pos) {
    s32 collision = GetProbeCollisionBitsAt(probe, pos, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
    if ((collision & MAP_ATTR_FLOW) == 0) {
        collision = 0;
    }
    return collision;
}

static inline Unk02003260C *func_02057b8c_inline(Vec3 *pos) {
    MapMgr *mapMgr = data_020f44bc;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mUnk_6f1c[i] != NULL && mapMgr->mUnk_6f1c[i]->vfunc_34(pos) != 0) {
            return mapMgr->mUnk_6f1c[i];
        }
    }
    return NULL;
}

static inline MapCellAttr func_02057b8c_inline3(Unk02003260C *map, Vec3 *pos) {
    MapCellAttr cell;
    func_02057ffc(&cell, map, pos);
    return cell;
}

u16 *FindBaseMapCell(Vec3 *pos) {
    Unk02003260C *map = func_02057b8c_inline(pos);
    if (map != NULL) {
        MapCellAttr cell = func_02057b8c_inline3(map, pos);
        MapCollHeader *header;
        header = map->mUnk_354;
        if (header != NULL) {
            u16 *row = header->mCells + header->mWidth * cell.mTerrain;
            u16 value = row[cell.mCollision];
            u16 *cellPtr = row + cell.mCollision;
            if ((value & 0x8000) > 0) {
                cellPtr = &map->mUnk_1ae8[value & 0x7fff].mUnk_10;
            }
            return cellPtr;
        }
        return NULL;
    }
    return NULL;
}

static inline MapCellAttr *func_02057c68_inline(Unk02003260C *map, Vec3 *pos) {
    MapCellAttr cell = func_02057b8c_inline3(map, pos);
    MapCollHeader *header;
    MapCellAttr *attr;
    header = map->mUnk_354;
    if (header != NULL && cell.mCollision >= 0 && (u32) cell.mCollision < header->mWidth && cell.mTerrain >= 0 &&
        (u32) cell.mTerrain < header->mHeight) {
        u16 *row = header->mCells + header->mWidth * cell.mTerrain;
        u16 value = row[cell.mCollision];
        if ((value & 0x8000) > 0) {
            attr = map->mUnk_1ae8[value & 0x7fff].mUnk_0c;
        } else {
            attr = &header->mAttrs[value & 0xff];
        }
    } else {
        attr = &map->mUnk_0c;
    }
    return attr;
}

s32 GetMapCollisionAt(Vec3 *pos) {
    Unk02003260C *map = func_02057b8c_inline(pos);
    MapCellAttr *attr;
    if (map != NULL) {
        attr = func_02057c68_inline(map, pos);
    } else {
        attr = NULL;
    }
    if (attr != NULL) {
        return attr->mCollision;
    }
    return 0;
}

static inline Vec3 func_02057314_inline(Unk02003260Y *mapSpecial, Vec3 *pos) {
    Vec3 zero;
    if (mapSpecial != NULL) {
        return mapSpecial->vfunc_28(pos);
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

static inline void func_02057314_inline2(Vec3 *vec, Vec3 *subtracted) {
    Vec3 copy;
    copy.x = subtracted->x;
    copy.y = subtracted->y;
    copy.z = subtracted->z;
    func_020b141c(vec, &copy);
}

s32 GetMapNonFlowCollisionAt(Vec3 *pos) {
    s32 collision = GetMapCollisionAt(pos);
    if ((collision & 0x80000000) != 0) {
        collision = 0;
    }
    return collision;
}

s32 GetMapNonFlowCollisionBitsAt(Vec3 *pos, s32 mask) {
    return mask & GetMapNonFlowCollisionAt(pos);
}

s32 GetMapTerrainAt(Vec3 *pos) {
    Unk02003260C *map = func_02057b8c_inline(pos);
    MapCellAttr *attr;
    if (map != NULL) {
        attr = func_02057c68_inline(map, pos);
    } else {
        attr = NULL;
    }
    if (attr != NULL) {
        return attr->mTerrain;
    }
    return 0;
}

static inline s32 func_02057b8c_inline2(Unk02003260C *map, MapCellAttr *cell) {
    MapCollHeader *header = map->mUnk_354;
    if (header != NULL) {
        u16 *row = header->mCells + header->mWidth * cell->mTerrain;
        return (row[cell->mCollision] & 0x8000) > 0;
    }
    return 0;
}

s32 IsMapCellOverridden(Vec3 *pos) {
    Unk02003260C *map = func_02057b8c_inline(pos);
    if (map != NULL) {
        MapCellAttr cell = func_02057b8c_inline3(map, pos);
        return func_02057b8c_inline2(map, &cell);
    }
    return FALSE;
}

s32 IsAreaFreeAtCellOffset(MapColl *probe, Vec3 *pos, s32 cellsX, s32 cellsZ) {
    Vec3 target;
    target.x = pos->x + (cellsX << 12);
    target.y = pos->y;
    target.z = pos->z + (cellsZ << 12);
    return IsProbeAreaFree(probe, &target);
}

s32 FindSidestepDirection(MapColl *probe, Vec3 *pos, Vec3 *move, Vec3 *direction) {
    s32 stepX;
    s32 stepZ;
    Vec3 dir;
    if (move->x > 0x800) {
        if (IsAreaFreeAtCellOffset(probe, pos, 1, 1) != 0) {
            stepX = 1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 1, -1) != 0) {
            stepX = 1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 1, 2) != 0) {
            stepX = 1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 1, -2) != 0) {
            stepX = 1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 1, 3) != 0) {
            stepX = 1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 1, -3) != 0) {
            stepX = 1;
            stepZ = -1;
            goto found;
        }
    } else if (move->x < -0x800) {
        if (IsAreaFreeAtCellOffset(probe, pos, -1, 1) != 0) {
            stepX = -1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -1, -1) != 0) {
            stepX = -1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -1, 2) != 0) {
            stepX = -1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -1, -2) != 0) {
            stepX = -1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -1, 3) != 0) {
            stepX = -1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -1, -3) != 0) {
            stepX = -1;
            stepZ = -1;
            goto found;
        }
    } else if (move->z > 0x800) {
        if (IsAreaFreeAtCellOffset(probe, pos, 1, 1) != 0) {
            stepX = 1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -1, 1) != 0) {
            stepX = -1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 2, 1) != 0) {
            stepX = 1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -2, 1) != 0) {
            stepX = -1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 3, 1) != 0) {
            stepX = 1;
            stepZ = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -3, 1) != 0) {
            stepX = -1;
            stepZ = 1;
            goto found;
        }
    } else if (move->z < -0x800) {
        if (IsAreaFreeAtCellOffset(probe, pos, 1, -1) != 0) {
            stepX = 1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -1, -1) != 0) {
            stepX = -1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 2, -1) != 0) {
            stepX = 1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -2, -1) != 0) {
            stepX = -1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, 3, -1) != 0) {
            stepX = 1;
            stepZ = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(probe, pos, -3, -1) != 0) {
            stepX = -1;
            stepZ = -1;
            goto found;
        }
    }
    return FALSE;
found:
    func_020b1468(&dir, stepX << 12, 0, stepZ << 12);
    func_020b132c(&dir);
    *direction = dir;
    return TRUE;
}

s32 MoveWithoutCollision(MapColl *probe, Vec3 *pos, Vec3 *target, Vec3 *result) {
    if (SetProbeCurrentMap(probe) != 0) {
        NopMapCollProbe(probe);
    }
    *result = *target;
    return FALSE;
}

s32 MoveAndStopAtHit(MapColl *probe, Vec3 *pos, Vec3 *target, Vec3 *result) {
    Vec3 moved = *target;
    s32 height = moved.y;
    BOOL blocked = FALSE;
    if (SetProbeCurrentMap(probe) != 0) {
        if (SweepProbeAgainstWalls(probe, pos, &moved) != 0) {
            Vec3 hitPos = probe->mHitPos;
            moved = hitPos;
            blocked = TRUE;
        }
        NopMapCollProbe(probe);
    }
    moved.y = height;
    *result = moved;
    return blocked;
}

s32 GetBaseFlowMode(Unk02058450E *mapSpecial) {
    return mapSpecial->mUnk_4c;
}

Vec3 GetBaseFlowVelocity(Unk02057214B *mapSpecial) {
    Vec3 velocity;
    velocity.x = mapSpecial->mBaseFlowX;
    velocity.y = mapSpecial->mBaseFlowY;
    velocity.z = mapSpecial->mBaseFlowZ;
    func_020b13b4(&velocity, mapSpecial->mBaseFlowSpeed);
    return velocity;
}

s32 GetFlowKindMode(Unk02058450E *mapSpecial, s32 kind) {
    return mapSpecial->mUnk_50[kind].mMode;
}

s32 GetFlowKindSpeed(Unk02058450E *mapSpecial, s32 kind) {
    return mapSpecial->mUnk_50[kind].mSpeed;
}

u8 GetFlowKindCentering(Unk02058450E *mapSpecial, s32 kind) {
    return mapSpecial->mUnk_50[kind].mCentering;
}

Unk02053e88A GetFlowPushAt(MapColl *probe, Vec3 *pos, s32 applyAll) {
    Vec3 push;
    Vec3 cellPush;
    Vec3 center;
    Vec3 basePush;
    func_020b1468(&push, 0, 0, 0);
    if (probe->mMap != NULL) {
        Unk02003260Y *mapSpecial = probe->mMap->mUnk_1ae0;
        s32 mode;
        s32 attr;
        s32 kind;
        s32 direction;
        s32 value;
        if (mapSpecial == NULL) {
            mode = 0;
        } else {
            mode = mapSpecial->vfunc_3c();
        }
        if (applyAll != 0 || (mode == 1 && applyAll == 0) || mode == 3) {
            mapSpecial = probe->mMap->mUnk_1ae0;
            basePush = func_02057314_inline(mapSpecial, pos);
            func_020b1434(&push, &basePush);
        }
        if ((func_02057214_inline(probe, pos) & 0x80000000) == 0) {
            goto end;
        }
        attr = func_02057214_inline(probe, pos);
        kind = attr & 3;
        direction = attr & 0x30;
        mapSpecial = probe->mMap->mUnk_1ae0;
        if (mapSpecial == NULL) {
            mode = 0;
        } else {
            mode = mapSpecial->vfunc_4c(kind);
        }
        if (applyAll != 0 || (mode == 1 && applyAll == 0) || mode == 3) {
        } else {
            goto end;
        }
        mapSpecial = probe->mMap->mUnk_1ae0;
        if (mapSpecial == NULL) {
            value = 0;
        } else {
            value = mapSpecial->vfunc_40(kind);
        }
        if (value == 0) {
            goto end;
        }
        cellPush.z = 0;
        cellPush.y = 0;
        cellPush.x = 0;
        if (direction == FLOW_DIR_NEG_Z) {
            cellPush.z = -value;
        } else if (direction == FLOW_DIR_POS_Z) {
            cellPush.z = value;
        } else if (direction == FLOW_DIR_NEG_X) {
            cellPush.x = -value;
        } else if (direction == FLOW_DIR_POS_X) {
            cellPush.x = value;
        }
        mapSpecial = probe->mMap->mUnk_1ae0;
        if (mapSpecial == NULL) {
            value = 0;
        } else {
            value = mapSpecial->vfunc_54(kind);
        }
        if (value != 0) {
            center = *pos;
            if (direction == FLOW_DIR_NEG_Z || direction == FLOW_DIR_POS_Z) {
                center.x = (center.x / 0x2000) << 13;
                center.x += 0x1000;
            } else if (direction == FLOW_DIR_NEG_X || direction == FLOW_DIR_POS_X) {
                center.z = (center.z / 0x2000) << 13;
                center.z += 0x1000;
            }
            func_02057314_inline2(&center, pos);
            center.y = 0;
            if (func_020b126c(&center) > 0x200) {
                func_020b12fc(&center, 0x200);
            }
            func_020b1434(&cellPush, &center);
        }
        func_020b1434(&push, &cellPush);
    }
end:
    return (Unk02053e88A &) push;
}

u8 GetFlowKindLock(Unk02058450E *mapSpecial, s32 kind) {
    return mapSpecial->mUnk_50[kind].mLock;
}

s32 IsFlowLockedAt(MapColl *probe, Vec3 *pos) {
    s32 kind;
    s32 locked;
    Unk02003260C *map;
    if ((func_02057214_inline(probe, pos) & 0x80000000) != 0) {
        kind = func_02057214_inline(probe, pos) & 3;
        map = probe->mMap;
        if (map != NULL) {
            map = func_02057b8c_inline(pos);
        }
        if (map != NULL) {
            Unk02003260Y *mapSpecial = map->mUnk_1ae0;
            if (mapSpecial == NULL) {
                locked = 0;
            } else {
                locked = mapSpecial->vfunc_50(kind);
            }
        } else {
            locked = 0;
        }
    } else {
        locked = 0;
    }
    return locked;
}
