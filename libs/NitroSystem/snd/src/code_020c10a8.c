#include "code_020c10a8.h"
#include "linked_list_init.h"
#include "code_020bc154.h"
#include "code_020c0aac.h"
#include "code_020bdf8c.h"
#include "code_020bdec4.h"
#include "code_020c0380.h"
#include "code_020c09a4.h"
#include "linked_list_ops.h"
#include "code_020c6f30.h"
#include "code_020cbe2c.h"
#include "code_020bd9b4.h"
#include "code_020c0830.h"

extern s32 data_020f5aac;
extern NNSFndList sFreeCommandList;
extern u8 data_020f5ad8[8][0x30];
extern Unk020c6f30 data_020f5ac4;
extern u8 *data_020f5ab4;
extern u8 data_020f5c60[];
extern Unk020f5ab0 data_020f5e60;
extern NNSSndStrmPlayer data_020f6318[4];

void func_020c1204(s32 a, NNSSndHeap *b) {
    s32 i;
    NNSSndStrmPlayer *p;

    if (data_020f5aac != 0) {
        func_020c1128(b);
        return;
    }
    data_020f5aac = 1;
    NNS_FndInitList(&sFreeCommandList, 0);
    for (i = 0; i < 8; i++) {
        NNS_FndAppendListObject(&sFreeCommandList, data_020f5ad8[i]);
    }
    func_020c6f30(&data_020f5ac4);
    data_020f5ab4 = data_020f5c60;
    p = data_020f6318;
    for (i = 0; i < 4; i++, p++) {
        p->mActiveFlag = 0;
        func_020cbe2c(&p->mFile);
        func_020bd9b4(&p->mStream);
        p->mUnk_144 = i;
        p->mUnk_120 = 0;
        p->mUnk_128 = 0;
        p->mUnk_12c = 0;
        p->mAllocChannelCount = 0;
    }
    func_020c1128(b);
    func_020c0830(&data_020f5e60, a);
}

// non-matching: regs: r7 and r8 swapped: the base pointer local is in r8 and the shifted local in r7
BOOL func_020c1128(NNSSndHeap *a) {
    s32 i;
    NNSSndStrmPlayer *p = data_020f6318;
    s32 n;
    s32 j;
    u8 *r;
    void *m;

    for (i = 0; i < 4; i++, p++) {
        r = func_020bdec4(i);
        if (r == 0) {
            continue;
        }
        p->mUnk_120 = r[0];
        for (j = 0; j < r[0]; j++) {
            p->mUnk_122[j] = (r + j)[1];
        }
        if (a == 0) {
            continue;
        }
        n = p->mUnk_120 << 11;
        m = NNS_SndHeapAlloc(a, n, (NNSSndHeapDisposeCallback) func_020c0638, p, 0);
        if (m == 0) {
            return 0;
        }
        func_020c09a4(p);
        p->mUnk_128 = m;
        p->mUnk_12c = n;
    }
    return 1;
}

BOOL func_020c10a8(NNSSndStrmPlayer **a, s32 b, s32 c, s32 d, s32 e) {
    Unk020c0aac *r = func_020bdf8c(d);

    if (r == 0) {
        return 0;
    }
    if (c < 0) {
        c = r->mUnk_05;
    }
    if (b < 0) {
        b = r->mUnk_06;
    }
    return func_020c0aac(a, r, b, c, d, e, 0, 0, 0, 0);
}
