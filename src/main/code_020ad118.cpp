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
    __clear(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[0];
    } else {
        func_020af244(b, &s.mUnk_08[0], *(Unk020a9b4cG *) __clear(&f[0], 1));
    }
    s.mUnk_08[1] = new ComDebug(0, data_020ef404);
    __clear(&e[1], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[1];
    } else {
        func_020af244(b, &s.mUnk_08[1], *(Unk020a9b4cG *) __clear(&f[1], 1));
    }
    s.mUnk_08[2] = new ComLinear(60, 2, 40, 112);
    __clear(&e[2], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[2];
    } else {
        func_020af244(b, &s.mUnk_08[2], *(Unk020a9b4cG *) __clear(&f[2], 1));
    }
    s.mUnk_08[3] = new ComWait(60, 1);
    __clear(&e[3], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[3];
    } else {
        func_020af244(b, &s.mUnk_08[3], *(Unk020a9b4cG *) __clear(&f[3], 1));
    }
    s.mUnk_08[4] = new ComWait(30, 0);
    __clear(&e[4], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[4];
    } else {
        func_020af244(b, &s.mUnk_08[4], *(Unk020a9b4cG *) __clear(&f[4], 1));
    }
    s.mUnk_08[5] = new ComWait(30, 1);
    __clear(&e[5], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[5];
    } else {
        func_020af244(b, &s.mUnk_08[5], *(Unk020a9b4cG *) __clear(&f[5], 1));
    }
    s.mUnk_08[6] = new ComWait(30, 0);
    __clear(&e[6], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[6];
    } else {
        func_020af244(b, &s.mUnk_08[6], *(Unk020a9b4cG *) __clear(&f[6], 1));
    }
    s.mUnk_08[7] = new ComWait(60, 1);
    __clear(&e[7], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[7];
    } else {
        func_020af244(b, &s.mUnk_08[7], *(Unk020a9b4cG *) __clear(&f[7], 1));
    }
    s.mUnk_08[8] = new ComWait(30, 0);
    __clear(&e[8], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[8];
    } else {
        func_020af244(b, &s.mUnk_08[8], *(Unk020a9b4cG *) __clear(&f[8], 1));
    }
    s.mUnk_08[9] = new ComDebug(0, data_020ef410);
    __clear(&e[9], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[9];
    } else {
        func_020af244(b, &s.mUnk_08[9], *(Unk020a9b4cG *) __clear(&f[9], 1));
    }
    s.mUnk_08[10] = new ComLinear(20, 0, 64, 64);
    __clear(&e[10], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[10];
    } else {
        func_020af244(b, &s.mUnk_08[10], *(Unk020a9b4cG *) __clear(&f[10], 1));
    }
    s.mUnk_08[11] = new ComArc(60, 0, 128, 96, 0, 0, 2000);
    __clear(&e[11], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[11];
    } else {
        func_020af244(b, &s.mUnk_08[11], *(Unk020a9b4cG *) __clear(&f[11], 1));
    }
    s.mUnk_08[12] = new ComDebug(0, data_020ef41c);
    __clear(&e[12], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[12];
    } else {
        func_020af244(b, &s.mUnk_08[12], *(Unk020a9b4cG *) __clear(&f[12], 1));
    }
    s.mUnk_08[13] = new ComArc(64, 0, 128, 96, 0, 0, 2500);
    __clear(&e[13], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[13];
    } else {
        func_020af244(b, &s.mUnk_08[13], *(Unk020a9b4cG *) __clear(&f[13], 1));
    }
    s.mUnk_08[14] = new ComDebug(0, data_020ef428);
    __clear(&e[14], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[14];
    } else {
        func_020af244(b, &s.mUnk_08[14], *(Unk020a9b4cG *) __clear(&f[14], 1));
    }
    s.mUnk_08[15] = new ComArc(116, 0, 128, 96, 10, 1000, 9500);
    __clear(&e[15], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[15];
    } else {
        func_020af244(b, &s.mUnk_08[15], *(Unk020a9b4cG *) __clear(&f[15], 1));
    }
    s.mUnk_08[16] = new ComDebug(0, data_020ef434);
    __clear(&e[16], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[16];
    } else {
        func_020af244(b, &s.mUnk_08[16], *(Unk020a9b4cG *) __clear(&f[16], 1));
    }
    s.mUnk_08[17] = new ComArc(10, 0, 128, 96, 0, 0, 100);
    __clear(&e[17], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[17];
    } else {
        func_020af244(b, &s.mUnk_08[17], *(Unk020a9b4cG *) __clear(&f[17], 1));
    }
    s.mUnk_08[18] = new ComWait(120, 0);
    __clear(&e[18], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[18];
    } else {
        func_020af244(b, &s.mUnk_08[18], *(Unk020a9b4cG *) __clear(&f[18], 1));
    }
    s.mUnk_08[19] = new ComWait(30, 1);
    __clear(&e[19], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[19];
    } else {
        func_020af244(b, &s.mUnk_08[19], *(Unk020a9b4cG *) __clear(&f[19], 1));
    }
    s.mUnk_08[20] = new ComWait(180, 2);
    __clear(&e[20], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[20];
    } else {
        func_020af244(b, &s.mUnk_08[20], *(Unk020a9b4cG *) __clear(&f[20], 1));
    }
    s.mUnk_08[21] = new ComDebug(0, data_020ef440);
    __clear(&e[21], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[21];
    } else {
        func_020af244(b, &s.mUnk_08[21], *(Unk020a9b4cG *) __clear(&f[21], 1));
    }
    s.mUnk_08[22] = new ComLinear(30, 2, 64, 96);
    __clear(&e[22], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[22];
    } else {
        func_020af244(b, &s.mUnk_08[22], *(Unk020a9b4cG *) __clear(&f[22], 1));
    }
    s.mUnk_08[23] = new ComWait(60, 1);
    __clear(&e[23], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[23];
    } else {
        func_020af244(b, &s.mUnk_08[23], *(Unk020a9b4cG *) __clear(&f[23], 1));
    }
    s.mUnk_08[24] = new ComWait(30, 0);
    __clear(&e[24], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[24];
    } else {
        func_020af244(b, &s.mUnk_08[24], *(Unk020a9b4cG *) __clear(&f[24], 1));
    }
    s.mUnk_08[25] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    __clear(&e[25], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[25];
    } else {
        func_020af244(b, &s.mUnk_08[25], *(Unk020a9b4cG *) __clear(&f[25], 1));
    }
    s.mUnk_08[26] = new ComDebug(0, data_020ef44c);
    __clear(&e[26], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[26];
    } else {
        func_020af244(b, &s.mUnk_08[26], *(Unk020a9b4cG *) __clear(&f[26], 1));
    }
    s.mUnk_08[27] = new ComWait(60, 0);
    __clear(&e[27], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[27];
    } else {
        func_020af244(b, &s.mUnk_08[27], *(Unk020a9b4cG *) __clear(&f[27], 1));
    }
    s.mUnk_08[28] = new ComLinear(60, 1, 128, 64);
    __clear(&e[28], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[28];
    } else {
        func_020af244(b, &s.mUnk_08[28], *(Unk020a9b4cG *) __clear(&f[28], 1));
    }
    s.mUnk_08[29] = new ComArc(60, 0, 64, 64, 0, 0, 1024);
    __clear(&e[29], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[29];
    } else {
        func_020af244(b, &s.mUnk_08[29], *(Unk020a9b4cG *) __clear(&f[29], 1));
    }
    s.mUnk_08[30] = new ComWait(60, 0);
    __clear(&e[30], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[30];
    } else {
        func_020af244(b, &s.mUnk_08[30], *(Unk020a9b4cG *) __clear(&f[30], 1));
    }
    s.mUnk_08[31] = new ComWait(30, 2);
    __clear(&e[31], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[31];
    } else {
        func_020af244(b, &s.mUnk_08[31], *(Unk020a9b4cG *) __clear(&f[31], 1));
    }
    s.mUnk_08[32] = new ComDebug(0, data_020ef458);
    __clear(&e[32], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[32];
    } else {
        func_020af244(b, &s.mUnk_08[32], *(Unk020a9b4cG *) __clear(&f[32], 1));
    }
    s.mUnk_08[33] = new ComWait(30, 2);
    __clear(&e[33], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[33];
    } else {
        func_020af244(b, &s.mUnk_08[33], *(Unk020a9b4cG *) __clear(&f[33], 1));
    }
    s.mUnk_08[34] = new ComLinear(30, 1, 128, 160);
    __clear(&e[34], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[34];
    } else {
        func_020af244(b, &s.mUnk_08[34], *(Unk020a9b4cG *) __clear(&f[34], 1));
    }
    s.mUnk_08[35] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    __clear(&e[35], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[35];
    } else {
        func_020af244(b, &s.mUnk_08[35], *(Unk020a9b4cG *) __clear(&f[35], 1));
    }
    s.mUnk_08[36] = new ComWait(20, 0);
    __clear(&e[36], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[36];
    } else {
        func_020af244(b, &s.mUnk_08[36], *(Unk020a9b4cG *) __clear(&f[36], 1));
    }
    s.mUnk_08[37] = new ComWait(10, 1);
    __clear(&e[37], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[37];
    } else {
        func_020af244(b, &s.mUnk_08[37], *(Unk020a9b4cG *) __clear(&f[37], 1));
    }
    s.mUnk_08[38] = new ComDebug(0, data_020ef464);
    __clear(&e[38], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[38];
    } else {
        func_020af244(b, &s.mUnk_08[38], *(Unk020a9b4cG *) __clear(&f[38], 1));
    }
    s.mUnk_08[39] = new ComWait(30, 1);
    __clear(&e[39], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[39];
    } else {
        func_020af244(b, &s.mUnk_08[39], *(Unk020a9b4cG *) __clear(&f[39], 1));
    }
    s.mUnk_08[40] = new ComLinear(30, 1, 192, 96);
    __clear(&e[40], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[40];
    } else {
        func_020af244(b, &s.mUnk_08[40], *(Unk020a9b4cG *) __clear(&f[40], 1));
    }
    s.mUnk_08[41] = new ComArc(60, 0, 128, 96, 0, 0, 1024);
    __clear(&e[41], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[41];
    } else {
        func_020af244(b, &s.mUnk_08[41], *(Unk020a9b4cG *) __clear(&f[41], 1));
    }
    s.mUnk_08[42] = new ComWait(30, 0);
    __clear(&e[42], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[42];
    } else {
        func_020af244(b, &s.mUnk_08[42], *(Unk020a9b4cG *) __clear(&f[42], 1));
    }
    s.mUnk_08[43] = new ComWait(30, 2);
    __clear(&e[43], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[43];
    } else {
        func_020af244(b, &s.mUnk_08[43], *(Unk020a9b4cG *) __clear(&f[43], 1));
    }
    s.mUnk_08[44] = new ComDebug(0, data_020ef470);
    __clear(&e[44], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[44];
    } else {
        func_020af244(b, &s.mUnk_08[44], *(Unk020a9b4cG *) __clear(&f[44], 1));
    }
    s.mUnk_08[45] = new ComLinear(60, 2, 64, 120);
    __clear(&e[45], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[45];
    } else {
        func_020af244(b, &s.mUnk_08[45], *(Unk020a9b4cG *) __clear(&f[45], 1));
    }
    s.mUnk_08[46] = new ComWait(30, 1);
    __clear(&e[46], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[46];
    } else {
        func_020af244(b, &s.mUnk_08[46], *(Unk020a9b4cG *) __clear(&f[46], 1));
    }
    s.mUnk_08[47] = new ComLinear(15, 0, 64, 96);
    __clear(&e[47], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[47];
    } else {
        func_020af244(b, &s.mUnk_08[47], *(Unk020a9b4cG *) __clear(&f[47], 1));
    }
    s.mUnk_08[48] = new ComArc(225, 0, 128, 96, 10, 1000, 26800);
    __clear(&e[48], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[48];
    } else {
        func_020af244(b, &s.mUnk_08[48], *(Unk020a9b4cG *) __clear(&f[48], 1));
    }
    s.mUnk_08[49] = new ComDebug(0, data_020ef47c);
    __clear(&e[49], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[49];
    } else {
        func_020af244(b, &s.mUnk_08[49], *(Unk020a9b4cG *) __clear(&f[49], 1));
    }
    s.mUnk_08[50] = new ComWait(60, 0);
    __clear(&e[50], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[50];
    } else {
        func_020af244(b, &s.mUnk_08[50], *(Unk020a9b4cG *) __clear(&f[50], 1));
    }
    s.mUnk_08[51] = new ComWait(60, 1);
    __clear(&e[51], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[51];
    } else {
        func_020af244(b, &s.mUnk_08[51], *(Unk020a9b4cG *) __clear(&f[51], 1));
    }
    s.mUnk_08[52] = new ComWait(90, 2);
    __clear(&e[52], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[52];
    } else {
        func_020af244(b, &s.mUnk_08[52], *(Unk020a9b4cG *) __clear(&f[52], 1));
    }
    s.mUnk_08[53] = new ComDebug(0, data_020ef488);
    __clear(&e[53], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = s.mUnk_08[53];
    } else {
        func_020af244(b, &s.mUnk_08[53], *(Unk020a9b4cG *) __clear(&f[53], 1));
    }
}
