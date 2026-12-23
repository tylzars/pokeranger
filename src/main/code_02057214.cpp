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

static inline s32 GetProbeFlowBits(MapColl &probe, Vec3 *pos) {
    s32 collision = GetProbeCollisionBitsAt(probe, pos, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
    if ((collision & MAP_ATTR_FLOW) == 0) {
        collision = 0;
    }
    return collision;
}

static inline Map *FindCollMapAtPosition(Vec3 *pos) {
    MapMgr *mapMgr = gMapMgr;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != NULL && mapMgr->mMaps[i]->ContainsPoint(pos) != 0) {
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

static inline MapCellAttr GetMapCellPos(Map *map, Vec3 *pos) {
    MapCellAttr cell;
    ComputeMapCellPos(&cell, map, pos);
    return cell;
}

u16 *FindBaseMapCell(Vec3 *pos) {
    Map *map = FindCollMapAtPosition(pos);
    if (map != NULL) {
        MapCellAttr cell = GetMapCellPos(map, pos);
        MapCollHeader *header;
        header = map->mCollHeader;
        if (header != NULL) {
            u16 *row = header->mCells + header->mWidth * cell.mTerrain;
            u16 value = row[cell.mCollision];
            u16 *cellPtr = row + cell.mCollision;
            if ((value & MAP_CELL_OVERRIDE) > 0) {
                cellPtr = &map->mCellOverrides[value & MAP_CELL_OVERRIDE_INDEX].mSavedCell;
            }
            return cellPtr;
        }
        return NULL;
    }
    return NULL;
}

static inline MapCellAttr *GetMapCellAttr(Map *map, Vec3 *pos) {
    MapCellAttr cell = GetMapCellPos(map, pos);
    MapCollHeader *header;
    MapCellAttr *attr;
    header = map->mCollHeader;
    if (header != NULL && cell.mCollision >= 0 && cell.mCollision < header->mWidth && cell.mTerrain >= 0 &&
        cell.mTerrain < header->mHeight) {
        u16 *row = header->mCells + header->mWidth * cell.mTerrain;
        u16 value = row[cell.mCollision];
        if ((value & MAP_CELL_OVERRIDE) > 0) {
            attr = map->mCellOverrides[value & MAP_CELL_OVERRIDE_INDEX].mAttr;
        } else {
            attr = &header->mAttrs[value & MAP_CELL_ATTR_INDEX];
        }
    } else {
        attr = &map->mDefaultCellAttr;
    }
    return attr;
}

s32 GetMapCollisionAt(Vec3 *pos) {
    Map *map = FindCollMapAtPosition(pos);
    MapCellAttr *attr;
    if (map != NULL) {
        attr = GetMapCellAttr(map, pos);
    } else {
        attr = NULL;
    }
    if (attr != NULL) {
        return attr->mCollision;
    }
    return 0;
}

static inline Vec3 GetMapSpecialBaseFlow(MapSpecial *mapSpecial, Vec3 *pos) {
    Vec3 zero;
    if (mapSpecial != NULL) {
        return mapSpecial->GetBaseFlowVelocity(pos);
    }
    zero.z = 0;
    zero.y = 0;
    zero.x = 0;
    return zero;
}

static inline void SubtractFlowVecCopy(Vec3 *vec, Vec3 *subtracted) {
    Vec3 copy;
    copy.x = subtracted->x;
    copy.y = subtracted->y;
    copy.z = subtracted->z;
    SubtractFromVec(vec, copy);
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
    Map *map = FindCollMapAtPosition(pos);
    MapCellAttr *attr;
    if (map != NULL) {
        attr = GetMapCellAttr(map, pos);
    } else {
        attr = NULL;
    }
    if (attr != NULL) {
        return attr->mTerrain;
    }
    return 0;
}

static inline s32 IsCellPosOverridden(Map *map, MapCellAttr *cell) {
    MapCollHeader *header = map->mCollHeader;
    if (header != NULL) {
        u16 *row = header->mCells + header->mWidth * cell->mTerrain;
        return (row[cell->mCollision] & MAP_CELL_OVERRIDE) > 0;
    }
    return 0;
}

s32 IsMapCellOverridden(Vec3 *pos) {
    Map *map = FindCollMapAtPosition(pos);
    if (map != NULL) {
        MapCellAttr cell = GetMapCellPos(map, pos);
        return IsCellPosOverridden(map, &cell);
    }
    return FALSE;
}

BOOL IsAreaFreeAtCellOffset(MapColl &probe, Vec3 *pos, s32 cellsX, s32 cellsZ) {
    Vec3 target;
    target.x = pos->x + (cellsX << 12);
    target.y = pos->y;
    target.z = pos->z + (cellsZ << 12);
    return IsProbeAreaFree(probe, &target);
}

s32 FindSidestepDirection(MapColl &probe, Vec3 *pos, Vec3 *move, Vec3 *direction) {
    s32 stepX;
    s32 stepZ;
    Vec3 dir;
    do {
        if (move->x > 0x800) {
            if (IsAreaFreeAtCellOffset(probe, pos, 1, 1) != 0) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, -1) != 0) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, 2) != 0) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, -2) != 0) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, 3) != 0) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 1, -3) != 0) {
                stepX = 1;
                stepZ = -1;
                break;
            }
        } else if (move->x < -0x800) {
            if (IsAreaFreeAtCellOffset(probe, pos, -1, 1) != 0) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, -1) != 0) {
                stepX = -1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, 2) != 0) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, -2) != 0) {
                stepX = -1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, 3) != 0) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, -3) != 0) {
                stepX = -1;
                stepZ = -1;
                break;
            }
        } else if (move->z > 0x800) {
            if (IsAreaFreeAtCellOffset(probe, pos, 1, 1) != 0) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, 1) != 0) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 2, 1) != 0) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -2, 1) != 0) {
                stepX = -1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 3, 1) != 0) {
                stepX = 1;
                stepZ = 1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -3, 1) != 0) {
                stepX = -1;
                stepZ = 1;
                break;
            }
        } else if (move->z < -0x800) {
            if (IsAreaFreeAtCellOffset(probe, pos, 1, -1) != 0) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -1, -1) != 0) {
                stepX = -1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 2, -1) != 0) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -2, -1) != 0) {
                stepX = -1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, 3, -1) != 0) {
                stepX = 1;
                stepZ = -1;
                break;
            }
            if (IsAreaFreeAtCellOffset(probe, pos, -3, -1) != 0) {
                stepX = -1;
                stepZ = -1;
                break;
            }
        }
        return FALSE;
    } while (0);
    SetVec(&dir, stepX << 12, 0, stepZ << 12);
    NormalizeVec(&dir);
    *direction = dir;
    return TRUE;
}

s32 MoveWithoutCollision(MapColl &probe, Vec3 *pos, Vec3 *target, Vec3 *result) {
    if (SetProbeCurrentMap(probe) != 0) {
        NopMapCollProbe(probe);
    }
    *result = *target;
    return FALSE;
}

s32 MoveAndStopAtHit(MapColl &probe, Vec3 *pos, Vec3 *target, Vec3 *result) {
    Vec3 moved = *target;
    s32 height = moved.y;
    BOOL blocked = FALSE;
    if (SetProbeCurrentMap(probe) != 0) {
        if (SweepProbeAgainstWalls(probe, pos, &moved) != 0) {
            Vec3 hitPos = probe.mHitPos;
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
    ScaleVec(&velocity, mapSpecial->mBaseFlowSpeed);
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

Vec3Result GetFlowPushAt(MapColl &probe, Vec3 *pos, s32 applyAll) {
    Vec3 push;
    Vec3 cellPush;
    Vec3 center;
    Vec3 basePush;
    SetVec(&push, 0, 0, 0);
    if (probe.mMap != NULL) {
        MapSpecial *mapSpecial = probe.mMap->mSpecial;
        s32 mode;
        s32 attr;
        s32 kind;
        s32 direction;
        s32 value;
        if (mapSpecial == NULL) {
            mode = 0;
        } else {
            mode = mapSpecial->GetBaseFlowMode();
        }
        if (applyAll != 0 || (mode == 1 && applyAll == 0) || mode == 3) {
            mapSpecial = probe.mMap->mSpecial;
            basePush = GetMapSpecialBaseFlow(mapSpecial, pos);
            AddToVec(&push, basePush);
        }
        if ((GetProbeFlowBits(probe, pos) & 0x80000000) != 0) {
            attr = GetProbeFlowBits(probe, pos);
            kind = attr & 3;
            direction = attr & 0x30;
            mapSpecial = probe.mMap->mSpecial;
            if (mapSpecial == NULL) {
                mode = 0;
            } else {
                mode = mapSpecial->GetFlowKindMode(kind);
            }
            if (applyAll != 0 || (mode == 1 && applyAll == 0) || mode == 3) {
                mapSpecial = probe.mMap->mSpecial;
                if (mapSpecial == NULL) {
                    value = 0;
                } else {
                    value = mapSpecial->GetFlowKindSpeed(kind);
                }
                if (value != 0) {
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
                    mapSpecial = probe.mMap->mSpecial;
                    if (mapSpecial == NULL) {
                        value = 0;
                    } else {
                        value = mapSpecial->GetFlowKindCentering(kind);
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
                        SubtractFlowVecCopy(&center, pos);
                        center.y = 0;
                        if (GetVecLengthXZ(&center) > 0x200) {
                            ResizeVec(&center, 0x200);
                        }
                        AddToVec(&cellPush, center);
                    }
                    AddToVec(&push, cellPush);
                }
            }
        }
    }
    return (Vec3Result &) push;
}

u8 GetFlowKindLock(Unk02058450E *mapSpecial, s32 kind) {
    return mapSpecial->mUnk_50[kind].mLock;
}

s32 IsFlowLockedAt(MapColl &probe, Vec3 *pos) {
    s32 kind;
    s32 locked;
    Map *map;
    if ((GetProbeFlowBits(probe, pos) & 0x80000000) != 0) {
        kind = GetProbeFlowBits(probe, pos) & 3;
        map = probe.mMap;
        if (map != NULL) {
            map = FindCollMapAtPosition(pos);
        }
        if (map != NULL) {
            MapSpecial *mapSpecial = map->mSpecial;
            if (mapSpecial == NULL) {
                locked = 0;
            } else {
                locked = mapSpecial->GetFlowKindLock(kind);
            }
        } else {
            locked = 0;
        }
    } else {
        locked = 0;
    }
    return locked;
}
