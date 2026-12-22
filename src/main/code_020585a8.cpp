#include "main/code_020585a8.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

#pragma thumb off

s32 func_02058668(s32 a, s32 b) {
    s32 t = b - (b & -0x1000);
    u32 c;
    if (((t < 0) ? (-t) : (t)) < 0x200) {
        c = b;
        c = (u32) (c & -0x1000);
        if (t > 0) {
            c += 0x200;
            b = c;
        } else {
            b = c - 0x200;
        }
    }
    return b;
}

s32 GetCellCollision(Unk02058450E *probe, Unk02058450D *cell) {
    Unk02003260C *map = probe->mUnk_44;
    s32 collision;
    if (map != NULL) {
        Unk02058450M *header = map->mUnk_354;
        s32 y = cell->mUnk_04;
        s32 x = cell->mUnk_00;
        Unk02058450D *attr;
        if (header != NULL && x >= 0 && (u32) x < header->mUnk_04 && y >= 0 && (u32) y < header->mUnk_08) {
            u16 *row = header->mUnk_00 + header->mUnk_04 * y;
            u16 value = row[x];
            if ((value & 0x8000) > 0) {
                attr = map->mUnk_1ae8[value & 0x7fff].mUnk_0c;
            } else {
                attr = &header->mUnk_0c[value & 0xff];
            }
        } else {
            attr = &map->mUnk_0c;
        }
        if (attr != NULL) {
            collision = attr->mUnk_00;
        } else {
            collision = map->mUnk_0c.mUnk_00;
        }
    } else {
        collision = 0;
    }
    return collision;
}
