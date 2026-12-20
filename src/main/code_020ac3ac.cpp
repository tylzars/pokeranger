#include "main/code_020ac3ac.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

void func_020ac3ac(void *param_1, Unk020a9b4cA *b) {
    u8 e[31];
    u8 f[31];
    Unk020a9b4cB *a[31];
    Unk020a9b4cC *c;
    Unk020a9b4cD *d;
    Unk020a9b4cE *g;
    Unk020a9b4cF *h;
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 60;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[0] = c;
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
        d->mUnk_08 = data_020ef3a4;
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
        c->mUnk_04 = 90;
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
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef3b4;
    }
    a[3] = d;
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
        g->mUnk_04 = 10;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 140;
        g->mUnk_18 = 140;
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
        c->mUnk_04 = 60;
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
        c->mUnk_04 = 60;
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
    h = (Unk020a9b4cF *) func_020b2118(40);
    if (h != 0) {
        h->mUnk_00 = data_020ef4e4;
        h->mUnk_04 = 300;
        h->mUnk_00 = data_020ef2a4;
        h->mUnk_08 = 0;
        h->mUnk_0c = 128;
        h->mUnk_10 = 76;
        h->mUnk_14 = 10;
        h->mUnk_20 = 1000;
        h->mUnk_24 = 32000;
    }
    a[7] = h;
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
        d->mUnk_08 = data_020ef3c4;
    }
    a[8] = d;
    func_020d93b4(&e[8], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[8];
    } else {
        func_020af244(b, &a[8], *(Unk020a9b4cG *) func_020d93b4(&f[8], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 60;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[9] = c;
    func_020d93b4(&e[9], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[9];
    } else {
        func_020af244(b, &a[9], *(Unk020a9b4cG *) func_020d93b4(&f[9], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef3d4;
    }
    a[10] = d;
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
        g->mUnk_14 = 245;
        g->mUnk_18 = 180;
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
        c->mUnk_04 = 60;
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
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[15] = c;
    func_020d93b4(&e[15], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[15];
    } else {
        func_020af244(b, &a[15], *(Unk020a9b4cG *) func_020d93b4(&f[15], 1));
    }
    d = (Unk020a9b4cD *) func_020b2118(12);
    if (d != 0) {
        d->mUnk_00 = data_020ef4e4;
        d->mUnk_04 = 0;
        d->mUnk_00 = data_020ef4c0;
        d->mUnk_08 = data_020ef3e4;
    }
    a[16] = d;
    func_020d93b4(&e[16], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[16];
    } else {
        func_020af244(b, &a[16], *(Unk020a9b4cG *) func_020d93b4(&f[16], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 60;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 64;
        g->mUnk_18 = 64;
    }
    a[17] = g;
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
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 60;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 96;
        g->mUnk_18 = 88;
    }
    a[19] = g;
    func_020d93b4(&e[19], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[19];
    } else {
        func_020af244(b, &a[19], *(Unk020a9b4cG *) func_020d93b4(&f[19], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[20] = c;
    func_020d93b4(&e[20], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[20];
    } else {
        func_020af244(b, &a[20], *(Unk020a9b4cG *) func_020d93b4(&f[20], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[21] = c;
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
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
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
        d->mUnk_08 = data_020ef3f4;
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
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[25] = c;
    func_020d93b4(&e[25], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[25];
    } else {
        func_020af244(b, &a[25], *(Unk020a9b4cG *) func_020d93b4(&f[25], 1));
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
    a[26] = g;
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
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[28] = c;
    func_020d93b4(&e[28], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[28];
    } else {
        func_020af244(b, &a[28], *(Unk020a9b4cG *) func_020d93b4(&f[28], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[29] = c;
    func_020d93b4(&e[29], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[29];
    } else {
        func_020af244(b, &a[29], *(Unk020a9b4cG *) func_020d93b4(&f[29], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 2;
    }
    a[30] = c;
    func_020d93b4(&e[30], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[30];
    } else {
        func_020af244(b, &a[30], *(Unk020a9b4cG *) func_020d93b4(&f[30], 1));
    }
}
