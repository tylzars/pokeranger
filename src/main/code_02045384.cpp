#include "main/code_02045384.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02005c60.h"
#include "main/code_02006fc0.h"
#include "main/code_02006fc8.h"
#include "main/code_02007048.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "registers.h"
#include "code_020c39b8.h"

#pragma thumb on

void DrawSegmentChain(Unk02044bd4 *chain) {
    u16 color;
    s32 hiddenDefault;
    s32 fallbackHidden;
    s32 toonAttr;
    s32 plainAttr;
    u32 i;
    u32 hidden;
    s32 enabled = (chain->mUnk_65 & 1) != 0;
    if (enabled) {
        reg_G3_POLYGON_ATTR = 0x101e00c0;
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        Vec3 lastPosition = *chain->mUnk_04->vfunc_76();
        color = GetBillboardColor((Billboard *) ((u8 *) chain->mUnk_04 + 8));
        toonAttr = plainAttr = fallbackHidden = hiddenDefault = i = 0;
        for (; i < chain->mUnk_00->mUnk_00; i++) {
            if (chain->mUnk_00 != NULL && i <= chain->mUnk_00->mUnk_00) {
                hidden = ((chain->mUnk_214[i].mUnk_00->mUnk_84 & 1) == 0) ? hiddenDefault : 1;
            } else {
                hidden = fallbackHidden;
            }
            if (hidden > 0) {
                continue;
            }
            Vec3 position = *chain->mUnk_214[i].mUnk_00->vfunc_08();
            if (lastPosition.x == position.x && lastPosition.y == position.y && lastPosition.z == position.z) {
                continue;
            }
            lastPosition = position;
            SetBillboardColor(chain->mUnk_214[i].mUnk_00, color);
            Billboard *billboard = chain->mUnk_214[i].mUnk_00;
            billboard->mUnk_8c.mUnk_0e = chain->mUnk_04->mUnk_40c;
            billboard->mUnk_84 |= 0x100;
            u8 alpha = chain->mUnk_04->mUnk_412;
            billboard = chain->mUnk_214[i].mUnk_00;
            billboard->mUnk_8c.mUnk_10 = chain->mUnk_04->mUnk_410;
            billboard->mUnk_8c.mUnk_0c = alpha;
            billboard->mUnk_84 |= 0x100;
            if (chain->mUnk_04->vfunc_2() != 5 && chain->mUnk_04->vfunc_2() != 3 && chain->mUnk_04->mUnk_62b != 0) {
                reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
                G3X_SetToonTable(func_02005c60());
                SetZSortPolygonAttr(chain->mUnk_214[i].mUnk_00, toonAttr, 2, 3, 16, chain->mUnk_04->mUnk_41f, toonAttr);
            } else {
                SetZSortPolygonAttr(chain->mUnk_214[i].mUnk_00, plainAttr, plainAttr, 3, 16, chain->mUnk_04->mUnk_41f,
                                    plainAttr);
            }
            DrawOrAddZSort(chain->mUnk_214[i].mUnk_00, position.z + (i - chain->mUnk_00->mUnk_00 - 1) * 100, 3);
        }
    }
}
