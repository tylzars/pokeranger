#include "main/code_020a9470.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Com(a), mUnk_08(b), mUnk_0c(c), mUnk_10(d), mUnk_14(e), mUnk_20(f), mUnk_24(g) {}

void func_020a9a04(void *pen, Unk020a9b4cA *list) {
    Com *coms[3];
    coms[0] = new ComLinear(1, 2, 107, 116);
    func_020ac358_inline(list, &coms[0]);
    coms[1] = new ComWait(59, 1);
    func_020ac358_inline(list, &coms[1]);
    coms[2] = new ComWait(60, 0);
    func_020ac358_inline(list, &coms[2]);
}

void func_020a98b0(void *pen, Unk020a9b4cA *list) {
    Com *coms[3];
    coms[0] = new ComWait(30, 0);
    func_020ac358_inline(list, &coms[0]);
    coms[1] = new ComArc(40, 0, 50, 70, 0, 0, -850);
    func_020ac358_inline(list, &coms[1]);
    coms[2] = new ComWait(30, 0);
    func_020ac358_inline(list, &coms[2]);
}

void func_020a97cc(void *pen, Unk020a9b4cA *list) {
    Com *coms[2];
    coms[0] = new ComLinear(1, 0, 104, 25);
    func_020ac358_inline(list, &coms[0]);
    coms[1] = new ComWait(119, 0);
    func_020ac358_inline(list, &coms[1]);
}

void func_020a9620(void *pen, Unk020a9b4cA *list) {
    Com *coms[4];
    coms[0] = new ComLinear(30, 2, 104, 25);
    func_020ac358_inline(list, &coms[0]);
    coms[1] = new ComWait(30, 1);
    func_020ac358_inline(list, &coms[1]);
    coms[2] = new ComWait(60, 0);
    func_020ac358_inline(list, &coms[2]);
    coms[3] = new ComWait(30, 1);
    func_020ac358_inline(list, &coms[3]);
}

void func_020a9470(void *pen, Unk020a9b4cA *list) {
    Com *coms[4];
    coms[0] = new ComLinear(1, 1, 104, 25);
    func_020ac358_inline(list, &coms[0]);
    coms[1] = new ComLinear(59, 1, 54, 100);
    func_020ac358_inline(list, &coms[1]);
    coms[2] = new ComWait(30, 0);
    func_020ac358_inline(list, &coms[2]);
    coms[3] = new ComWait(30, 1);
    func_020ac358_inline(list, &coms[3]);
}
