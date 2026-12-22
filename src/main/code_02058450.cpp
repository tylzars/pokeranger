#include "main/code_02058450.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

#pragma thumb off

s32 GetCellTerrain(Unk02058450E *probe, Unk02058450D *cell) {
    Unk02003260C *map = probe->mUnk_44;
    s32 terrain;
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
            terrain = attr->mUnk_04;
        } else {
            terrain = map->mUnk_0c.mUnk_04;
        }
    } else {
        terrain = 0;
    }
    return terrain;
}
