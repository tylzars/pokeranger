#include "main/code_020ad118.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020621c0.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Unk020a9b4cB(a), mUnk_08(b), mUnk_0c(c), mUnk_10(d), mUnk_14(e), mUnk_20(f), mUnk_24(g) {}

void func_020ad118(void *param_1, Unk020a9b4cA *b) {
    Unk020ad118A s;
    s.mUnk_08[0] = new ComWait(60, 2);
    func_020ac358_inline(b, &s.mUnk_08[0]);
    s.mUnk_08[1] = new ComDebug(0, data_020ef404);
    func_020ac358_inline(b, &s.mUnk_08[1]);
    s.mUnk_08[2] = new ComLinear(60, 2, 40, 112);
    func_020ac358_inline(b, &s.mUnk_08[2]);
    s.mUnk_08[3] = new ComWait(60, 1);
    func_020ac358_inline(b, &s.mUnk_08[3]);
    s.mUnk_08[4] = new ComWait(30, 0);
    func_020ac358_inline(b, &s.mUnk_08[4]);
    s.mUnk_08[5] = new ComWait(30, 1);
    func_020ac358_inline(b, &s.mUnk_08[5]);
    s.mUnk_08[6] = new ComWait(30, 0);
    func_020ac358_inline(b, &s.mUnk_08[6]);
    s.mUnk_08[7] = new ComWait(60, 1);
    func_020ac358_inline(b, &s.mUnk_08[7]);
    s.mUnk_08[8] = new ComWait(30, 0);
    func_020ac358_inline(b, &s.mUnk_08[8]);
    s.mUnk_08[9] = new ComDebug(0, data_020ef410);
    func_020ac358_inline(b, &s.mUnk_08[9]);
    s.mUnk_08[10] = new ComLinear(20, 0, 64, 64);
    func_020ac358_inline(b, &s.mUnk_08[10]);
    s.mUnk_08[11] = new ComArc(60, 0, 128, 96, 0, 0, 2000);
    func_020ac358_inline(b, &s.mUnk_08[11]);
    s.mUnk_08[12] = new ComDebug(0, data_020ef41c);
    func_020ac358_inline(b, &s.mUnk_08[12]);
    s.mUnk_08[13] = new ComArc(64, 0, 128, 96, 0, 0, 2500);
    func_020ac358_inline(b, &s.mUnk_08[13]);
    s.mUnk_08[14] = new ComDebug(0, data_020ef428);
    func_020ac358_inline(b, &s.mUnk_08[14]);
    s.mUnk_08[15] = new ComArc(116, 0, 128, 96, 10, 1000, 9500);
    func_020ac358_inline(b, &s.mUnk_08[15]);
    s.mUnk_08[16] = new ComDebug(0, data_020ef434);
    func_020ac358_inline(b, &s.mUnk_08[16]);
    s.mUnk_08[17] = new ComArc(10, 0, 128, 96, 0, 0, 100);
    func_020ac358_inline(b, &s.mUnk_08[17]);
    s.mUnk_08[18] = new ComWait(120, 0);
    func_020ac358_inline(b, &s.mUnk_08[18]);
    s.mUnk_08[19] = new ComWait(30, 1);
    func_020ac358_inline(b, &s.mUnk_08[19]);
    s.mUnk_08[20] = new ComWait(180, 2);
    func_020ac358_inline(b, &s.mUnk_08[20]);
    s.mUnk_08[21] = new ComDebug(0, data_020ef440);
    func_020ac358_inline(b, &s.mUnk_08[21]);
    s.mUnk_08[22] = new ComLinear(30, 2, 64, 96);
    func_020ac358_inline(b, &s.mUnk_08[22]);
    s.mUnk_08[23] = new ComWait(60, 1);
    func_020ac358_inline(b, &s.mUnk_08[23]);
    s.mUnk_08[24] = new ComWait(30, 0);
    func_020ac358_inline(b, &s.mUnk_08[24]);
    s.mUnk_08[25] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    func_020ac358_inline(b, &s.mUnk_08[25]);
    s.mUnk_08[26] = new ComDebug(0, data_020ef44c);
    func_020ac358_inline(b, &s.mUnk_08[26]);
    s.mUnk_08[27] = new ComWait(60, 0);
    func_020ac358_inline(b, &s.mUnk_08[27]);
    s.mUnk_08[28] = new ComLinear(60, 1, 128, 64);
    func_020ac358_inline(b, &s.mUnk_08[28]);
    s.mUnk_08[29] = new ComArc(60, 0, 64, 64, 0, 0, 1024);
    func_020ac358_inline(b, &s.mUnk_08[29]);
    s.mUnk_08[30] = new ComWait(60, 0);
    func_020ac358_inline(b, &s.mUnk_08[30]);
    s.mUnk_08[31] = new ComWait(30, 2);
    func_020ac358_inline(b, &s.mUnk_08[31]);
    s.mUnk_08[32] = new ComDebug(0, data_020ef458);
    func_020ac358_inline(b, &s.mUnk_08[32]);
    s.mUnk_08[33] = new ComWait(30, 2);
    func_020ac358_inline(b, &s.mUnk_08[33]);
    s.mUnk_08[34] = new ComLinear(30, 1, 128, 160);
    func_020ac358_inline(b, &s.mUnk_08[34]);
    s.mUnk_08[35] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    func_020ac358_inline(b, &s.mUnk_08[35]);
    s.mUnk_08[36] = new ComWait(20, 0);
    func_020ac358_inline(b, &s.mUnk_08[36]);
    s.mUnk_08[37] = new ComWait(10, 1);
    func_020ac358_inline(b, &s.mUnk_08[37]);
    s.mUnk_08[38] = new ComDebug(0, data_020ef464);
    func_020ac358_inline(b, &s.mUnk_08[38]);
    s.mUnk_08[39] = new ComWait(30, 1);
    func_020ac358_inline(b, &s.mUnk_08[39]);
    s.mUnk_08[40] = new ComLinear(30, 1, 192, 96);
    func_020ac358_inline(b, &s.mUnk_08[40]);
    s.mUnk_08[41] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    func_020ac358_inline(b, &s.mUnk_08[41]);
    s.mUnk_08[42] = new ComWait(30, 0);
    func_020ac358_inline(b, &s.mUnk_08[42]);
    s.mUnk_08[43] = new ComWait(30, 2);
    func_020ac358_inline(b, &s.mUnk_08[43]);
    s.mUnk_08[44] = new ComDebug(0, data_020ef470);
    func_020ac358_inline(b, &s.mUnk_08[44]);
    s.mUnk_08[45] = new ComLinear(60, 2, 64, 120);
    func_020ac358_inline(b, &s.mUnk_08[45]);
    s.mUnk_08[46] = new ComWait(30, 1);
    func_020ac358_inline(b, &s.mUnk_08[46]);
    s.mUnk_08[47] = new ComLinear(15, 0, 64, 96);
    func_020ac358_inline(b, &s.mUnk_08[47]);
    s.mUnk_08[48] = new ComArc(225, 0, 128, 96, 10, 1000, 26800);
    func_020ac358_inline(b, &s.mUnk_08[48]);
    s.mUnk_08[49] = new ComDebug(0, data_020ef47c);
    func_020ac358_inline(b, &s.mUnk_08[49]);
    s.mUnk_08[50] = new ComWait(60, 0);
    func_020ac358_inline(b, &s.mUnk_08[50]);
    s.mUnk_08[51] = new ComWait(60, 1);
    func_020ac358_inline(b, &s.mUnk_08[51]);
    s.mUnk_08[52] = new ComWait(90, 2);
    func_020ac358_inline(b, &s.mUnk_08[52]);
    s.mUnk_08[53] = new ComDebug(0, data_020ef488);
    func_020ac358_inline(b, &s.mUnk_08[53]);
}
