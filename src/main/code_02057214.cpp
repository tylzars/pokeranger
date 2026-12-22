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

static inline s32 func_02057214_inline(Unk02058450E *probe, Vec3 *pos) {
    s32 collision = func_02058540(probe, pos, 0x80000033);
    if ((collision & 0x80000000) == 0) {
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

static inline Unk02058450D func_02057b8c_inline3(Unk02003260C *map, Vec3 *pos) {
    Unk02058450D cell;
    func_02057ffc(&cell, map, pos);
    return cell;
}

u16 *FindBaseMapCell(Vec3 *pos) {
    Unk02003260C *map = func_02057b8c_inline(pos);
    if (map != NULL) {
        Unk02058450D cell = func_02057b8c_inline3(map, pos);
        Unk02058450M *header;
        header = map->mUnk_354;
        if (header != NULL) {
            u16 *row = header->mUnk_00 + header->mUnk_04 * cell.mUnk_04;
            u16 value = row[cell.mUnk_00];
            u16 *cellPtr = row + cell.mUnk_00;
            if ((value & 0x8000) > 0) {
                cellPtr = &map->mUnk_1ae8[value & 0x7fff].mUnk_10;
            }
            return cellPtr;
        }
        return NULL;
    }
    return NULL;
}

static inline Unk02058450D *func_02057c68_inline(Unk02003260C *map, Vec3 *pos) {
    Unk02058450D cell = func_02057b8c_inline3(map, pos);
    Unk02058450M *header;
    Unk02058450D *attr;
    header = map->mUnk_354;
    if (header != NULL && cell.mUnk_00 >= 0 && (u32) cell.mUnk_00 < header->mUnk_04 && cell.mUnk_04 >= 0 &&
        (u32) cell.mUnk_04 < header->mUnk_08) {
        u16 *row = header->mUnk_00 + header->mUnk_04 * cell.mUnk_04;
        u16 value = row[cell.mUnk_00];
        if ((value & 0x8000) > 0) {
            attr = map->mUnk_1ae8[value & 0x7fff].mUnk_0c;
        } else {
            attr = &header->mUnk_0c[value & 0xff];
        }
    } else {
        attr = &map->mUnk_0c;
    }
    return attr;
}

s32 GetMapCollisionAt(Vec3 *pos) {
    Unk02003260C *map = func_02057b8c_inline(pos);
    Unk02058450D *attr;
    if (map != NULL) {
        attr = func_02057c68_inline(map, pos);
    } else {
        attr = NULL;
    }
    if (attr != NULL) {
        return attr->mUnk_00;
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

s32 func_02057d9c(Vec3 *pos, s32 mask) {
    return mask & GetMapNonFlowCollisionAt(pos);
}

s32 func_02057c68(Vec3 *a) {
    Unk02003260C *p = func_02057b8c_inline(a);
    Unk02058450D *d;
    if (p != NULL) {
        d = func_02057c68_inline(p, a);
    } else {
        d = NULL;
    }
    if (d != NULL) {
        return d->mUnk_04;
    }
    return 0;
}

static inline s32 func_02057b8c_inline2(Unk02003260C *map, Unk02058450D *cell) {
    Unk02058450M *header = map->mUnk_354;
    if (header != NULL) {
        u16 *row = header->mUnk_00 + header->mUnk_04 * cell->mUnk_04;
        return (row[cell->mUnk_00] & 0x8000) > 0;
    }
    return 0;
}

s32 IsMapCellOverridden(Vec3 *pos) {
    Unk02003260C *map = func_02057b8c_inline(pos);
    if (map != NULL) {
        Unk02058450D cell = func_02057b8c_inline3(map, pos);
        return func_02057b8c_inline2(map, &cell);
    }
    return FALSE;
}

s32 IsAreaFreeAtCellOffset(Unk02058450E *probe, Vec3 *pos, s32 cellsX, s32 cellsZ) {
    Vec3 target;
    target.x = pos->x + (cellsX << 12);
    target.y = pos->y;
    target.z = pos->z + (cellsZ << 12);
    return func_020587c8(probe, &target);
}

s32 func_0205777c(void *p, Vec3 *b, Vec3 *c, Vec3 *d) {
    Unk02058450E *a = (Unk02058450E *) p;
    s32 x;
    s32 z;
    Vec3 v;
    if (c->x > 0x800) {
        if (IsAreaFreeAtCellOffset(a, b, 1, 1) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 1, -1) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 1, 2) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 1, -2) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 1, 3) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 1, -3) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
    } else if (c->x < -0x800) {
        if (IsAreaFreeAtCellOffset(a, b, -1, 1) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -1, -1) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -1, 2) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -1, -2) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -1, 3) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -1, -3) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
    } else if (c->z > 0x800) {
        if (IsAreaFreeAtCellOffset(a, b, 1, 1) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -1, 1) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 2, 1) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -2, 1) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 3, 1) != 0) {
            x = 1;
            z = 1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -3, 1) != 0) {
            x = -1;
            z = 1;
            goto found;
        }
    } else if (c->z < -0x800) {
        if (IsAreaFreeAtCellOffset(a, b, 1, -1) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -1, -1) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 2, -1) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -2, -1) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, 3, -1) != 0) {
            x = 1;
            z = -1;
            goto found;
        }
        if (IsAreaFreeAtCellOffset(a, b, -3, -1) != 0) {
            x = -1;
            z = -1;
            goto found;
        }
    }
    return FALSE;
found:
    func_020b1468(&v, x << 12, 0, z << 12);
    func_020b132c(&v);
    *d = v;
    return TRUE;
}

s32 func_02057738(void *a, Vec3 *b, Vec3 *c, Vec3 *d) {
    if (func_020587ec(a) != 0) {
        func_020587e8(a);
    }
    *d = *c;
    return FALSE;
}

s32 func_0205768c(void *p, Vec3 *b, Vec3 *c, Vec3 *d) {
    Unk02058450E *a = (Unk02058450E *) p;
    Vec3 v = *c;
    s32 y = v.y;
    BOOL r = FALSE;
    if (func_020587ec(a) != 0) {
        if (func_01ffc51c(a, b, &v) != 0) {
            Vec3 t = a->mUnk_18;
            v = t;
            r = TRUE;
        }
        func_020587e8(a);
    }
    v.y = y;
    *d = v;
    return r;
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

Unk02053e88A GetFlowPushAt(Unk02058450E *probe, Vec3 *pos, s32 applyAll) {
    Vec3 push;
    Vec3 cellPush;
    Vec3 center;
    Vec3 basePush;
    func_020b1468(&push, 0, 0, 0);
    if (probe->mUnk_44 != NULL) {
        Unk02003260Y *mapSpecial = probe->mUnk_44->mUnk_1ae0;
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
            mapSpecial = probe->mUnk_44->mUnk_1ae0;
            basePush = func_02057314_inline(mapSpecial, pos);
            func_020b1434(&push, &basePush);
        }
        if ((func_02057214_inline(probe, pos) & 0x80000000) == 0) {
            goto end;
        }
        attr = func_02057214_inline(probe, pos);
        kind = attr & 3;
        direction = attr & 0x30;
        mapSpecial = probe->mUnk_44->mUnk_1ae0;
        if (mapSpecial == NULL) {
            mode = 0;
        } else {
            mode = mapSpecial->vfunc_4c(kind);
        }
        if (applyAll != 0 || (mode == 1 && applyAll == 0) || mode == 3) {
        } else {
            goto end;
        }
        mapSpecial = probe->mUnk_44->mUnk_1ae0;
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
        mapSpecial = probe->mUnk_44->mUnk_1ae0;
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

s32 IsFlowLockedAt(Unk02058450E *probe, Vec3 *pos) {
    s32 kind;
    s32 locked;
    Unk02003260C *map;
    if ((func_02057214_inline(probe, pos) & 0x80000000) != 0) {
        kind = func_02057214_inline(probe, pos) & 3;
        map = probe->mUnk_44;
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
