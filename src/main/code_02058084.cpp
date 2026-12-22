#include "main/code_02058084.h"
#include "main/code_02003260.h"
#include "main/code_02048acc.h"
#include "main/code_02057214.h"
#include "main/code_02057ffc.h"
#include "main/code_02047210.h"
#include "main/code_020585a8.h"
#include "main/code_020346f0.h"

#pragma thumb off

static inline s32 func_02058108_inline(Unk02058450E *probe, u32 terrain) {
    if (probe->mUnk_44 != NULL) {
        return func_0205017c(probe->mUnk_44, terrain);
    }
    if (data_020f44bc->mUnk_6f2c == NULL) {
        return 0;
    }
    return func_0205017c(data_020f44bc->mUnk_6f2c, terrain);
}

s32 func_020583fc(void *p, Vec3 *b) {
    Unk02058450E *a = (Unk02058450E *) p;
    if (a->mUnk_44 != NULL) {
        Unk02058450D d;
        Unk02058450D v;
        func_02057ffc(&v, a->mUnk_44, b);
        d = v;
        return GetCellTerrain(a, &d);
    }
    return func_02057c68(b);
}

s32 func_020583e8(void *a, Vec3 *b, s32 c) {
    return c & func_020583fc(a, b);
}

static inline Unk02058450D func_02058360_inline(Unk02003260C *map, Vec3 *pos) {
    Unk02058450D cell;
    func_02057ffc(&cell, map, pos);
    return cell;
}

s32 func_02058360(void *p, Vec3 *b) {
    Unk02058450E *a = (Unk02058450E *) p;
    if (a->mUnk_44 != NULL) {
        Unk02058450D d = func_02058360_inline(a->mUnk_44, b);
        Unk02058450M *m;
        m = a->mUnk_44->mUnk_354;
        if (m != NULL) {
            u16 *w = m->mUnk_00 + m->mUnk_04 * d.mUnk_04;
            return (w[d.mUnk_00] & 0x8000) > 0;
        }
        return FALSE;
    }
    return IsMapCellOverridden(b);
}

s32 func_02058338(Vec3 *a) {
    u16 *r = FindBaseMapCell(a);
    if (r != NULL) {
        return (*r & 0x7f00) >> 8;
    }
    return 0;
}

enum Unk02058298A { Unk02058298A_0 };

void func_02058298(void *probe, Unk02003260C *map, Unk02058450D *cell, Unk0204fc00B *override) {
    Unk02058450M *header = map->mUnk_354;
    u16 *cellPtr;
    u16 *savedPtr;
    Unk02058298A row;
    if (header == NULL) {
        return;
    }
    row = (Unk02058298A) cell->mUnk_04;
    {
        Unk02058298A column = (Unk02058298A) cell->mUnk_00;
        cellPtr = header->mUnk_00 + header->mUnk_04 * (s32) row + (s32) column;
    }
    if (header != NULL) {
        u16 value = *cellPtr;
        savedPtr = cellPtr;
        if ((value & 0x8000) > 0) {
            savedPtr = &map->mUnk_1ae8[value & 0x7fff].mUnk_10;
        }
    } else {
        savedPtr = NULL;
    }
    override->mUnk_10 = *savedPtr;
    *cellPtr = (u16) (override - map->mUnk_1ae8) | 0x8000;
}

s32 func_02058244(void *probe, Unk02003260C *map, Unk02058450D *cell, Unk0204fc00B *override) {
    Unk02058450M *header = map->mUnk_354;
    if (header != NULL) {
        if ((((const Unk0204fc00B *) override)->mUnk_10 & 0x8000) <= 0) {
            Unk02058298A rowStart = (Unk02058298A) (header->mUnk_04 * cell->mUnk_04);
            Unk02058298A cells = (Unk02058298A) (u32) header->mUnk_00;
            u32 address = cell->mUnk_00 * 2;
            address += (u32) ((u16 *) (u32) cells + (s32) rowStart);
            *(u16 *) address = override->mUnk_10;
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_02058154(void *probeArg, Vec3 *pos) {
    Unk02058450E *probe = (Unk02058450E *) probeArg;
    s32 maxHeight;
    s32 height = 0;
    u32 terrain = func_020583fc(probe, pos);
    s32 i;
    s32 steps;
    if (probe->mUnk_44 != NULL) {
        maxHeight = func_0205017c(probe->mUnk_44, terrain);
    } else if (data_020f44bc->mUnk_6f2c == NULL) {
        maxHeight = 0;
    } else {
        maxHeight = func_0205017c(data_020f44bc->mUnk_6f2c, terrain);
    }
    Vec3 point = *pos;
    i = 0;
    steps = maxHeight / 8 + 1;
    while (i < steps) {
        if ((terrain & func_020583fc(probe, &point)) == 0) {
            break;
        }
        height += 8;
        point.z -= 0x1000;
        i++;
    }

    height -= 7 - (pos->z >> 9 & 7);
    if (height > maxHeight) {
        height = maxHeight;
    } else if (height < 0) {
        height = 0;
    }
    return height;
}

s32 GetProbeTerrainHeight(Unk02058450E *probe, Vec3 *pos) {
    u32 terrain = func_020583fc(probe, pos);
    return func_02058108_inline(probe, terrain);
}

s32 func_020580d0(Unk02058450E *probe, Vec3 *pos) {
    s32 height = GetProbeTerrainHeight(probe, pos);
    if (height == 0) {
        return FALSE;
    }
    return height == func_02058154(probe, pos);
}

s32 func_02058084(Unk02058450E *probe, Vec3 *pos) {
    u32 terrain = func_020583fc(probe, pos);
    if (probe->mUnk_44 != NULL) {
        return func_02050110(probe->mUnk_44, terrain);
    }
    if (data_020f44bc->mUnk_6f2c == NULL) {
        return 0;
    }
    return func_02050110(data_020f44bc->mUnk_6f2c, terrain);
}
