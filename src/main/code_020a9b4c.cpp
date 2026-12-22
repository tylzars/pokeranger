#include "main/code_020a9b4c.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Unk020a9b4cB(a), mUnk_08(b), mUnk_0c(c), mUnk_10(d), mUnk_14(e), mUnk_20(f), mUnk_24(g) {}

void func_020a9b4c(void *param_1, Unk020a9b4cA *b) {
    Unk020a9b4cB *a[64];
    a[0] = new ComLinear(60, 2, 64, 180);
    func_020ac358_inline(b, &a[0]);
    a[1] = new ComDebug(0, data_020ef2a8);
    func_020ac358_inline(b, &a[1]);
    a[2] = new ComWait(10, 2);
    func_020ac358_inline(b, &a[2]);
    a[3] = new ComWait(50, 1);
    func_020ac358_inline(b, &a[3]);
    a[4] = new ComLinear(60, 1, 245, 180);
    func_020ac358_inline(b, &a[4]);
    a[5] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[5]);
    a[6] = new ComWait(30, 0);
    func_020ac358_inline(b, &a[6]);
    a[7] = new ComWait(30, 2);
    func_020ac358_inline(b, &a[7]);
    a[8] = new ComDebug(0, data_020ef2b4);
    func_020ac358_inline(b, &a[8]);
    a[9] = new ComLinear(30, 2, 128, 96);
    func_020ac358_inline(b, &a[9]);
    a[10] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[10]);
    a[11] = new ComLinear(60, 1, 160, 88);
    func_020ac358_inline(b, &a[11]);
    a[12] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[12]);
    a[13] = new ComWait(30, 0);
    func_020ac358_inline(b, &a[13]);
    a[14] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[14]);
    a[15] = new ComLinear(40, 1, 128, 32);
    func_020ac358_inline(b, &a[15]);
    a[16] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[16]);
    a[17] = new ComWait(30, 0);
    func_020ac358_inline(b, &a[17]);
    a[18] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[18]);
    a[19] = new ComWait(30, 2);
    func_020ac358_inline(b, &a[19]);
    a[20] = new ComDebug(0, data_020ef2c0);
    func_020ac358_inline(b, &a[20]);
    a[21] = new ComLinear(30, 2, 64, 96);
    func_020ac358_inline(b, &a[21]);
    a[22] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[22]);
    a[23] = new ComWait(10, 0);
    func_020ac358_inline(b, &a[23]);
    a[24] = new ComDebug(0, data_020ef2cc);
    func_020ac358_inline(b, &a[24]);
    a[25] = new ComWait(50, 0);
    func_020ac358_inline(b, &a[25]);
    a[26] = new ComDebug(0, data_020ef2d8);
    func_020ac358_inline(b, &a[26]);
    a[27] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[27]);
    a[28] = new ComWait(90, 2);
    func_020ac358_inline(b, &a[28]);
    a[29] = new ComDebug(0, data_020ef2e4);
    func_020ac358_inline(b, &a[29]);
    a[30] = new ComLinear(30, 1, 32, 96);
    func_020ac358_inline(b, &a[30]);
    a[31] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[31]);
    a[32] = new ComArc(100, 0, 96, 96, 20, -200, 10000);
    func_020ac358_inline(b, &a[32]);
    a[33] = new ComDebug(0, data_020ef2f0);
    func_020ac358_inline(b, &a[33]);
    a[34] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[34]);
    a[35] = new ComWait(120, 2);
    func_020ac358_inline(b, &a[35]);
    a[36] = new ComDebug(0, data_020ef2fc);
    func_020ac358_inline(b, &a[36]);
    a[37] = new ComLinear(30, 2, 28, 96);
    func_020ac358_inline(b, &a[37]);
    a[38] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[38]);
    a[39] = new ComWait(60, 0);
    func_020ac358_inline(b, &a[39]);
    a[40] = new ComDebug(0, data_020ef308);
    func_020ac358_inline(b, &a[40]);
    a[41] = new ComLinear(90, 0, 60, 96);
    func_020ac358_inline(b, &a[41]);
    a[42] = new ComWait(30, 2);
    func_020ac358_inline(b, &a[42]);
    a[43] = new ComDebug(0, data_020ef314);
    func_020ac358_inline(b, &a[43]);
    a[44] = new ComLinear(30, 2, 192, 96);
    func_020ac358_inline(b, &a[44]);
    a[45] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[45]);
    a[46] = new ComWait(60, 0);
    func_020ac358_inline(b, &a[46]);
    a[47] = new ComDebug(0, data_020ef320);
    func_020ac358_inline(b, &a[47]);
    a[48] = new ComWait(180, 0);
    func_020ac358_inline(b, &a[48]);
    a[49] = new ComDebug(0, data_020ef32c);
    func_020ac358_inline(b, &a[49]);
    a[50] = new ComWait(40, 0);
    func_020ac358_inline(b, &a[50]);
    a[51] = new ComLinear(2, 0, 172, 76);
    func_020ac358_inline(b, &a[51]);
    a[52] = new ComLinear(2, 1, 172, 76);
    func_020ac358_inline(b, &a[52]);
    a[53] = new ComWait(20, 1);
    func_020ac358_inline(b, &a[53]);
    a[54] = new ComLinear(30, 1, 192, 96);
    func_020ac358_inline(b, &a[54]);
    a[55] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[55]);
    a[56] = new ComWait(60, 0);
    func_020ac358_inline(b, &a[56]);
    a[57] = new ComLinear(2, 0, 172, 96);
    func_020ac358_inline(b, &a[57]);
    a[58] = new ComLinear(2, 1, 172, 96);
    func_020ac358_inline(b, &a[58]);
    a[59] = new ComWait(30, 1);
    func_020ac358_inline(b, &a[59]);
    a[60] = new ComWait(240, 2);
    func_020ac358_inline(b, &a[60]);
    a[61] = new ComDebug(0, data_020ef338);
    func_020ac358_inline(b, &a[61]);
    a[62] = new ComWait(60, 2);
    func_020ac358_inline(b, &a[62]);
    a[63] = new ComDebug(0, data_020ef344);
    func_020ac358_inline(b, &a[63]);
}
