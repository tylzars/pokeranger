#include "main/code_020a9470.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Com(a), mPenState(b), mCenterX(c), mCenterY(d), mInnerRadius(e), mInnerSweep(f), mOuterSweep(g) {}

void AddTapDemo(void *pen, Unk020a9b4cA *list) {
    Com *coms[3];
    coms[0] = new ComLinear(1, DEMO_PEN_HIDDEN, 107, 116);
    AddComInline(list, &coms[0]);
    coms[1] = new ComWait(59, DEMO_PEN_UP);
    AddComInline(list, &coms[1]);
    coms[2] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms[2]);
}

void AddArcDemo(void *pen, Unk020a9b4cA *list) {
    Com *coms[3];
    coms[0] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[0]);
    coms[1] = new ComArc(40, DEMO_PEN_DOWN, 50, 70, 0, 0, -850);
    AddComInline(list, &coms[1]);
    coms[2] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[2]);
}

void AddHoldDemo(void *pen, Unk020a9b4cA *list) {
    Com *coms[2];
    coms[0] = new ComLinear(1, DEMO_PEN_DOWN, 104, 25);
    AddComInline(list, &coms[0]);
    coms[1] = new ComWait(119, DEMO_PEN_DOWN);
    AddComInline(list, &coms[1]);
}

void AddTapAndLiftDemo(void *pen, Unk020a9b4cA *list) {
    Com *coms[4];
    coms[0] = new ComLinear(30, DEMO_PEN_HIDDEN, 104, 25);
    AddComInline(list, &coms[0]);
    coms[1] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[1]);
    coms[2] = new ComWait(60, DEMO_PEN_DOWN);
    AddComInline(list, &coms[2]);
    coms[3] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[3]);
}

void AddGlideDemo(void *pen, Unk020a9b4cA *list) {
    Com *coms[4];
    coms[0] = new ComLinear(1, DEMO_PEN_UP, 104, 25);
    AddComInline(list, &coms[0]);
    coms[1] = new ComLinear(59, DEMO_PEN_UP, 54, 100);
    AddComInline(list, &coms[1]);
    coms[2] = new ComWait(30, DEMO_PEN_DOWN);
    AddComInline(list, &coms[2]);
    coms[3] = new ComWait(30, DEMO_PEN_UP);
    AddComInline(list, &coms[3]);
}
