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
    HayateDemoComs coms;
    coms.mComs[0] = new ComWait(60, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mComs[0]);
    coms.mComs[1] = new ComDebug(0, "HAYATE_30");
    AddComInline(list, &coms.mComs[1]);
    coms.mComs[2] = new ComLinear(60, DEMO_PEN_HIDDEN, 40, 112);
    AddComInline(list, &coms.mComs[2]);
    coms.mComs[3] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[3]);
    coms.mComs[4] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[4]);
    coms.mComs[5] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[5]);
    coms.mComs[6] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[6]);
    coms.mComs[7] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[7]);
    coms.mComs[8] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[8]);
    coms.mComs[9] = new ComDebug(0, "HAYATE_31");
    AddComInline(list, &coms.mComs[9]);
    coms.mComs[10] = new ComLinear(20, DEMO_PEN_DOWN, 64, 64);
    AddComInline(list, &coms.mComs[10]);
    coms.mComs[11] = new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 2000);
    AddComInline(list, &coms.mComs[11]);
    coms.mComs[12] = new ComDebug(0, "HAYATE_32");
    AddComInline(list, &coms.mComs[12]);
    coms.mComs[13] = new ComArc(64, DEMO_PEN_DOWN, 128, 96, 0, 0, 2500);
    AddComInline(list, &coms.mComs[13]);
    coms.mComs[14] = new ComDebug(0, "HAYATE_33");
    AddComInline(list, &coms.mComs[14]);
    coms.mComs[15] = new ComArc(116, DEMO_PEN_DOWN, 128, 96, 10, 1000, 9500);
    AddComInline(list, &coms.mComs[15]);
    coms.mComs[16] = new ComDebug(0, "HAYATE_34");
    AddComInline(list, &coms.mComs[16]);
    coms.mComs[17] = new ComArc(10, DEMO_PEN_DOWN, 128, 96, 0, 0, 100);
    AddComInline(list, &coms.mComs[17]);
    coms.mComs[18] = new ComWait(120, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[18]);
    coms.mComs[19] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[19]);
    coms.mComs[20] = new ComWait(180, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mComs[20]);
    coms.mComs[21] = new ComDebug(0, "HAYATE_35");
    AddComInline(list, &coms.mComs[21]);
    coms.mComs[22] = new ComLinear(30, DEMO_PEN_HIDDEN, 64, 96);
    AddComInline(list, &coms.mComs[22]);
    coms.mComs[23] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[23]);
    coms.mComs[24] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[24]);
    coms.mComs[25] = new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024);
    AddComInline(list, &coms.mComs[25]);
    coms.mComs[26] = new ComDebug(0, "HAYATE_36");
    AddComInline(list, &coms.mComs[26]);
    coms.mComs[27] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[27]);
    coms.mComs[28] = new ComLinear(60, DEMO_PEN_UP, 128, 64);
    AddComInline(list, &coms.mComs[28]);
    coms.mComs[29] = new ComArc(60, DEMO_PEN_DOWN, 64, 64, 0, 0, 1024);
    AddComInline(list, &coms.mComs[29]);
    coms.mComs[30] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[30]);
    coms.mComs[31] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mComs[31]);
    coms.mComs[32] = new ComDebug(0, "HAYATE_37");
    AddComInline(list, &coms.mComs[32]);
    coms.mComs[33] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mComs[33]);
    coms.mComs[34] = new ComLinear(30, DEMO_PEN_UP, 128, 160);
    AddComInline(list, &coms.mComs[34]);
    coms.mComs[35] = new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024);
    AddComInline(list, &coms.mComs[35]);
    coms.mComs[36] = new ComWait(20, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[36]);
    coms.mComs[37] = new ComWait(10, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[37]);
    coms.mComs[38] = new ComDebug(0, "HAYATE_38");
    AddComInline(list, &coms.mComs[38]);
    coms.mComs[39] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[39]);
    coms.mComs[40] = new ComLinear(30, DEMO_PEN_UP, 192, 96);
    AddComInline(list, &coms.mComs[40]);
    coms.mComs[41] = new ComArc(60, DEMO_PEN_DOWN, 128, 96, 0, 0, 1024);
    AddComInline(list, &coms.mComs[41]);
    coms.mComs[42] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[42]);
    coms.mComs[43] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mComs[43]);
    coms.mComs[44] = new ComDebug(0, "HAYATE_39");
    AddComInline(list, &coms.mComs[44]);
    coms.mComs[45] = new ComLinear(60, DEMO_PEN_HIDDEN, 64, 120);
    AddComInline(list, &coms.mComs[45]);
    coms.mComs[46] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[46]);
    coms.mComs[47] = new ComLinear(15, DEMO_PEN_DOWN, 64, 96);
    AddComInline(list, &coms.mComs[47]);
    coms.mComs[48] = new ComArc(225, DEMO_PEN_DOWN, 128, 96, 10, 1000, 26800);
    AddComInline(list, &coms.mComs[48]);
    coms.mComs[49] = new ComDebug(0, "HAYATE_41");
    AddComInline(list, &coms.mComs[49]);
    coms.mComs[50] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms.mComs[50]);
    coms.mComs[51] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms.mComs[51]);
    coms.mComs[52] = new ComWait(90, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms.mComs[52]);
    coms.mComs[53] = new ComDebug(0, "HAYATE_42");
    AddComInline(list, &coms.mComs[53]);
}
