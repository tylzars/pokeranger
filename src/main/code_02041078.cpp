#include "main/code_02041078.h"

Vec3 func_02041078(UnkStruct_020346f0 *a, u32 b) {
    Vec3 v;
    Unk0203f27cE *p;
    switch (b) {
        case 0:
        case 1:
            v.x = a->mUnk_4b8->mUnk_28->mUnk_0c[b].mUnk_00 << 9;
            v.y = a->mUnk_4b8->mUnk_28->mUnk_0c[b].mUnk_01 << 9;
            v.z = a->mUnk_4b8->mUnk_28->mUnk_0c[b].mUnk_02 << 9;
            break;
        case 2:
            p = a->mUnk_4b8->mUnk_28;
            v.x = -p->mUnk_0c[1].mUnk_00 << 9;
            v.y = p->mUnk_0c[1].mUnk_01 << 9;
            v.z = p->mUnk_0c[1].mUnk_02 << 9;
            break;
        case 3:
            p = a->mUnk_4b8->mUnk_28;
            v.x = -p->mUnk_0c[0].mUnk_00 << 9;
            v.y = p->mUnk_0c[0].mUnk_01 << 9;
            v.z = p->mUnk_0c[0].mUnk_02 << 9;
            break;
    }
    return v;
}
