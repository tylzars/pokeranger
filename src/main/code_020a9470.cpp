#include "main/code_020a9470.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"
#include "main/code_02096248.h"

#pragma thumb on

void func_020a9a04(void *param_1, Unk020a9b4cA *b) {
    u8 e[3];
    u8 f[3];
    Unk020a9b4cB *a[3];
    Unk020a9b4cE *g;
    Unk020a9b4cC *c;
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 1;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 107;
        g->mUnk_18 = 116;
    }
    a[0] = g;
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 59;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[1] = c;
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
        c->mUnk_04 = 60;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[2] = c;
    func_020d93b4(&e[2], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[2];
    } else {
        func_020af244(b, &a[2], *(Unk020a9b4cG *) func_020d93b4(&f[2], 1));
    }
}

void func_020a98b0(void *param_1, Unk020a9b4cA *b) {
    u8 e[3];
    u8 f[3];
    Unk020a9b4cB *a[3];
    Unk020a9b4cC *c;
    Unk020a9b4cF *h;
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[0] = c;
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    h = (Unk020a9b4cF *) func_020b2118(40);
    if (h != 0) {
        h->mUnk_00 = data_020ef4e4;
        h->mUnk_04 = 40;
        h->mUnk_00 = data_020ef2a4;
        h->mUnk_08 = 0;
        h->mUnk_0c = 50;
        h->mUnk_10 = 70;
        h->mUnk_14 = 0;
        h->mUnk_20 = 0;
        h->mUnk_24 = -850;
    }
    a[1] = h;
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
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[2] = c;
    func_020d93b4(&e[2], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[2];
    } else {
        func_020af244(b, &a[2], *(Unk020a9b4cG *) func_020d93b4(&f[2], 1));
    }
}

void func_020a97cc(void *param_1, Unk020a9b4cA *b) {
    u8 e[2];
    u8 f[2];
    Unk020a9b4cB *a[2];
    Unk020a9b4cE *g;
    Unk020a9b4cC *c;
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 1;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 0;
        g->mUnk_14 = 104;
        g->mUnk_18 = 25;
    }
    a[0] = g;
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 119;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
    }
    a[1] = c;
    func_020d93b4(&e[1], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[1];
    } else {
        func_020af244(b, &a[1], *(Unk020a9b4cG *) func_020d93b4(&f[1], 1));
    }
}

void func_020a9620(void *param_1, Unk020a9b4cA *b) {
    u8 e[4];
    u8 f[4];
    Unk020a9b4cB *a[4];
    Unk020a9b4cE *g;
    Unk020a9b4cC *c;
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 30;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 2;
        g->mUnk_14 = 104;
        g->mUnk_18 = 25;
    }
    a[0] = g;
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    c = (Unk020a9b4cC *) func_020b2118(12);
    if (c != 0) {
        c->mUnk_00 = data_020ef4e4;
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 1;
    }
    a[1] = c;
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
        c->mUnk_04 = 60;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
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
        c->mUnk_04 = 30;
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
}

void func_020a9470(void *param_1, Unk020a9b4cA *b) {
    u8 e[4];
    u8 f[4];
    Unk020a9b4cB *a[4];
    Unk020a9b4cE *g;
    Unk020a9b4cC *c;
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 1;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 104;
        g->mUnk_18 = 25;
    }
    a[0] = g;
    func_020d93b4(&e[0], 1);
    if (b->mUnk_04 < b->mUnk_08) {
        b->mUnk_04++;
        b->mUnk_00[b->mUnk_04 - 1] = a[0];
    } else {
        func_020af244(b, &a[0], *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
    g = (Unk020a9b4cE *) func_020b2118(28);
    if (g != 0) {
        g->mUnk_00 = data_020ef4e4;
        g->mUnk_04 = 59;
        g->mUnk_00 = data_020ef298;
        g->mUnk_08 = 1;
        g->mUnk_14 = 54;
        g->mUnk_18 = 100;
    }
    a[1] = g;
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
        c->mUnk_04 = 30;
        c->mUnk_00 = data_020ef49c;
        c->mUnk_08 = 0;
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
        c->mUnk_04 = 30;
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
}
