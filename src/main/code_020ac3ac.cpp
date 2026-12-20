#include "main/code_020ac3ac.h"
#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

inline UnkStruct_020ac32c::UnkStruct_020ac32c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Unk020a9b4cB(a), mUnk_08(b), mUnk_0c(c), mUnk_10(d), mUnk_14(e), mUnk_20(f), mUnk_24(g) {}

void func_020ac3ac(void *param_1, Unk020a9b4cA *b) {
    u8 e[31];
    u8 f[31];
    Unk020a9b4cB *a[31];
    a[0] = new UnkStruct_020ef49c(60, 2);
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    a[1] = new UnkStruct_020ef4c0(0, data_020ef3a4);
    func_020d93b4(&e[1], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[1];
    } else {
        func_020af244(b, &a[1], *(Unk020a9b4cG *) func_020d93b4(&f[1], 1));
    }
    a[2] = new UnkStruct_020ef49c(90, 2);
    func_020d93b4(&e[2], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[2];
    } else {
        func_020af244(b, &a[2], *(Unk020a9b4cG *) func_020d93b4(&f[2], 1));
    }
    a[3] = new UnkStruct_020ef4c0(0, data_020ef3b4);
    func_020d93b4(&e[3], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[3];
    } else {
        func_020af244(b, &a[3], *(Unk020a9b4cG *) func_020d93b4(&f[3], 1));
    }
    a[4] = new UnkStruct_020ef298(10, 2, 140, 140);
    func_020d93b4(&e[4], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[4];
    } else {
        func_020af244(b, &a[4], *(Unk020a9b4cG *) func_020d93b4(&f[4], 1));
    }
    a[5] = new UnkStruct_020ef49c(60, 1);
    func_020d93b4(&e[5], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[5];
    } else {
        func_020af244(b, &a[5], *(Unk020a9b4cG *) func_020d93b4(&f[5], 1));
    }
    a[6] = new UnkStruct_020ef49c(60, 0);
    func_020d93b4(&e[6], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[6];
    } else {
        func_020af244(b, &a[6], *(Unk020a9b4cG *) func_020d93b4(&f[6], 1));
    }
    a[7] = new UnkStruct_020ac32c(300, 0, 128, 76, 10, 1000, 32000);
    func_020d93b4(&e[7], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[7];
    } else {
        func_020af244(b, &a[7], *(Unk020a9b4cG *) func_020d93b4(&f[7], 1));
    }
    a[8] = new UnkStruct_020ef4c0(0, data_020ef3c4);
    func_020d93b4(&e[8], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[8];
    } else {
        func_020af244(b, &a[8], *(Unk020a9b4cG *) func_020d93b4(&f[8], 1));
    }
    a[9] = new UnkStruct_020ef49c(60, 0);
    func_020d93b4(&e[9], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[9];
    } else {
        func_020af244(b, &a[9], *(Unk020a9b4cG *) func_020d93b4(&f[9], 1));
    }
    a[10] = new UnkStruct_020ef4c0(0, data_020ef3d4);
    func_020d93b4(&e[10], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[10];
    } else {
        func_020af244(b, &a[10], *(Unk020a9b4cG *) func_020d93b4(&f[10], 1));
    }
    a[11] = new UnkStruct_020ef298(60, 1, 245, 180);
    func_020d93b4(&e[11], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[11];
    } else {
        func_020af244(b, &a[11], *(Unk020a9b4cG *) func_020d93b4(&f[11], 1));
    }
    a[12] = new UnkStruct_020ef49c(60, 1);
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
    a[15] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[15], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[15];
    } else {
        func_020af244(b, &a[15], *(Unk020a9b4cG *) func_020d93b4(&f[15], 1));
    }
    a[16] = new UnkStruct_020ef4c0(0, data_020ef3e4);
    func_020d93b4(&e[16], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[16];
    } else {
        func_020af244(b, &a[16], *(Unk020a9b4cG *) func_020d93b4(&f[16], 1));
    }
    a[17] = new UnkStruct_020ef298(60, 2, 64, 64);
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
    a[19] = new UnkStruct_020ef298(60, 1, 96, 88);
    func_020d93b4(&e[19], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[19];
    } else {
        func_020af244(b, &a[19], *(Unk020a9b4cG *) func_020d93b4(&f[19], 1));
    }
    a[20] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[20], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[20];
    } else {
        func_020af244(b, &a[20], *(Unk020a9b4cG *) func_020d93b4(&f[20], 1));
    }
    a[21] = new UnkStruct_020ef49c(30, 0);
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
    a[23] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[23], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[23];
    } else {
        func_020af244(b, &a[23], *(Unk020a9b4cG *) func_020d93b4(&f[23], 1));
    }
    a[24] = new UnkStruct_020ef4c0(0, data_020ef3f4);
    func_020d93b4(&e[24], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[24];
    } else {
        func_020af244(b, &a[24], *(Unk020a9b4cG *) func_020d93b4(&f[24], 1));
    }
    a[25] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[25], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[25];
    } else {
        func_020af244(b, &a[25], *(Unk020a9b4cG *) func_020d93b4(&f[25], 1));
    }
    a[26] = new UnkStruct_020ef298(40, 1, 128, 32);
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
    a[28] = new UnkStruct_020ef49c(30, 0);
    func_020d93b4(&e[28], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[28];
    } else {
        func_020af244(b, &a[28], *(Unk020a9b4cG *) func_020d93b4(&f[28], 1));
    }
    a[29] = new UnkStruct_020ef49c(30, 1);
    func_020d93b4(&e[29], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[29];
    } else {
        func_020af244(b, &a[29], *(Unk020a9b4cG *) func_020d93b4(&f[29], 1));
    }
    a[30] = new UnkStruct_020ef49c(30, 2);
    func_020d93b4(&e[30], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[30];
    } else {
        func_020af244(b, &a[30], *(Unk020a9b4cG *) func_020d93b4(&f[30], 1));
    }
}
