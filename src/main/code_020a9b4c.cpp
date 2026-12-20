#include "main/code_020a9b4c.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline UnkStruct_020ac32c::UnkStruct_020ac32c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Unk020a9b4cB(a), mUnk_08(b), mUnk_0c(c), mUnk_10(d), mUnk_14(e), mUnk_20(f), mUnk_24(g) {}

void func_020a9b4c(void *param_1, Unk020a9b4cA *b) {
    u8 e[64];
    u8 f[64];
    Unk020a9b4cB *a[64];
    a[0] = new UnkStruct_020ef298(60, 2, 64, 180);
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    a[1] = new UnkStruct_020ef4c0(0, data_020ef2a8);
    func_020d93b4(&e[1], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[1];
    } else {
        func_020af244(b, &a[1], *(Unk020a9b4cG *) func_020d93b4(&f[1], 1));
    }
    a[2] = new UnkStruct_020ef49c(10, 2);
    func_020d93b4(&e[2], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[2];
    } else {
        func_020af244(b, &a[2], *(Unk020a9b4cG *) func_020d93b4(&f[2], 1));
    }
    a[3] = new UnkStruct_020ef49c(50, 1);
    func_020d93b4(&e[3], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[3];
    } else {
        func_020af244(b, &a[3], *(Unk020a9b4cG *) func_020d93b4(&f[3], 1));
    }
    a[4] = new UnkStruct_020ef298(60, 1, 245, 180);
    func_020d93b4(&e[4], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[4];
    } else {
        func_020af244(b, &a[4], *(Unk020a9b4cG *) func_020d93b4(&f[4], 1));
    }
    a[5] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[5], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[5];
    } else {
        func_020af244(b, &a[5], *(Unk020a9b4cG *) func_020d93b4(&f[5], 1));
    }
    a[6] = new UnkStruct_020ef49c(30, 0);
    func_020d93b4(&e[6], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[6];
    } else {
        func_020af244(b, &a[6], *(Unk020a9b4cG *) func_020d93b4(&f[6], 1));
    }
    a[7] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[7], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[7];
    } else {
        func_020af244(b, &a[7], *(Unk020a9b4cG *) func_020d93b4(&f[7], 1));
    }
    a[8] = new UnkStruct_020ef4c0(0, data_020ef2b4);
    func_020d93b4(&e[8], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[8];
    } else {
        func_020af244(b, &a[8], *(Unk020a9b4cG *) func_020d93b4(&f[8], 1));
    }
    a[9] = new UnkStruct_020ef298(30, 2, 128, 96);
    func_020d93b4(&e[9], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[9];
    } else {
        func_020af244(b, &a[9], *(Unk020a9b4cG *) func_020d93b4(&f[9], 1));
    }
    a[10] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[10], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[10];
    } else {
        func_020af244(b, &a[10], *(Unk020a9b4cG *) func_020d93b4(&f[10], 1));
    }
    a[11] = new UnkStruct_020ef298(60, 1, 160, 88);
    func_020d93b4(&e[11], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[11];
    } else {
        func_020af244(b, &a[11], *(Unk020a9b4cG *) func_020d93b4(&f[11], 1));
    }
    a[12] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[12], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[12];
    } else {
        func_020af244(b, &a[12], *(Unk020a9b4cG *) func_020d93b4(&f[12], 1));
    }
    a[13] = new UnkStruct_020ef49c(30, 0);
    func_020d93b4(&e[13], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[13];
    } else {
        func_020af244(b, &a[13], *(Unk020a9b4cG *) func_020d93b4(&f[13], 1));
    }
    a[14] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[14], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[14];
    } else {
        func_020af244(b, &a[14], *(Unk020a9b4cG *) func_020d93b4(&f[14], 1));
    }
    a[15] = new UnkStruct_020ef298(40, 1, 128, 32);
    func_020d93b4(&e[15], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[15];
    } else {
        func_020af244(b, &a[15], *(Unk020a9b4cG *) func_020d93b4(&f[15], 1));
    }
    a[16] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[16], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[16];
    } else {
        func_020af244(b, &a[16], *(Unk020a9b4cG *) func_020d93b4(&f[16], 1));
    }
    a[17] = new UnkStruct_020ef49c(30, 0);
    func_020d93b4(&e[17], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[17];
    } else {
        func_020af244(b, &a[17], *(Unk020a9b4cG *) func_020d93b4(&f[17], 1));
    }
    a[18] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[18], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[18];
    } else {
        func_020af244(b, &a[18], *(Unk020a9b4cG *) func_020d93b4(&f[18], 1));
    }
    a[19] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[19], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[19];
    } else {
        func_020af244(b, &a[19], *(Unk020a9b4cG *) func_020d93b4(&f[19], 1));
    }
    a[20] = new UnkStruct_020ef4c0(0, data_020ef2c0);
    func_020d93b4(&e[20], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[20];
    } else {
        func_020af244(b, &a[20], *(Unk020a9b4cG *) func_020d93b4(&f[20], 1));
    }
    a[21] = new UnkStruct_020ef298(30, 2, 64, 96);
    func_020d93b4(&e[21], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[21];
    } else {
        func_020af244(b, &a[21], *(Unk020a9b4cG *) func_020d93b4(&f[21], 1));
    }
    a[22] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[22], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[22];
    } else {
        func_020af244(b, &a[22], *(Unk020a9b4cG *) func_020d93b4(&f[22], 1));
    }
    a[23] = new UnkStruct_020ef49c(10, 0);
    func_020d93b4(&e[23], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[23];
    } else {
        func_020af244(b, &a[23], *(Unk020a9b4cG *) func_020d93b4(&f[23], 1));
    }
    a[24] = new UnkStruct_020ef4c0(0, data_020ef2cc);
    func_020d93b4(&e[24], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[24];
    } else {
        func_020af244(b, &a[24], *(Unk020a9b4cG *) func_020d93b4(&f[24], 1));
    }
    a[25] = new UnkStruct_020ef49c(50, 0);
    func_020d93b4(&e[25], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[25];
    } else {
        func_020af244(b, &a[25], *(Unk020a9b4cG *) func_020d93b4(&f[25], 1));
    }
    a[26] = new UnkStruct_020ef4c0(0, data_020ef2d8);
    func_020d93b4(&e[26], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[26];
    } else {
        func_020af244(b, &a[26], *(Unk020a9b4cG *) func_020d93b4(&f[26], 1));
    }
    a[27] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[27], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[27];
    } else {
        func_020af244(b, &a[27], *(Unk020a9b4cG *) func_020d93b4(&f[27], 1));
    }
    a[28] = new UnkStruct_020ef49c(90, 2);
    func_020d93b4(&e[28], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[28];
    } else {
        func_020af244(b, &a[28], *(Unk020a9b4cG *) func_020d93b4(&f[28], 1));
    }
    a[29] = new UnkStruct_020ef4c0(0, data_020ef2e4);
    func_020d93b4(&e[29], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[29];
    } else {
        func_020af244(b, &a[29], *(Unk020a9b4cG *) func_020d93b4(&f[29], 1));
    }
    a[30] = new UnkStruct_020ef298(30, 1, 32, 96);
    func_020d93b4(&e[30], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[30];
    } else {
        func_020af244(b, &a[30], *(Unk020a9b4cG *) func_020d93b4(&f[30], 1));
    }
    a[31] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[31], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[31];
    } else {
        func_020af244(b, &a[31], *(Unk020a9b4cG *) func_020d93b4(&f[31], 1));
    }
    a[32] = new UnkStruct_020ac32c(100, 0, 96, 96, 20, -200, 10000);
    func_020d93b4(&e[32], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[32];
    } else {
        func_020af244(b, &a[32], *(Unk020a9b4cG *) func_020d93b4(&f[32], 1));
    }
    a[33] = new UnkStruct_020ef4c0(0, data_020ef2f0);
    func_020d93b4(&e[33], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[33];
    } else {
        func_020af244(b, &a[33], *(Unk020a9b4cG *) func_020d93b4(&f[33], 1));
    }
    a[34] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[34], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[34];
    } else {
        func_020af244(b, &a[34], *(Unk020a9b4cG *) func_020d93b4(&f[34], 1));
    }
    a[35] = new UnkStruct_020ef49c(120, 2);
    func_020d93b4(&e[35], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[35];
    } else {
        func_020af244(b, &a[35], *(Unk020a9b4cG *) func_020d93b4(&f[35], 1));
    }
    a[36] = new UnkStruct_020ef4c0(0, data_020ef2fc);
    func_020d93b4(&e[36], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[36];
    } else {
        func_020af244(b, &a[36], *(Unk020a9b4cG *) func_020d93b4(&f[36], 1));
    }
    a[37] = new UnkStruct_020ef298(30, 2, 28, 96);
    func_020d93b4(&e[37], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[37];
    } else {
        func_020af244(b, &a[37], *(Unk020a9b4cG *) func_020d93b4(&f[37], 1));
    }
    a[38] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[38], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[38];
    } else {
        func_020af244(b, &a[38], *(Unk020a9b4cG *) func_020d93b4(&f[38], 1));
    }
    a[39] = new UnkStruct_020ef49c(60, 0);
    func_020d93b4(&e[39], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[39];
    } else {
        func_020af244(b, &a[39], *(Unk020a9b4cG *) func_020d93b4(&f[39], 1));
    }
    a[40] = new UnkStruct_020ef4c0(0, data_020ef308);
    func_020d93b4(&e[40], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[40];
    } else {
        func_020af244(b, &a[40], *(Unk020a9b4cG *) func_020d93b4(&f[40], 1));
    }
    a[41] = new UnkStruct_020ef298(90, 0, 60, 96);
    func_020d93b4(&e[41], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[41];
    } else {
        func_020af244(b, &a[41], *(Unk020a9b4cG *) func_020d93b4(&f[41], 1));
    }
    a[42] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[42], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[42];
    } else {
        func_020af244(b, &a[42], *(Unk020a9b4cG *) func_020d93b4(&f[42], 1));
    }
    a[43] = new UnkStruct_020ef4c0(0, data_020ef314);
    func_020d93b4(&e[43], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[43];
    } else {
        func_020af244(b, &a[43], *(Unk020a9b4cG *) func_020d93b4(&f[43], 1));
    }
    a[44] = new UnkStruct_020ef298(30, 2, 192, 96);
    func_020d93b4(&e[44], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[44];
    } else {
        func_020af244(b, &a[44], *(Unk020a9b4cG *) func_020d93b4(&f[44], 1));
    }
    a[45] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[45], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[45];
    } else {
        func_020af244(b, &a[45], *(Unk020a9b4cG *) func_020d93b4(&f[45], 1));
    }
    a[46] = new UnkStruct_020ef49c(60, 0);
    func_020d93b4(&e[46], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[46];
    } else {
        func_020af244(b, &a[46], *(Unk020a9b4cG *) func_020d93b4(&f[46], 1));
    }
    a[47] = new UnkStruct_020ef4c0(0, data_020ef320);
    func_020d93b4(&e[47], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[47];
    } else {
        func_020af244(b, &a[47], *(Unk020a9b4cG *) func_020d93b4(&f[47], 1));
    }
    a[48] = new UnkStruct_020ef49c(180, 0);
    func_020d93b4(&e[48], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[48];
    } else {
        func_020af244(b, &a[48], *(Unk020a9b4cG *) func_020d93b4(&f[48], 1));
    }
    a[49] = new UnkStruct_020ef4c0(0, data_020ef32c);
    func_020d93b4(&e[49], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[49];
    } else {
        func_020af244(b, &a[49], *(Unk020a9b4cG *) func_020d93b4(&f[49], 1));
    }
    a[50] = new UnkStruct_020ef49c(40, 0);
    func_020d93b4(&e[50], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[50];
    } else {
        func_020af244(b, &a[50], *(Unk020a9b4cG *) func_020d93b4(&f[50], 1));
    }
    a[51] = new UnkStruct_020ef298(2, 0, 172, 76);
    func_020d93b4(&e[51], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[51];
    } else {
        func_020af244(b, &a[51], *(Unk020a9b4cG *) func_020d93b4(&f[51], 1));
    }
    a[52] = new UnkStruct_020ef298(2, 1, 172, 76);
    func_020d93b4(&e[52], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[52];
    } else {
        func_020af244(b, &a[52], *(Unk020a9b4cG *) func_020d93b4(&f[52], 1));
    }
    a[53] = new UnkStruct_020ef49c(20, 1);
    func_020d93b4(&e[53], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[53];
    } else {
        func_020af244(b, &a[53], *(Unk020a9b4cG *) func_020d93b4(&f[53], 1));
    }
    a[54] = new UnkStruct_020ef298(30, 1, 192, 96);
    func_020d93b4(&e[54], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[54];
    } else {
        func_020af244(b, &a[54], *(Unk020a9b4cG *) func_020d93b4(&f[54], 1));
    }
    a[55] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[55], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[55];
    } else {
        func_020af244(b, &a[55], *(Unk020a9b4cG *) func_020d93b4(&f[55], 1));
    }
    a[56] = new UnkStruct_020ef49c(60, 0);
    func_020d93b4(&e[56], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[56];
    } else {
        func_020af244(b, &a[56], *(Unk020a9b4cG *) func_020d93b4(&f[56], 1));
    }
    a[57] = new UnkStruct_020ef298(2, 0, 172, 96);
    func_020d93b4(&e[57], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[57];
    } else {
        func_020af244(b, &a[57], *(Unk020a9b4cG *) func_020d93b4(&f[57], 1));
    }
    a[58] = new UnkStruct_020ef298(2, 1, 172, 96);
    func_020d93b4(&e[58], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[58];
    } else {
        func_020af244(b, &a[58], *(Unk020a9b4cG *) func_020d93b4(&f[58], 1));
    }
    a[59] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[59], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[59];
    } else {
        func_020af244(b, &a[59], *(Unk020a9b4cG *) func_020d93b4(&f[59], 1));
    }
    a[60] = new UnkStruct_020ef49c(240, 2);
    func_020d93b4(&e[60], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[60];
    } else {
        func_020af244(b, &a[60], *(Unk020a9b4cG *) func_020d93b4(&f[60], 1));
    }
    a[61] = new UnkStruct_020ef4c0(0, data_020ef338);
    func_020d93b4(&e[61], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[61];
    } else {
        func_020af244(b, &a[61], *(Unk020a9b4cG *) func_020d93b4(&f[61], 1));
    }
    a[62] = new UnkStruct_020ef49c(60, 2);
    func_020d93b4(&e[62], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[62];
    } else {
        func_020af244(b, &a[62], *(Unk020a9b4cG *) func_020d93b4(&f[62], 1));
    }
    a[63] = new UnkStruct_020ef4c0(0, data_020ef344);
    func_020d93b4(&e[63], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[63];
    } else {
        func_020af244(b, &a[63], *(Unk020a9b4cG *) func_020d93b4(&f[63], 1));
    }
}
