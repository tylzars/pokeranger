#include "main/code_020586a8.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"
#include "main/code_02048acc.h"
#include "main/code_02057214.h"

#pragma thumb off

s32 func_0205880c(MapColl *probe, Unk02003260C *map) {
    probe->mUnk_44 = map;
    return probe->mUnk_44->mUnk_354 != NULL;
}

s32 func_020587ec(MapColl *a) {
    return func_0205880c(a, (Unk02003260C *) data_020f44bc->mUnk_6f2c);
}

void func_020587e8(MapColl *a) {}

s32 func_020587d8(MapColl *probe, Vec3 *pos) {
    return IsProbeFreeAt(probe, pos, 0);
}

s32 func_020587c8(MapColl *a, Vec3 *b) {
    return IsProbeFreeAt(a, b, a->mUnk_08);
}

Unk02058450D MaskCellAttr(MapColl *probe, Unk02058450D attr) {
    Unk02058450D masked;
    s32 collision = attr.mUnk_00;
    if ((collision & 0x80000000) != 0) {
        collision = 0;
    }
    masked.mUnk_00 = collision & probe->mUnk_0c.mUnk_00;
    masked.mUnk_04 = attr.mUnk_04 & probe->mUnk_0c.mUnk_04;
    if (masked.mUnk_04 != 0) {
        masked.mUnk_00 = masked.mUnk_00 | 0x94;
    }
    return masked;
}

Unk02058450D GetMaskedCellAttr(MapColl *probe, s32 column, s32 row) {
    Unk02058450D none;
    Unk02003260C *map = probe->mUnk_44;
    if (map != NULL) {
        Unk02058450M *header = map->mUnk_354;
        Unk02058450D *attr;
        if (header != NULL && column >= 0 && (u32) column < header->mUnk_04 && row >= 0 &&
            (u32) row < header->mUnk_08) {
            u16 *cellRow = header->mUnk_00 + header->mUnk_04 * row;
            u16 value = cellRow[column];
            if ((value & 0x8000) > 0) {
                attr = map->mUnk_1ae8[value & 0x7fff].mUnk_0c;
            } else {
                attr = &header->mUnk_0c[value & 0xff];
            }
        } else {
            attr = &map->mUnk_0c;
        }
        if (attr != NULL) {
            return MaskCellAttr(probe, *attr);
        }
    }
    none.mUnk_00 = 0;
    none.mUnk_04 = 0;
    return none;
}
