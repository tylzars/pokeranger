#include "main/code_020ad118.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020621c0.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline UnkStruct_020ac32c::UnkStruct_020ac32c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Unk020a9b4cB(a), mUnk_08(b), mUnk_0c(c), mUnk_10(d), mUnk_14(e), mUnk_20(f), mUnk_24(g) {}

// non-matching: size: the object at the start is placed at sp+4 with its pointer loaded from and stored to sp+4, not at
// sp+0x70 with the pointer kept in r5; the byte stores use [r1, #8] and [r1, #9]; 4 bytes larger
void func_020ad118(void *param_1, Unk020a9b4cA *b) {
    u8 e[54];
    u8 f[54];
    Unk020a9b4cB *a[54];
    UnkStruct_020ad118 s;
    a[0] = new UnkStruct_020ef49c(60, 2);
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    a[1] = new UnkStruct_020ef4c0(0, data_020ef404);
    func_020d93b4(&e[1], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[1];
    } else {
        func_020af244(b, &a[1], *(Unk020a9b4cG *) func_020d93b4(&f[1], 1));
    }
    a[2] = new UnkStruct_020ef298(60, 2, 40, 112);
    func_020d93b4(&e[2], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[2];
    } else {
        func_020af244(b, &a[2], *(Unk020a9b4cG *) func_020d93b4(&f[2], 1));
    }
    a[3] = new UnkStruct_020ef49c(60, 1);
    func_020d93b4(&e[3], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[3];
    } else {
        func_020af244(b, &a[3], *(Unk020a9b4cG *) func_020d93b4(&f[3], 1));
    }
    a[4] = new UnkStruct_020ef49c(30, 0);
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
    a[7] = new UnkStruct_020ef49c(60, 1);
    func_020d93b4(&e[7], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[7];
    } else {
        func_020af244(b, &a[7], *(Unk020a9b4cG *) func_020d93b4(&f[7], 1));
    }
    a[8] = new UnkStruct_020ef49c(30, 0);
    func_020d93b4(&e[8], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[8];
    } else {
        func_020af244(b, &a[8], *(Unk020a9b4cG *) func_020d93b4(&f[8], 1));
    }
    a[9] = new UnkStruct_020ef4c0(0, data_020ef410);
    func_020d93b4(&e[9], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[9];
    } else {
        func_020af244(b, &a[9], *(Unk020a9b4cG *) func_020d93b4(&f[9], 1));
    }
    a[10] = new UnkStruct_020ef298(20, 0, 64, 64);
    func_020d93b4(&e[10], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[10];
    } else {
        func_020af244(b, &a[10], *(Unk020a9b4cG *) func_020d93b4(&f[10], 1));
    }
    a[11] = new UnkStruct_020ac32c(60, 0, 128, 96, 0, 0, 2000);
    func_020d93b4(&e[11], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[11];
    } else {
        func_020af244(b, &a[11], *(Unk020a9b4cG *) func_020d93b4(&f[11], 1));
    }
    a[12] = new UnkStruct_020ef4c0(0, data_020ef41c);
    func_020d93b4(&e[12], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[12];
    } else {
        func_020af244(b, &a[12], *(Unk020a9b4cG *) func_020d93b4(&f[12], 1));
    }
    a[13] = new UnkStruct_020ac32c(64, 0, 128, 96, 0, 0, 2500);
    func_020d93b4(&e[13], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[13];
    } else {
        func_020af244(b, &a[13], *(Unk020a9b4cG *) func_020d93b4(&f[13], 1));
    }
    a[14] = new UnkStruct_020ef4c0(0, data_020ef428);
    func_020d93b4(&e[14], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[14];
    } else {
        func_020af244(b, &a[14], *(Unk020a9b4cG *) func_020d93b4(&f[14], 1));
    }
    a[15] = new UnkStruct_020ac32c(116, 0, 128, 96, 10, 1000, 9500);
    func_020d93b4(&e[15], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[15];
    } else {
        func_020af244(b, &a[15], *(Unk020a9b4cG *) func_020d93b4(&f[15], 1));
    }
    a[16] = new UnkStruct_020ef4c0(0, data_020ef434);
    func_020d93b4(&e[16], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[16];
    } else {
        func_020af244(b, &a[16], *(Unk020a9b4cG *) func_020d93b4(&f[16], 1));
    }
    a[17] = new UnkStruct_020ac32c(10, 0, 128, 96, 0, 0, 100);
    func_020d93b4(&e[17], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[17];
    } else {
        func_020af244(b, &a[17], *(Unk020a9b4cG *) func_020d93b4(&f[17], 1));
    }
    a[18] = new UnkStruct_020ef49c(120, 0);
    func_020d93b4(&e[18], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[18];
    } else {
        func_020af244(b, &a[18], *(Unk020a9b4cG *) func_020d93b4(&f[18], 1));
    }
    a[19] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[19], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[19];
    } else {
        func_020af244(b, &a[19], *(Unk020a9b4cG *) func_020d93b4(&f[19], 1));
    }
    a[20] = new UnkStruct_020ef49c(180, 2);
    func_020d93b4(&e[20], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[20];
    } else {
        func_020af244(b, &a[20], *(Unk020a9b4cG *) func_020d93b4(&f[20], 1));
    }
    a[21] = new UnkStruct_020ef4c0(0, data_020ef440);
    func_020d93b4(&e[21], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[21];
    } else {
        func_020af244(b, &a[21], *(Unk020a9b4cG *) func_020d93b4(&f[21], 1));
    }
    a[22] = new UnkStruct_020ef298(30, 2, 64, 96);
    func_020d93b4(&e[22], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[22];
    } else {
        func_020af244(b, &a[22], *(Unk020a9b4cG *) func_020d93b4(&f[22], 1));
    }
    a[23] = new UnkStruct_020ef49c(60, 1);
    func_020d93b4(&e[23], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[23];
    } else {
        func_020af244(b, &a[23], *(Unk020a9b4cG *) func_020d93b4(&f[23], 1));
    }
    a[24] = new UnkStruct_020ef49c(30, 0);
    func_020d93b4(&e[24], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[24];
    } else {
        func_020af244(b, &a[24], *(Unk020a9b4cG *) func_020d93b4(&f[24], 1));
    }
    a[25] = new UnkStruct_020ac32c(60, 0, 128, 96, 0, 0, 1024);
    func_020d93b4(&e[25], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[25];
    } else {
        func_020af244(b, &a[25], *(Unk020a9b4cG *) func_020d93b4(&f[25], 1));
    }
    a[26] = new UnkStruct_020ef4c0(0, data_020ef44c);
    func_020d93b4(&e[26], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[26];
    } else {
        func_020af244(b, &a[26], *(Unk020a9b4cG *) func_020d93b4(&f[26], 1));
    }
    a[27] = new UnkStruct_020ef49c(60, 0);
    func_020d93b4(&e[27], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[27];
    } else {
        func_020af244(b, &a[27], *(Unk020a9b4cG *) func_020d93b4(&f[27], 1));
    }
    a[28] = new UnkStruct_020ef298(60, 1, 128, 64);
    func_020d93b4(&e[28], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[28];
    } else {
        func_020af244(b, &a[28], *(Unk020a9b4cG *) func_020d93b4(&f[28], 1));
    }
    a[29] = new UnkStruct_020ac32c(60, 0, 64, 64, 0, 0, 1024);
    func_020d93b4(&e[29], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[29];
    } else {
        func_020af244(b, &a[29], *(Unk020a9b4cG *) func_020d93b4(&f[29], 1));
    }
    a[30] = new UnkStruct_020ef49c(60, 0);
    func_020d93b4(&e[30], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[30];
    } else {
        func_020af244(b, &a[30], *(Unk020a9b4cG *) func_020d93b4(&f[30], 1));
    }
    a[31] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[31], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[31];
    } else {
        func_020af244(b, &a[31], *(Unk020a9b4cG *) func_020d93b4(&f[31], 1));
    }
    a[32] = new UnkStruct_020ef4c0(0, data_020ef458);
    func_020d93b4(&e[32], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[32];
    } else {
        func_020af244(b, &a[32], *(Unk020a9b4cG *) func_020d93b4(&f[32], 1));
    }
    a[33] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[33], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[33];
    } else {
        func_020af244(b, &a[33], *(Unk020a9b4cG *) func_020d93b4(&f[33], 1));
    }
    a[34] = new UnkStruct_020ef298(30, 1, 128, 160);
    func_020d93b4(&e[34], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[34];
    } else {
        func_020af244(b, &a[34], *(Unk020a9b4cG *) func_020d93b4(&f[34], 1));
    }
    a[35] = new UnkStruct_020ac32c(60, 0, 128, 96, 0, 0, 1024);
    func_020d93b4(&e[35], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[35];
    } else {
        func_020af244(b, &a[35], *(Unk020a9b4cG *) func_020d93b4(&f[35], 1));
    }
    a[36] = new UnkStruct_020ef49c(20, 0);
    func_020d93b4(&e[36], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[36];
    } else {
        func_020af244(b, &a[36], *(Unk020a9b4cG *) func_020d93b4(&f[36], 1));
    }
    a[37] = new UnkStruct_020ef49c(10, 1);
    func_020d93b4(&e[37], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[37];
    } else {
        func_020af244(b, &a[37], *(Unk020a9b4cG *) func_020d93b4(&f[37], 1));
    }
    a[38] = new UnkStruct_020ef4c0(0, data_020ef464);
    func_020d93b4(&e[38], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[38];
    } else {
        func_020af244(b, &a[38], *(Unk020a9b4cG *) func_020d93b4(&f[38], 1));
    }
    a[39] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[39], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[39];
    } else {
        func_020af244(b, &a[39], *(Unk020a9b4cG *) func_020d93b4(&f[39], 1));
    }
    a[40] = new UnkStruct_020ef298(30, 1, 192, 96);
    func_020d93b4(&e[40], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[40];
    } else {
        func_020af244(b, &a[40], *(Unk020a9b4cG *) func_020d93b4(&f[40], 1));
    }
    a[41] = new UnkStruct_020ac32c(60, 0, 128, 96, 0, 0, 1024);
    func_020d93b4(&e[41], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[41];
    } else {
        func_020af244(b, &a[41], *(Unk020a9b4cG *) func_020d93b4(&f[41], 1));
    }
    a[42] = new UnkStruct_020ef49c(30, 0);
    func_020d93b4(&e[42], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[42];
    } else {
        func_020af244(b, &a[42], *(Unk020a9b4cG *) func_020d93b4(&f[42], 1));
    }
    a[43] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[43], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[43];
    } else {
        func_020af244(b, &a[43], *(Unk020a9b4cG *) func_020d93b4(&f[43], 1));
    }
    a[44] = new UnkStruct_020ef4c0(0, data_020ef470);
    func_020d93b4(&e[44], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[44];
    } else {
        func_020af244(b, &a[44], *(Unk020a9b4cG *) func_020d93b4(&f[44], 1));
    }
    a[45] = new UnkStruct_020ef298(60, 2, 64, 120);
    func_020d93b4(&e[45], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[45];
    } else {
        func_020af244(b, &a[45], *(Unk020a9b4cG *) func_020d93b4(&f[45], 1));
    }
    a[46] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[46], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[46];
    } else {
        func_020af244(b, &a[46], *(Unk020a9b4cG *) func_020d93b4(&f[46], 1));
    }
    a[47] = new UnkStruct_020ef298(15, 0, 64, 96);
    func_020d93b4(&e[47], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[47];
    } else {
        func_020af244(b, &a[47], *(Unk020a9b4cG *) func_020d93b4(&f[47], 1));
    }
    a[48] = new UnkStruct_020ac32c(225, 0, 128, 96, 10, 1000, 26800);
    func_020d93b4(&e[48], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[48];
    } else {
        func_020af244(b, &a[48], *(Unk020a9b4cG *) func_020d93b4(&f[48], 1));
    }
    a[49] = new UnkStruct_020ef4c0(0, data_020ef47c);
    func_020d93b4(&e[49], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[49];
    } else {
        func_020af244(b, &a[49], *(Unk020a9b4cG *) func_020d93b4(&f[49], 1));
    }
    a[50] = new UnkStruct_020ef49c(60, 0);
    func_020d93b4(&e[50], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[50];
    } else {
        func_020af244(b, &a[50], *(Unk020a9b4cG *) func_020d93b4(&f[50], 1));
    }
    a[51] = new UnkStruct_020ef49c(60, 1);
    func_020d93b4(&e[51], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[51];
    } else {
        func_020af244(b, &a[51], *(Unk020a9b4cG *) func_020d93b4(&f[51], 1));
    }
    a[52] = new UnkStruct_020ef49c(90, 2);
    func_020d93b4(&e[52], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[52];
    } else {
        func_020af244(b, &a[52], *(Unk020a9b4cG *) func_020d93b4(&f[52], 1));
    }
    a[53] = new UnkStruct_020ef4c0(0, data_020ef488);
    func_020d93b4(&e[53], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[53];
    } else {
        func_020af244(b, &a[53], *(Unk020a9b4cG *) func_020d93b4(&f[53], 1));
    }
}
