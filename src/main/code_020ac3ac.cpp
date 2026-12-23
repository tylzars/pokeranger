#include "main/code_020ac3ac.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Com(a), mPenState(b), mCenterX(c), mCenterY(d), mInnerRadius(e), mInnerSweep(f), mOuterSweep(g) {}

void AddHeroineDemo(void *pen, Unk020a9b4cA *list) {
    Com *coms[31];
    coms[0] = new ComWait(60, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[0]);
    coms[1] = new ComDebug(0, "HIROINE_HIRO_04");
    AddComInline(list, &coms[1]);
    coms[2] = new ComWait(90, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[2]);
    coms[3] = new ComDebug(0, "HIROINE_HIRO_05");
    AddComInline(list, &coms[3]);
    coms[4] = new ComLinear(10, DEMO_PEN_HIDDEN, 140, 140);
    AddComInline(list, &coms[4]);
    coms[5] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms[5]);
    coms[6] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms[6]);
    coms[7] = new ComArc(300, DEMO_PEN_DOWN, 128, 76, 10, 1000, 32000);
    AddComInline(list, &coms[7]);
    coms[8] = new ComDebug(0, "HIROINE_HIRO_06");
    AddComInline(list, &coms[8]);
    coms[9] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms[9]);
    coms[10] = new ComDebug(0, "HIRONE_HIRO_09");
    AddComInline(list, &coms[10]);
    coms[11] = new ComLinear(60, DEMO_PEN_UP, 245, 180);
    AddComInline(list, &coms[11]);
    coms[12] = new ComWait(60, DEMO_PEN_UP);
    AddComInline(list, &coms[12]);
    coms[13] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[13]);
    coms[14] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[14]);
    coms[15] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[15]);
    coms[16] = new ComDebug(0, "HEROINE_HERO_07");
    AddComInline(list, &coms[16]);
    coms[17] = new ComLinear(60, DEMO_PEN_HIDDEN, 64, 64);
    AddComInline(list, &coms[17]);
    coms[18] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[18]);
    coms[19] = new ComLinear(60, DEMO_PEN_UP, 96, 88);
    AddComInline(list, &coms[19]);
    coms[20] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[20]);
    coms[21] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[21]);
    coms[22] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[22]);
    coms[23] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[23]);
    coms[24] = new ComDebug(0, "HEROINE_HERO_08");
    AddComInline(list, &coms[24]);
    coms[25] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[25]);
    coms[26] = new ComLinear(40, DEMO_PEN_UP, 128, 32);
    AddComInline(list, &coms[26]);
    coms[27] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[27]);
    coms[28] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[28]);
    coms[29] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[29]);
    coms[30] = new ComWait(30, DEMO_PEN_HIDDEN);
    AddComInline(list, &coms[30]);
}
