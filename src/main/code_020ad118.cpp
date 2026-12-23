#include "main/code_020ad118.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020621c0.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Com(a), mPenState(b), mCenterX(c), mCenterY(d), mInnerRadius(e), mInnerSweep(f), mOuterSweep(g) {}

void AddHayateDemo(void *pen, Unk020a9b4cA *list) {
    Unk020ad118A coms;
    coms.mUnk_08[0] = new ComWait(60, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mUnk_08[0]);
    coms.mUnk_08[1] = new ComDebug(0, "HAYATE_30");
    AddComInline(list, &coms.mUnk_08[1]);
    coms.mUnk_08[2] = new ComLinear(60, DEMO_PEN_HIDDEN, 40, 112);
    AddComInline(list, &coms.mUnk_08[2]);
    coms.mUnk_08[3] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[3]);
    coms.mUnk_08[4] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[4]);
    coms.mUnk_08[5] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[5]);
    coms.mUnk_08[6] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[6]);
    coms.mUnk_08[7] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[7]);
    coms.mUnk_08[8] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[8]);
    coms.mUnk_08[9] = new ComDebug(0, "HAYATE_31");
    AddComInline(list, &coms.mUnk_08[9]);
    coms.mUnk_08[10] = new ComLinear(20, DEMO_PEN_DOWN, 64, 64);
    AddComInline(list, &coms.mUnk_08[10]);
    coms.mUnk_08[11] = new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 2000);
    AddComInline(list, &coms.mUnk_08[11]);
    coms.mUnk_08[12] = new ComDebug(0, "HAYATE_32");
    AddComInline(list, &coms.mUnk_08[12]);
    coms.mUnk_08[13] = new ComArc(64, DEMO_PEN_DOWN, 128, 96, 0, 0, 2500);
    AddComInline(list, &coms.mUnk_08[13]);
    coms.mUnk_08[14] = new ComDebug(0, "HAYATE_33");
    AddComInline(list, &coms.mUnk_08[14]);
    coms.mUnk_08[15] = new ComArc(116, DEMO_PEN_DOWN, 128, 96, 10, 1000, 9500);
    AddComInline(list, &coms.mUnk_08[15]);
    coms.mUnk_08[16] = new ComDebug(0, "HAYATE_34");
    AddComInline(list, &coms.mUnk_08[16]);
    coms.mUnk_08[17] = new ComArc(10, DEMO_PEN_DOWN, 128, 96, 0, 0, 100);
    AddComInline(list, &coms.mUnk_08[17]);
    coms.mUnk_08[18] = new ComWait(120, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[18]);
    coms.mUnk_08[19] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[19]);
    coms.mUnk_08[20] = new ComWait(180, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mUnk_08[20]);
    coms.mUnk_08[21] = new ComDebug(0, "HAYATE_35");
    AddComInline(list, &coms.mUnk_08[21]);
    coms.mUnk_08[22] = new ComLinear(30, DEMO_PEN_HIDDEN, 64, 96);
    AddComInline(list, &coms.mUnk_08[22]);
    coms.mUnk_08[23] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[23]);
    coms.mUnk_08[24] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[24]);
    coms.mUnk_08[25] = new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024);
    AddComInline(list, &coms.mUnk_08[25]);
    coms.mUnk_08[26] = new ComDebug(0, "HAYATE_36");
    AddComInline(list, &coms.mUnk_08[26]);
    coms.mUnk_08[27] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[27]);
    coms.mUnk_08[28] = new ComLinear(60, DEMO_PEN_UP, 128, 64);
    AddComInline(list, &coms.mUnk_08[28]);
    coms.mUnk_08[29] = new ComArc(60, DEMO_PEN_DOWN, 64, 64, 0, 0, 1024);
    AddComInline(list, &coms.mUnk_08[29]);
    coms.mUnk_08[30] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[30]);
    coms.mUnk_08[31] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mUnk_08[31]);
    coms.mUnk_08[32] = new ComDebug(0, "HAYATE_37");
    AddComInline(list, &coms.mUnk_08[32]);
    coms.mUnk_08[33] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mUnk_08[33]);
    coms.mUnk_08[34] = new ComLinear(30, DEMO_PEN_UP, 128, 160);
    AddComInline(list, &coms.mUnk_08[34]);
    coms.mUnk_08[35] = new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024);
    AddComInline(list, &coms.mUnk_08[35]);
    coms.mUnk_08[36] = new ComWait(20, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[36]);
    coms.mUnk_08[37] = new ComWait(10, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[37]);
    coms.mUnk_08[38] = new ComDebug(0, "HAYATE_38");
    AddComInline(list, &coms.mUnk_08[38]);
    coms.mUnk_08[39] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[39]);
    coms.mUnk_08[40] = new ComLinear(30, DEMO_PEN_UP, 192, 96);
    AddComInline(list, &coms.mUnk_08[40]);
    coms.mUnk_08[41] = new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024);
    AddComInline(list, &coms.mUnk_08[41]);
    coms.mUnk_08[42] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[42]);
    coms.mUnk_08[43] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mUnk_08[43]);
    coms.mUnk_08[44] = new ComDebug(0, "HAYATE_39");
    AddComInline(list, &coms.mUnk_08[44]);
    coms.mUnk_08[45] = new ComLinear(60, DEMO_PEN_HIDDEN, 64, 120);
    AddComInline(list, &coms.mUnk_08[45]);
    coms.mUnk_08[46] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[46]);
    coms.mUnk_08[47] = new ComLinear(15, DEMO_PEN_DOWN, 64, 96);
    AddComInline(list, &coms.mUnk_08[47]);
    coms.mUnk_08[48] = new ComArc(225, DEMO_PEN_DOWN, 128, 96, 10, 1000, 26800);
    AddComInline(list, &coms.mUnk_08[48]);
    coms.mUnk_08[49] = new ComDebug(0, "HAYATE_41");
    AddComInline(list, &coms.mUnk_08[49]);
    coms.mUnk_08[50] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mUnk_08[50]);
    coms.mUnk_08[51] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms.mUnk_08[51]);
    coms.mUnk_08[52] = new ComWait(90, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mUnk_08[52]);
    coms.mUnk_08[53] = new ComDebug(0, "HAYATE_42");
    AddComInline(list, &coms.mUnk_08[53]);
}
