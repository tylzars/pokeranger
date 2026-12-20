#include "main/code_020a9b4c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

void func_020a9b4c(void *param_1, Unk020a9b4cA *b) {
    u8 e[64];
    u8 f[64];
    Unk020a9b4cB *a[64];
    Unk020a9b4cC *c;
    Unk020a9b4cD *d;
    Unk020a9b4cE *g;
    Unk020a9b4cF *h;
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 60;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 64;
        g->mUnk_18 = 180;
    }
    a[0] = g;
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef2a8;
    }
    a[1] = d;
    func_020d93b4(&e[1], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[1];
    } else {
        func_020af244(b, &a[1], *(Unk020a9b4cG *) func_020d93b4(&f[1], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 10;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[2] = c;
    func_020d93b4(&e[2], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[2];
    } else {
        func_020af244(b, &a[2], *(Unk020a9b4cG *) func_020d93b4(&f[2], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 50;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[3] = c;
    func_020d93b4(&e[3], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[3];
    } else {
        func_020af244(b, &a[3], *(Unk020a9b4cG *) func_020d93b4(&f[3], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 60;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 245;
        g->mUnk_18 = 180;
    }
    a[4] = g;
    func_020d93b4(&e[4], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[4];
    } else {
        func_020af244(b, &a[4], *(Unk020a9b4cG *) func_020d93b4(&f[4], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[5] = c;
    func_020d93b4(&e[5], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[5];
    } else {
        func_020af244(b, &a[5], *(Unk020a9b4cG *) func_020d93b4(&f[5], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[6] = c;
    func_020d93b4(&e[6], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[6];
    } else {
        func_020af244(b, &a[6], *(Unk020a9b4cG *) func_020d93b4(&f[6], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[7] = c;
    func_020d93b4(&e[7], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[7];
    } else {
        func_020af244(b, &a[7], *(Unk020a9b4cG *) func_020d93b4(&f[7], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef2b4;
    }
    a[8] = d;
    func_020d93b4(&e[8], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[8];
    } else {
        func_020af244(b, &a[8], *(Unk020a9b4cG *) func_020d93b4(&f[8], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 30;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 128;
        g->mUnk_18 = 96;
    }
    a[9] = g;
    func_020d93b4(&e[9], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[9];
    } else {
        func_020af244(b, &a[9], *(Unk020a9b4cG *) func_020d93b4(&f[9], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[10] = c;
    func_020d93b4(&e[10], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[10];
    } else {
        func_020af244(b, &a[10], *(Unk020a9b4cG *) func_020d93b4(&f[10], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 60;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 160;
        g->mUnk_18 = 88;
    }
    a[11] = g;
    func_020d93b4(&e[11], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[11];
    } else {
        func_020af244(b, &a[11], *(Unk020a9b4cG *) func_020d93b4(&f[11], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[12] = c;
    func_020d93b4(&e[12], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[12];
    } else {
        func_020af244(b, &a[12], *(Unk020a9b4cG *) func_020d93b4(&f[12], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[13] = c;
    func_020d93b4(&e[13], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[13];
    } else {
        func_020af244(b, &a[13], *(Unk020a9b4cG *) func_020d93b4(&f[13], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[14] = c;
    func_020d93b4(&e[14], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[14];
    } else {
        func_020af244(b, &a[14], *(Unk020a9b4cG *) func_020d93b4(&f[14], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 40;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 128;
        g->mUnk_18 = 32;
    }
    a[15] = g;
    func_020d93b4(&e[15], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[15];
    } else {
        func_020af244(b, &a[15], *(Unk020a9b4cG *) func_020d93b4(&f[15], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[16] = c;
    func_020d93b4(&e[16], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[16];
    } else {
        func_020af244(b, &a[16], *(Unk020a9b4cG *) func_020d93b4(&f[16], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[17] = c;
    func_020d93b4(&e[17], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[17];
    } else {
        func_020af244(b, &a[17], *(Unk020a9b4cG *) func_020d93b4(&f[17], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[18] = c;
    func_020d93b4(&e[18], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[18];
    } else {
        func_020af244(b, &a[18], *(Unk020a9b4cG *) func_020d93b4(&f[18], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[19] = c;
    func_020d93b4(&e[19], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[19];
    } else {
        func_020af244(b, &a[19], *(Unk020a9b4cG *) func_020d93b4(&f[19], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef2c0;
    }
    a[20] = d;
    func_020d93b4(&e[20], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[20];
    } else {
        func_020af244(b, &a[20], *(Unk020a9b4cG *) func_020d93b4(&f[20], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 30;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 64;
        g->mUnk_18 = 96;
    }
    a[21] = g;
    func_020d93b4(&e[21], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[21];
    } else {
        func_020af244(b, &a[21], *(Unk020a9b4cG *) func_020d93b4(&f[21], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[22] = c;
    func_020d93b4(&e[22], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[22];
    } else {
        func_020af244(b, &a[22], *(Unk020a9b4cG *) func_020d93b4(&f[22], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 10;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[23] = c;
    func_020d93b4(&e[23], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[23];
    } else {
        func_020af244(b, &a[23], *(Unk020a9b4cG *) func_020d93b4(&f[23], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef2cc;
    }
    a[24] = d;
    func_020d93b4(&e[24], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[24];
    } else {
        func_020af244(b, &a[24], *(Unk020a9b4cG *) func_020d93b4(&f[24], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 50;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[25] = c;
    func_020d93b4(&e[25], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[25];
    } else {
        func_020af244(b, &a[25], *(Unk020a9b4cG *) func_020d93b4(&f[25], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef2d8;
    }
    a[26] = d;
    func_020d93b4(&e[26], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[26];
    } else {
        func_020af244(b, &a[26], *(Unk020a9b4cG *) func_020d93b4(&f[26], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[27] = c;
    func_020d93b4(&e[27], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[27];
    } else {
        func_020af244(b, &a[27], *(Unk020a9b4cG *) func_020d93b4(&f[27], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 90;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[28] = c;
    func_020d93b4(&e[28], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[28];
    } else {
        func_020af244(b, &a[28], *(Unk020a9b4cG *) func_020d93b4(&f[28], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef2e4;
    }
    a[29] = d;
    func_020d93b4(&e[29], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[29];
    } else {
        func_020af244(b, &a[29], *(Unk020a9b4cG *) func_020d93b4(&f[29], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 30;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 32;
        g->mUnk_18 = 96;
    }
    a[30] = g;
    func_020d93b4(&e[30], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[30];
    } else {
        func_020af244(b, &a[30], *(Unk020a9b4cG *) func_020d93b4(&f[30], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[31] = c;
    func_020d93b4(&e[31], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[31];
    } else {
        func_020af244(b, &a[31], *(Unk020a9b4cG *) func_020d93b4(&f[31], 1));
    }
    h = (Unk020a9b4cF *) func_020b2118(40);
    if (h != 0) {
        h->mUnk_00 = data_020ef4e4;
        h->mUnk_04 = 100;
        h->mUnk_00 = data_020ef2a4;
        h->mUnk_08 = 0;
        h->mUnk_0c = 96;
        h->mUnk_10 = 96;
        h->mUnk_14 = 20;
        h->mUnk_20 = -200;
        h->mUnk_24 = 10000;
    }
    a[32] = h;
    func_020d93b4(&e[32], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[32];
    } else {
        func_020af244(b, &a[32], *(Unk020a9b4cG *) func_020d93b4(&f[32], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef2f0;
    }
    a[33] = d;
    func_020d93b4(&e[33], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[33];
    } else {
        func_020af244(b, &a[33], *(Unk020a9b4cG *) func_020d93b4(&f[33], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[34] = c;
    func_020d93b4(&e[34], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[34];
    } else {
        func_020af244(b, &a[34], *(Unk020a9b4cG *) func_020d93b4(&f[34], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 120;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[35] = c;
    func_020d93b4(&e[35], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[35];
    } else {
        func_020af244(b, &a[35], *(Unk020a9b4cG *) func_020d93b4(&f[35], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef2fc;
    }
    a[36] = d;
    func_020d93b4(&e[36], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[36];
    } else {
        func_020af244(b, &a[36], *(Unk020a9b4cG *) func_020d93b4(&f[36], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 30;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 28;
        g->mUnk_18 = 96;
    }
    a[37] = g;
    func_020d93b4(&e[37], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[37];
    } else {
        func_020af244(b, &a[37], *(Unk020a9b4cG *) func_020d93b4(&f[37], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[38] = c;
    func_020d93b4(&e[38], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[38];
    } else {
        func_020af244(b, &a[38], *(Unk020a9b4cG *) func_020d93b4(&f[38], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 60;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[39] = c;
    func_020d93b4(&e[39], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[39];
    } else {
        func_020af244(b, &a[39], *(Unk020a9b4cG *) func_020d93b4(&f[39], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef308;
    }
    a[40] = d;
    func_020d93b4(&e[40], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[40];
    } else {
        func_020af244(b, &a[40], *(Unk020a9b4cG *) func_020d93b4(&f[40], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 90;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 0;
        g->mUnk_14 = 60;
        g->mUnk_18 = 96;
    }
    a[41] = g;
    func_020d93b4(&e[41], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[41];
    } else {
        func_020af244(b, &a[41], *(Unk020a9b4cG *) func_020d93b4(&f[41], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[42] = c;
    func_020d93b4(&e[42], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[42];
    } else {
        func_020af244(b, &a[42], *(Unk020a9b4cG *) func_020d93b4(&f[42], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef314;
    }
    a[43] = d;
    func_020d93b4(&e[43], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[43];
    } else {
        func_020af244(b, &a[43], *(Unk020a9b4cG *) func_020d93b4(&f[43], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 30;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 192;
        g->mUnk_18 = 96;
    }
    a[44] = g;
    func_020d93b4(&e[44], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[44];
    } else {
        func_020af244(b, &a[44], *(Unk020a9b4cG *) func_020d93b4(&f[44], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[45] = c;
    func_020d93b4(&e[45], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[45];
    } else {
        func_020af244(b, &a[45], *(Unk020a9b4cG *) func_020d93b4(&f[45], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 60;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[46] = c;
    func_020d93b4(&e[46], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[46];
    } else {
        func_020af244(b, &a[46], *(Unk020a9b4cG *) func_020d93b4(&f[46], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef320;
    }
    a[47] = d;
    func_020d93b4(&e[47], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[47];
    } else {
        func_020af244(b, &a[47], *(Unk020a9b4cG *) func_020d93b4(&f[47], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 180;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[48] = c;
    func_020d93b4(&e[48], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[48];
    } else {
        func_020af244(b, &a[48], *(Unk020a9b4cG *) func_020d93b4(&f[48], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef32c;
    }
    a[49] = d;
    func_020d93b4(&e[49], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[49];
    } else {
        func_020af244(b, &a[49], *(Unk020a9b4cG *) func_020d93b4(&f[49], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 40;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[50] = c;
    func_020d93b4(&e[50], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[50];
    } else {
        func_020af244(b, &a[50], *(Unk020a9b4cG *) func_020d93b4(&f[50], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 2;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 0;
        g->mUnk_14 = 172;
        g->mUnk_18 = 76;
    }
    a[51] = g;
    func_020d93b4(&e[51], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[51];
    } else {
        func_020af244(b, &a[51], *(Unk020a9b4cG *) func_020d93b4(&f[51], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 2;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 172;
        g->mUnk_18 = 76;
    }
    a[52] = g;
    func_020d93b4(&e[52], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[52];
    } else {
        func_020af244(b, &a[52], *(Unk020a9b4cG *) func_020d93b4(&f[52], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 20;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[53] = c;
    func_020d93b4(&e[53], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[53];
    } else {
        func_020af244(b, &a[53], *(Unk020a9b4cG *) func_020d93b4(&f[53], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 30;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 192;
        g->mUnk_18 = 96;
    }
    a[54] = g;
    func_020d93b4(&e[54], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[54];
    } else {
        func_020af244(b, &a[54], *(Unk020a9b4cG *) func_020d93b4(&f[54], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[55] = c;
    func_020d93b4(&e[55], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[55];
    } else {
        func_020af244(b, &a[55], *(Unk020a9b4cG *) func_020d93b4(&f[55], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 60;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[56] = c;
    func_020d93b4(&e[56], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[56];
    } else {
        func_020af244(b, &a[56], *(Unk020a9b4cG *) func_020d93b4(&f[56], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 2;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 0;
        g->mUnk_14 = 172;
        g->mUnk_18 = 96;
    }
    a[57] = g;
    func_020d93b4(&e[57], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[57];
    } else {
        func_020af244(b, &a[57], *(Unk020a9b4cG *) func_020d93b4(&f[57], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 2;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 172;
        g->mUnk_18 = 96;
    }
    a[58] = g;
    func_020d93b4(&e[58], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[58];
    } else {
        func_020af244(b, &a[58], *(Unk020a9b4cG *) func_020d93b4(&f[58], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[59] = c;
    func_020d93b4(&e[59], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[59];
    } else {
        func_020af244(b, &a[59], *(Unk020a9b4cG *) func_020d93b4(&f[59], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 240;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[60] = c;
    func_020d93b4(&e[60], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[60];
    } else {
        func_020af244(b, &a[60], *(Unk020a9b4cG *) func_020d93b4(&f[60], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef338;
    }
    a[61] = d;
    func_020d93b4(&e[61], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[61];
    } else {
        func_020af244(b, &a[61], *(Unk020a9b4cG *) func_020d93b4(&f[61], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 60;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[62] = c;
    func_020d93b4(&e[62], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[62];
    } else {
        func_020af244(b, &a[62], *(Unk020a9b4cG *) func_020d93b4(&f[62], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef344;
    }
    a[63] = d;
    func_020d93b4(&e[63], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[63];
    } else {
        func_020af244(b, &a[63], *(Unk020a9b4cG *) func_020d93b4(&f[63], 1));
    }
}
