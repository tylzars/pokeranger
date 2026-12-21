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
    u8 e[54];
    u8 f[54];
    Unk020ad118A s;
    s.mUnk_08[0] = new ComWait(60, 2);
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[0];
    } else {
        func_020af244(b, &s.mUnk_08[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    s.mUnk_08[1] = new ComDebug(0, data_020ef404);
    func_020d93b4(&e[1], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[1];
    } else {
        func_020af244(b, &s.mUnk_08[1], *(Unk020a9b4cG *) func_020d93b4(&f[1], 1));
    }
    s.mUnk_08[2] = new ComLinear(60, 2, 40, 112);
    func_020d93b4(&e[2], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[2];
    } else {
        func_020af244(b, &s.mUnk_08[2], *(Unk020a9b4cG *) func_020d93b4(&f[2], 1));
    }
    s.mUnk_08[3] = new ComWait(60, 1);
    func_020d93b4(&e[3], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[3];
    } else {
        func_020af244(b, &s.mUnk_08[3], *(Unk020a9b4cG *) func_020d93b4(&f[3], 1));
    }
    s.mUnk_08[4] = new ComWait(30, 0);
    func_020d93b4(&e[4], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[4];
    } else {
        func_020af244(b, &s.mUnk_08[4], *(Unk020a9b4cG *) func_020d93b4(&f[4], 1));
    }
    s.mUnk_08[5] = new ComWait(30, 1);
    func_020d93b4(&e[5], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[5];
    } else {
        func_020af244(b, &s.mUnk_08[5], *(Unk020a9b4cG *) func_020d93b4(&f[5], 1));
    }
    s.mUnk_08[6] = new ComWait(30, 0);
    func_020d93b4(&e[6], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[6];
    } else {
        func_020af244(b, &s.mUnk_08[6], *(Unk020a9b4cG *) func_020d93b4(&f[6], 1));
    }
    s.mUnk_08[7] = new ComWait(60, 1);
    func_020d93b4(&e[7], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[7];
    } else {
        func_020af244(b, &s.mUnk_08[7], *(Unk020a9b4cG *) func_020d93b4(&f[7], 1));
    }
    s.mUnk_08[8] = new ComWait(30, 0);
    func_020d93b4(&e[8], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[8];
    } else {
        func_020af244(b, &s.mUnk_08[8], *(Unk020a9b4cG *) func_020d93b4(&f[8], 1));
    }
    s.mUnk_08[9] = new ComDebug(0, data_020ef410);
    func_020d93b4(&e[9], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[9];
    } else {
        func_020af244(b, &s.mUnk_08[9], *(Unk020a9b4cG *) func_020d93b4(&f[9], 1));
    }
    s.mUnk_08[10] = new ComLinear(20, 0, 64, 64);
    func_020d93b4(&e[10], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[10];
    } else {
        func_020af244(b, &s.mUnk_08[10], *(Unk020a9b4cG *) func_020d93b4(&f[10], 1));
    }
    s.mUnk_08[11] = new ComArc(60, 0, 128, 96, 0, 0, 2000);
    func_020d93b4(&e[11], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[11];
    } else {
        func_020af244(b, &s.mUnk_08[11], *(Unk020a9b4cG *) func_020d93b4(&f[11], 1));
    }
    s.mUnk_08[12] = new ComDebug(0, data_020ef41c);
    func_020d93b4(&e[12], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[12];
    } else {
        func_020af244(b, &s.mUnk_08[12], *(Unk020a9b4cG *) func_020d93b4(&f[12], 1));
    }
    s.mUnk_08[13] = new ComArc(64, 0, 128, 96, 0, 0, 2500);
    func_020d93b4(&e[13], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[13];
    } else {
        func_020af244(b, &s.mUnk_08[13], *(Unk020a9b4cG *) func_020d93b4(&f[13], 1));
    }
    s.mUnk_08[14] = new ComDebug(0, data_020ef428);
    func_020d93b4(&e[14], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[14];
    } else {
        func_020af244(b, &s.mUnk_08[14], *(Unk020a9b4cG *) func_020d93b4(&f[14], 1));
    }
    s.mUnk_08[15] = new ComArc(116, 0, 128, 96, 10, 1000, 9500);
    func_020d93b4(&e[15], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[15];
    } else {
        func_020af244(b, &s.mUnk_08[15], *(Unk020a9b4cG *) func_020d93b4(&f[15], 1));
    }
    s.mUnk_08[16] = new ComDebug(0, data_020ef434);
    func_020d93b4(&e[16], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[16];
    } else {
        func_020af244(b, &s.mUnk_08[16], *(Unk020a9b4cG *) func_020d93b4(&f[16], 1));
    }
    s.mUnk_08[17] = new ComArc(10, 0, 128, 96, 0, 0, 100);
    func_020d93b4(&e[17], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[17];
    } else {
        func_020af244(b, &s.mUnk_08[17], *(Unk020a9b4cG *) func_020d93b4(&f[17], 1));
    }
    s.mUnk_08[18] = new ComWait(120, 0);
    func_020d93b4(&e[18], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[18];
    } else {
        func_020af244(b, &s.mUnk_08[18], *(Unk020a9b4cG *) func_020d93b4(&f[18], 1));
    }
    s.mUnk_08[19] = new ComWait(30, 1);
    func_020d93b4(&e[19], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[19];
    } else {
        func_020af244(b, &s.mUnk_08[19], *(Unk020a9b4cG *) func_020d93b4(&f[19], 1));
    }
    s.mUnk_08[20] = new ComWait(180, 2);
    func_020d93b4(&e[20], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[20];
    } else {
        func_020af244(b, &s.mUnk_08[20], *(Unk020a9b4cG *) func_020d93b4(&f[20], 1));
    }
    s.mUnk_08[21] = new ComDebug(0, data_020ef440);
    func_020d93b4(&e[21], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[21];
    } else {
        func_020af244(b, &s.mUnk_08[21], *(Unk020a9b4cG *) func_020d93b4(&f[21], 1));
    }
    s.mUnk_08[22] = new ComLinear(30, 2, 64, 96);
    func_020d93b4(&e[22], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[22];
    } else {
        func_020af244(b, &s.mUnk_08[22], *(Unk020a9b4cG *) func_020d93b4(&f[22], 1));
    }
    s.mUnk_08[23] = new ComWait(60, 1);
    func_020d93b4(&e[23], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[23];
    } else {
        func_020af244(b, &s.mUnk_08[23], *(Unk020a9b4cG *) func_020d93b4(&f[23], 1));
    }
    s.mUnk_08[24] = new ComWait(30, 0);
    func_020d93b4(&e[24], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[24];
    } else {
        func_020af244(b, &s.mUnk_08[24], *(Unk020a9b4cG *) func_020d93b4(&f[24], 1));
    }
    s.mUnk_08[25] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    func_020d93b4(&e[25], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[25];
    } else {
        func_020af244(b, &s.mUnk_08[25], *(Unk020a9b4cG *) func_020d93b4(&f[25], 1));
    }
    s.mUnk_08[26] = new ComDebug(0, data_020ef44c);
    func_020d93b4(&e[26], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[26];
    } else {
        func_020af244(b, &s.mUnk_08[26], *(Unk020a9b4cG *) func_020d93b4(&f[26], 1));
    }
    s.mUnk_08[27] = new ComWait(60, 0);
    func_020d93b4(&e[27], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[27];
    } else {
        func_020af244(b, &s.mUnk_08[27], *(Unk020a9b4cG *) func_020d93b4(&f[27], 1));
    }
    s.mUnk_08[28] = new ComLinear(60, 1, 128, 64);
    func_020d93b4(&e[28], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[28];
    } else {
        func_020af244(b, &s.mUnk_08[28], *(Unk020a9b4cG *) func_020d93b4(&f[28], 1));
    }
    s.mUnk_08[29] = new ComArc(60, 0, 64, 64, 0, 0, 1024);
    func_020d93b4(&e[29], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[29];
    } else {
        func_020af244(b, &s.mUnk_08[29], *(Unk020a9b4cG *) func_020d93b4(&f[29], 1));
    }
    s.mUnk_08[30] = new ComWait(60, 0);
    func_020d93b4(&e[30], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[30];
    } else {
        func_020af244(b, &s.mUnk_08[30], *(Unk020a9b4cG *) func_020d93b4(&f[30], 1));
    }
    s.mUnk_08[31] = new ComWait(30, 2);
    func_020d93b4(&e[31], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[31];
    } else {
        func_020af244(b, &s.mUnk_08[31], *(Unk020a9b4cG *) func_020d93b4(&f[31], 1));
    }
    s.mUnk_08[32] = new ComDebug(0, data_020ef458);
    func_020d93b4(&e[32], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[32];
    } else {
        func_020af244(b, &s.mUnk_08[32], *(Unk020a9b4cG *) func_020d93b4(&f[32], 1));
    }
    s.mUnk_08[33] = new ComWait(30, 2);
    func_020d93b4(&e[33], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[33];
    } else {
        func_020af244(b, &s.mUnk_08[33], *(Unk020a9b4cG *) func_020d93b4(&f[33], 1));
    }
    s.mUnk_08[34] = new ComLinear(30, 1, 128, 160);
    func_020d93b4(&e[34], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[34];
    } else {
        func_020af244(b, &s.mUnk_08[34], *(Unk020a9b4cG *) func_020d93b4(&f[34], 1));
    }
    s.mUnk_08[35] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    func_020d93b4(&e[35], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[35];
    } else {
        func_020af244(b, &s.mUnk_08[35], *(Unk020a9b4cG *) func_020d93b4(&f[35], 1));
    }
    s.mUnk_08[36] = new ComWait(20, 0);
    func_020d93b4(&e[36], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[36];
    } else {
        func_020af244(b, &s.mUnk_08[36], *(Unk020a9b4cG *) func_020d93b4(&f[36], 1));
    }
    s.mUnk_08[37] = new ComWait(10, 1);
    func_020d93b4(&e[37], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[37];
    } else {
        func_020af244(b, &s.mUnk_08[37], *(Unk020a9b4cG *) func_020d93b4(&f[37], 1));
    }
    s.mUnk_08[38] = new ComDebug(0, data_020ef464);
    func_020d93b4(&e[38], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[38];
    } else {
        func_020af244(b, &s.mUnk_08[38], *(Unk020a9b4cG *) func_020d93b4(&f[38], 1));
    }
    s.mUnk_08[39] = new ComWait(30, 1);
    func_020d93b4(&e[39], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[39];
    } else {
        func_020af244(b, &s.mUnk_08[39], *(Unk020a9b4cG *) func_020d93b4(&f[39], 1));
    }
    s.mUnk_08[40] = new ComLinear(30, 1, 192, 96);
    func_020d93b4(&e[40], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[40];
    } else {
        func_020af244(b, &s.mUnk_08[40], *(Unk020a9b4cG *) func_020d93b4(&f[40], 1));
    }
    s.mUnk_08[41] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    func_020d93b4(&e[41], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[41];
    } else {
        func_020af244(b, &s.mUnk_08[41], *(Unk020a9b4cG *) func_020d93b4(&f[41], 1));
    }
    s.mUnk_08[42] = new ComWait(30, 0);
    func_020d93b4(&e[42], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[42];
    } else {
        func_020af244(b, &s.mUnk_08[42], *(Unk020a9b4cG *) func_020d93b4(&f[42], 1));
    }
    s.mUnk_08[43] = new ComWait(30, 2);
    func_020d93b4(&e[43], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[43];
    } else {
        func_020af244(b, &s.mUnk_08[43], *(Unk020a9b4cG *) func_020d93b4(&f[43], 1));
    }
    s.mUnk_08[44] = new ComDebug(0, data_020ef470);
    func_020d93b4(&e[44], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[44];
    } else {
        func_020af244(b, &s.mUnk_08[44], *(Unk020a9b4cG *) func_020d93b4(&f[44], 1));
    }
    s.mUnk_08[45] = new ComLinear(60, 2, 64, 120);
    func_020d93b4(&e[45], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[45];
    } else {
        func_020af244(b, &s.mUnk_08[45], *(Unk020a9b4cG *) func_020d93b4(&f[45], 1));
    }
    s.mUnk_08[46] = new ComWait(30, 1);
    func_020d93b4(&e[46], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[46];
    } else {
        func_020af244(b, &s.mUnk_08[46], *(Unk020a9b4cG *) func_020d93b4(&f[46], 1));
    }
    s.mUnk_08[47] = new ComLinear(15, 0, 64, 96);
    func_020d93b4(&e[47], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[47];
    } else {
        func_020af244(b, &s.mUnk_08[47], *(Unk020a9b4cG *) func_020d93b4(&f[47], 1));
    }
    s.mUnk_08[48] = new ComArc(225, 0, 128, 96, 10, 1000, 26800);
    func_020d93b4(&e[48], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[48];
    } else {
        func_020af244(b, &s.mUnk_08[48], *(Unk020a9b4cG *) func_020d93b4(&f[48], 1));
    }
    s.mUnk_08[49] = new ComDebug(0, data_020ef47c);
    func_020d93b4(&e[49], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[49];
    } else {
        func_020af244(b, &s.mUnk_08[49], *(Unk020a9b4cG *) func_020d93b4(&f[49], 1));
    }
    s.mUnk_08[50] = new ComWait(60, 0);
    func_020d93b4(&e[50], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[50];
    } else {
        func_020af244(b, &s.mUnk_08[50], *(Unk020a9b4cG *) func_020d93b4(&f[50], 1));
    }
    s.mUnk_08[51] = new ComWait(60, 1);
    func_020d93b4(&e[51], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[51];
    } else {
        func_020af244(b, &s.mUnk_08[51], *(Unk020a9b4cG *) func_020d93b4(&f[51], 1));
    }
    s.mUnk_08[52] = new ComWait(90, 2);
    func_020d93b4(&e[52], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[52];
    } else {
        func_020af244(b, &s.mUnk_08[52], *(Unk020a9b4cG *) func_020d93b4(&f[52], 1));
    }
    s.mUnk_08[53] = new ComDebug(0, data_020ef488);
    func_020d93b4(&e[53], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[53];
    } else {
        func_020af244(b, &s.mUnk_08[53], *(Unk020a9b4cG *) func_020d93b4(&f[53], 1));
    }
}
