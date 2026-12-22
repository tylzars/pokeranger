#include "main/code_020ac3ac.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Com(a), mUnk_08(b), mUnk_0c(c), mUnk_10(d), mUnk_14(e), mUnk_20(f), mUnk_24(g) {}

void func_020ac3ac(void *param_1, Unk020a9b4cA *b) {
    Com *a[31];
    a[0] = new ComWait(60, 2);
    func_020ac358_inline(b, &a[0]);
    a[1] = new ComDebug(0, "HIROINE_HIRO_04");
    func_020ac358_inline(b, &a[1]);
    a[2] = new ComWait(90, 2);
    func_020ac358_inline(b, &a[2]);
    a[3] = new ComDebug(0, "HIROINE_HIRO_05");
    func_020ac358_inline(b, &a[3]);
    a[4] = new ComLinear(10, 2, 140, 140);
    func_020ac358_inline(b, &a[4]);
    a[5] = new ComWait(60, 1);
    func_020ac358_inline(b, &a[5]);
    a[6] = new ComWait(60, 0);
    func_020ac358_inline(b, &a[6]);
    a[7] = new ComArc(300, 0, 128, 76, 10, 1000, 32000);
    func_020ac358_inline(b, &a[7]);
    a[8] = new ComDebug(0, "HIROINE_HIRO_06");
    func_020ac358_inline(b, &a[8]);
    a[9] = new ComWait(60, 0);
    func_020ac358_inline(b, &a[9]);
    a[10] = new ComDebug(0, "HIRONE_HIRO_09");
    func_020ac358_inline(b, &a[10]);
    a[11] = new ComLinear(60, 1, 245, 180);
    func_020ac358_inline(b, &a[11]);
    a[12] = new ComWait(60, 1);
    func_020ac358_inline(b, &a[12]);
    a[13] = new ComWait(30, 0);
    func_020ac358_inline(b, &a[13]);
    a[14] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[14]);
    a[15] = new ComWait(30, 2);
    func_020ac358_inline(b, &a[15]);
    a[16] = new ComDebug(0, "HEROINE_HERO_07");
    func_020ac358_inline(b, &a[16]);
    a[17] = new ComLinear(60, 2, 64, 64);
    func_020ac358_inline(b, &a[17]);
    a[18] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[18]);
    a[19] = new ComLinear(60, 1, 96, 88);
    func_020ac358_inline(b, &a[19]);
    a[20] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[20]);
    a[21] = new ComWait(30, 0);
    func_020ac358_inline(b, &a[21]);
    a[22] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[22]);
    a[23] = new ComWait(30, 2);
    func_020ac358_inline(b, &a[23]);
    a[24] = new ComDebug(0, "HEROINE_HERO_08");
    func_020ac358_inline(b, &a[24]);
    a[25] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[25]);
    a[26] = new ComLinear(40, 1, 128, 32);
    func_020ac358_inline(b, &a[26]);
    a[27] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[27]);
    a[28] = new ComWait(30, 0);
    func_020ac358_inline(b, &a[28]);
    a[29] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[29]);
    a[30] = new ComWait(30, 2);
    func_020ac358_inline(b, &a[30]);
}
