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

void DrawSegmentChain(SegmentChain *chain) {
    u16 color;
    s32 hiddenDefault;
    s32 fallbackHidden;
    s32 toonAttr;
    s32 plainAttr;
    u32 i;
    u32 hidden;
    s32 enabled = (chain->mFlags & 1) != 0;
    if (enabled) {
        reg_G3_POLYGON_ATTR = 0x101e00c0;
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        Vec3 lastPosition = *chain->mOwner->vfunc_76();
        color = GetBillboardColor((Billboard *) ((u8 *) chain->mOwner + 8));
        toonAttr = plainAttr = fallbackHidden = hiddenDefault = i = 0;
        for (; i < chain->mData->mSegmentCount; i++) {
            if (chain->mData != NULL && i <= chain->mData->mSegmentCount) {
                hidden = ((chain->mSegments[i].mBillboard->mUnk_84 & 1) == 0) ? hiddenDefault : 1;
            } else {
                hidden = fallbackHidden;
            }
            if (hidden > 0) {
                continue;
            }
            Vec3 position = *chain->mSegments[i].mBillboard->vfunc_08();
            if (lastPosition.x == position.x && lastPosition.y == position.y && lastPosition.z == position.z) {
                continue;
            }
            lastPosition = position;
            SetBillboardColor(chain->mSegments[i].mBillboard, color);
            Billboard *billboard = chain->mSegments[i].mBillboard;
            billboard->mUnk_8c.mUnk_0e = chain->mOwner->mUnk_40c;
            billboard->mUnk_84 |= 0x100;
            u8 alpha = chain->mOwner->mUnk_412;
            billboard = chain->mSegments[i].mBillboard;
            billboard->mUnk_8c.mUnk_10 = chain->mOwner->mUnk_410;
            billboard->mUnk_8c.mUnk_0c = alpha;
            billboard->mUnk_84 |= 0x100;
            if (chain->mOwner->vfunc_2() != 5 && chain->mOwner->vfunc_2() != 3 && chain->mOwner->mUnk_62b != 0) {
                reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
                G3X_SetToonTable(func_02005c60());
                SetZSortPolygonAttr(chain->mSegments[i].mBillboard, toonAttr, 2, 3, 16, chain->mOwner->mUnk_41f,
                                    toonAttr);
            } else {
                SetZSortPolygonAttr(chain->mSegments[i].mBillboard, plainAttr, plainAttr, 3, 16,
                                    chain->mOwner->mUnk_41f, plainAttr);
            }
            DrawOrAddZSort(chain->mSegments[i].mBillboard, position.z + (i - chain->mData->mSegmentCount - 1) * 100, 3);
        }
    }
}
