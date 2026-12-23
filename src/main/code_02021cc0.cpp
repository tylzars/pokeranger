#include "main/code_02021cc0.h"
#include "itcm/code_01ff9ddc.h"
#include "main/code_02023760.h"
#include "main/code_02021460.h"
#include "main/code_02026570.h"
#include "main/code_02025bbc.h"
#include "main/code_02020ea8.h"
#include "main/code_020207ac.h"
#include "main/code_020222a8.h"
#include "main/code_02022f98.h"
#include "main/code_02023168.h"
#include "main/code_0201f8d4.h"
#include "main/code_0206fd84.h"
#include "fixed_vector_math.h"
#include "code_020c1504.h"
#include "registers.h"
#include "main/code_02024a4c.h"
#include "main/code_02047210.h"
#include "main/code_0206facc.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"

#pragma thumb off

void UpdateCaptureLine(CaptureLine *line) {
    s32 hitCharacter;
    s32 hitArea;
    line->mUnk_1004 = line->mUnk_1000;
    line->mUnk_4dbc = 0;
    line->mUnk_4c83 = 0;
    if (line->mUnk_4c9c != 0) {
        line->mUnk_4c9c--;
    }
    func_02025a54(line);
    func_02025858(line);
    line->mUnk_e2b0 = 0;
    UpdateLinePoints(line, line->mUnk_4c84, line->mUnk_4c86, 0x4000);
    if (line->mUnk_4c80 != 0) {
        if (line->mUnk_1004 != line->mUnk_1000 && line->mUnk_1000 >= 0) {
            func_02022808(line);
            TrimLineToLimit(line);
        }
    }
    if (line->mUnk_4c82 != 0) {
        FinishLineCaptures(line);
        line->mUnk_dd50.y = -100;
        line->mUnk_dd50.x = line->mUnk_dd50.y;
    }
    line->mUnk_4c94 = 0;
    hitCharacter = CollideLineWithCharacters(line);
    hitArea = CollideLineWithHitAreas(line);
    if (hitCharacter != 0 || hitArea != 0) {
        func_020261d0(line);
    }
    UpdateRepeatLoops(line);
    func_020254e8(line);
    func_02025140(line);
    func_02024edc(line);
    func_02024a4c(line);
    func_020247a8(line);
    func_020242a0(line);
    func_02024698(line);
    func_02024278(line);
    func_02024244(line);
    func_02024550(line);
    func_0202421c(line);
    func_02024114(line);
    func_02023fc8(line);
    func_02023760(line);
    func_02023760(line);
    func_0202360c(line);
    func_02023168(line);
    func_02022ffc(line);
    func_02026ca8(line->mUnk_4dc0, 0x80);
    func_02022f98(line);
    UpdateFlyingEffects((FlyingEffectSet *) &line->mUnk_01f8);
    if (TryTakeArrivedEffect((FlyingEffectSet *) &line->mUnk_01f8) != 0) {
        func_02070808(data_020f4724, 5);
    }
    MenuBase *menu = data_020f4724->mUnk_09c;
    s32 typeTimer = line->mUnk_e200;
    if (menu != 0) {
        menu->func_v16(typeTimer);
    }
    line->mUnk_e2b8++;
}

void UpdateLinePoints(CaptureLine *line, s32 touchX, s32 touchY, s32 minDistance) {
    s32 segmentLength = 0;
    s32 previousHead = line->mUnk_1000;
    if (line->mUnk_4c80 != 0) {
        if (line->mUnk_4c81 != 0) {
            line->mUnk_1000 = segmentLength;
        } else if (previousHead >= 0) {
            s32 x = (s16) line->mUnk_0400[previousHead].mUnk_00;
            s32 y = (s16) line->mUnk_0400[previousHead].mUnk_02;
            s32 deltaX = touchX - x;
            s32 deltaY = touchY - y;
            segmentLength = FX_Sqrt(deltaX * deltaX + deltaY * deltaY << 12);
            if (segmentLength >= minDistance) {
                if (line->mUnk_1000 < 127) {
                    line->mUnk_1000++;
                }
            }
        }
        if (previousHead != line->mUnk_1000) {
            line->mUnk_0400[line->mUnk_1000].mUnk_00 = touchX;
            line->mUnk_0400[line->mUnk_1000].mUnk_02 = touchY;
            line->mUnk_0400[line->mUnk_1000].mUnk_14 = segmentLength;
            line->mUnk_1008 += segmentLength;
            line->mUnk_4db4 += segmentLength;
            SetLineEdgePoints(line, line->mUnk_0400, line->mUnk_1000, 0x4000);
        }
    }
    if (line->mUnk_4c82 != 0) {
        if (line->mUnk_1000 >= 0) {
            line->mUnk_4c83 = 1;
            line->mUnk_1000 = -1;
        }
        line->mUnk_1008 = 0;
    }
    line->mUnk_e2b0 += segmentLength;
}

void DrawScreenFlash(CaptureLine *line) {
    if (line->mUnk_4c98 != 0) {
        line->mUnk_4c98 = line->mUnk_4c98 - 1;
        if ((line->mUnk_4c98 & 3) != 0) {
            reg_G3_COLOR = 0x7fff;
        } else {
            reg_G3_COLOR = 31;
        }
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x1f00c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0x9000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    } else {
        func_02020114(data_020f18c8, line->mUnk_e3cc);
    }
}

void CaptureLine::Draw() {
    NopCaptureLine();
    if (mUnk_0004.func_v0() == 0) {
        return;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    DrawCaptureNumbers(&mUnk_5b48);
    s32 t = func_020669bc(&mUnk_55cc);
    if (t != 0) {
        reg_G3_POLYGON_ATTR = (func_020669c4(&mUnk_55cc) << 24) | 0xc0 | ((t & 0xff) << 16);
        mUnk_55cc.vfunc_0c();
    }
    s32 u = func_020669bc(&mUnk_5888);
    if (u != 0) {
        reg_G3_POLYGON_ATTR = (func_020669c4(&mUnk_5888) << 24) | 0xc0 | ((u & 0xff) << 16);
        mUnk_5888.vfunc_0c();
    }
    DrawFlashAndLine(this);
    func_02026864(mUnk_4dc0, 0x80, mUnk_e2b8);
    mUnk_0004.func_v1();
}
