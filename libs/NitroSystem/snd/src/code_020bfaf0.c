#include "code_020bfaf0.h"
#include "linked_list_init.h"
#include "code_020bc154.h"
#include "code_020bdf8c.h"
#include "code_020bdec4.h"
#include "linked_list_ops.h"
#include "code_020c6f30.h"
#include "code_020cbe2c.h"
#include "code_020bd43c.h"
#include "code_020c1378.h"
#include "code_020bf9e8.h"
#include "sound_fader_init.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "code_020bf8c4.h"
#include "code_020c64f4.h"
#include "code_020c6258.h"
#include "cpu_copy_fill_2.h"
#include "code_020c6d70.h"
#include "code_020c6fb0.h"

static Unk020f5ab0 *data_020f5ab0;
static s32 data_020f5aac;
static u8 *data_020f5ab4;
static NNSFndList sFreeCommandList;
static OSMutex data_020f5ac4;
static LoadCommand data_020f5ad8[8];
static u8 data_020f5c60[0x200] __attribute__((aligned(32)));
static Unk020f5ab0 data_020f5e60;
static NNSSndStrmPlayer data_020f6318[4];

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
        NNS_FndAppendListObject(&sFreeCommandList, &data_020f5ad8[i]);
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

BOOL func_020c1128(NNSSndHeap *a) {
    s32 i;
    u32 n;
    s32 j;
    u8 *r;
    void *m;
    NNSSndStrmPlayer *d = data_020f6318;
    for (i = 0; i < 4; i++, d++) {
        r = func_020bdec4(i);
        if (r == 0) {
            continue;
        }
        d->mUnk_120 = r[0];
        for (j = 0; j < r[0]; j++) {
            d->mUnk_122[j] = (r + j)[1];
        }

        if (a == 0) {
            continue;
        }
        n = d->mUnk_120 << 11;
        m = NNS_SndHeapAlloc(a, n, (NNSSndHeapDisposeCallback) func_020c0638, d, 0);
        if (m == 0) {
            return 0;
        }
        func_020c09a4(d);
        d->mUnk_128 = m;
        d->mUnk_12c = n;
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

void func_020c1090(NNSSndStrmPlayer **a) {
    NNSSndStrmPlayer *p = *a;

    if (p != 0) {
        p->mStartFlag = 1;
    }
}

BOOL func_020c104c(NNSSndStrmPlayer **a, s32 b, s32 c, s32 d, s32 e) {
    if (!func_020c10a8(a, b, c, d, e)) {
        return 0;
    }
    func_020c1090(a);
    return 1;
}

void func_020c1004(s32 a) {
    s32 i;
    NNSSndStrmPlayer *p = data_020f6318;

    for (i = 0; i < 4; i++, p++) {
        if (p->mActiveFlag) {
            func_020c0a48(p, a);
        }
    }
}

void func_020c0fb8(NNSSndStrmPlayer **a, s32 b, s32 c) {
    NNSSndStrmPlayer *p = *a;

    if (p == 0) {
        return;
    }
    if (p->mFadeOutFlag) {
        return;
    }
    NNSi_SndFaderSet(&p->mFader, b << 8, c);
}

void func_020c0fac(NNSSndStrmPlayer **a) {
    *a = 0;
}

void func_020c0f94(NNSSndStrmPlayer **a) {
    if (*a != 0) {
        (*a)->mHandle = 0;
        *a = 0;
    }
}

extern const s16 gVolumeDecibelTable[128];

s32 func_020c0f48(NNSSndStrmPlayer **a) {
    NNSSndStrmPlayer *p = *a;
    u64 x;

    if (p == 0) {
        return 0;
    }
    x = p->mUnk_158;
    x *= 1000;
    return x / (u64) p->mUnk_c0;
}

void func_020c0e30(void) {
    s32 i;
    s32 v;
    u32 w;
    NNSSndStrmPlayer *p = data_020f6318;
    for (i = 0; i < 4; i++, p++) {
        if (!p->mActiveFlag) {
            continue;
        }
        if (p->mFinishCounter == 0) {
            func_020c09a4(p);
            continue;
        }
        if (p->mStartFlag && p->mPrepareFlag != 0) {
            NNS_SndStrmStart(&p->mStream);
            p->mPlayFlag = 1;
            p->mStartFlag = 0;
        }
        if (!p->mPlayFlag) {
            continue;
        }
        NNSi_SndFaderUpdate(&p->mFader);
        v = gVolumeDecibelTable[p->mInitVolume];
        w = gVolumeDecibelTable[NNSi_SndFaderGet(&p->mFader) >> 8];
        v = w + v;
        if (v != p->mVolume) {
            NNS_SndStrmSetVolume(&p->mStream, v);
            p->mVolume = v;
        }
        if (p->mFadeOutFlag && NNSi_SndFaderIsFinished(&p->mFader)) {
            func_020c09a4(p);
        }
    }
}

NNSSndStrmPlayer *func_020c0d88(NNSSndStrmPlayer **a, s32 b, s32 c) {
    NNSSndStrmPlayer *p;

    if (*a != 0) {
        func_020c0f94(a);
    }
    p = &data_020f6318[b];
    if (p->mUnk_128 == 0) {
        return 0;
    }
    if (p->mActiveFlag) {
        if (c < p->mPrio) {
            return 0;
        }
        func_020c09a4(p);
    }
    p->mPrio = c;
    p->mActiveFlag = 1;
    p->mHandle = a;
    *a = p;
    return p;
}

void func_020c0d4c(NNSSndStrmPlayer *a) {
    if (a->mHandle != 0) {
        *a->mHandle = 0;
        a->mHandle = 0;
    }
    a->mActiveFlag = 0;
    a->mStartFlag = 0;
    a->mPlayFlag = 0;
}

BOOL func_020c0aac(NNSSndStrmPlayer **a, Unk020c0aac *b, s32 c, s32 d, s32 e, u32 f,
                   void (*g)(s32 a, s32 b, void *c[], s32 d, s32 e, s32 f), s32 h,
                   BOOL (*i)(s32 a, u32 *b, u32 *c, void *d), void *j) {
    NNSSndStrmPlayer *p;
    s32 k;
    s32 m;

    p = func_020c0d88(a, c, d);
    if (p == 0) {
        return 0;
    }
    func_020bfa68(p, b->mUnk_00);
    if (!p->mUnk_15c(p, b->mUnk_00)) {
        func_020c0d4c(p);
        return 0;
    }
    p->mUnk_158 = p->mUnk_c0 * f / 1000;
    if (p->mUnk_158 != 0 && p->mUnk_bc == 2) {
        p->mUnk_10c_4 = 1;
    } else {
        p->mUnk_10c_4 = 0;
    }
    p->mFinishCounter = 4;
    p->mUnk_10c_5 = 0;
    p->mPlayFlag = 0;
    p->mPrepareFlag = 0;
    p->mStartFlag = 0;
    p->mFadeOutFlag = 0;
    p->mCommandCount = 0;
    p->mUnk_130 = g;
    p->mUnk_134 = h;
    p->mUnk_138 = i;
    p->mUnk_13c = j;
    p->mUnk_140 = e;
    p->mVolume = 0;
    p->mInitVolume = b->mUnk_04;
    NNSi_SndFaderInit(&p->mFader);
    NNSi_SndFaderSet(&p->mFader, 0x7f00, 1);
    switch (p->mUnk_bc) {
        case 0:
            k = 0;
            break;
        case 1:
        case 2:
            k = 1;
            break;
    }
    m = p->mUnk_be;
    if (b->mUnk_07 & 1) {
        m = 2;
    }
    if (m > p->mUnk_120) {
        m = p->mUnk_120;
    }
    p->mUnk_10c_6 = m == 1;
    if (!func_020c08f0(p, m, p->mUnk_122)) {
        p->mUnk_160(p);
        func_020c0d4c(p);
        return 0;
    }
    if (!func_020bd750(&p->mStream, k, p->mUnk_128, p->mUnk_12c * m / p->mUnk_120, p->mUnk_c2, 4,
                       (NNSSndStrmCallback) func_020c04e4, p)) {
        func_020c08a8(p);
        p->mUnk_160(p);
        func_020c0d4c(p);
        return 0;
    }
    if (m == 2) {
        func_020bd60c(&p->mStream, 0, 0);
        func_020bd60c(&p->mStream, 1, 0x7f);
    }
    return 1;
}

void func_020c0a48(NNSSndStrmPlayer *a, s32 b) {
    if (!a->mPlayFlag) {
        func_020c09a4(a);
        return;
    }
    if (b == 0) {
        func_020c09a4(a);
        return;
    }
    NNSi_SndFaderSet(&a->mFader, 0, b);
    a->mFadeOutFlag = 1;
    a->mPrio = 0;
}

void func_020c09a4(NNSSndStrmPlayer *a) {
    func_020c6ea4(&data_020f5e60.mUnk_498);
    if (data_020f5ab0 != 0) {
        func_020c6ea4(&data_020f5ab0->mUnk_498);
    }
    if (a->mPlayFlag) {
        NNS_SndStrmStop(&a->mStream);
    }
    if (a->mActiveFlag) {
        a->mUnk_168(a);
    }
    func_020c0930(a);
    func_020c6e34(&data_020f5e60.mUnk_498);
    if (data_020f5ab0 != 0) {
        func_020c6e34(&data_020f5ab0->mUnk_498);
    }
}

void func_020c0930(NNSSndStrmPlayer *player) {
    if (!player->mActiveFlag) {
        return;
    }
    func_020c08a8(player);
    player->mUnk_160(player);
    RemoveCommandByPlayer(&data_020f5e60.mUnk_4ac, player);
    if (data_020f5ab0 != 0) {
        RemoveCommandByPlayer((NNSFndList *) ((u8 *) data_020f5ab0 + 0x4ac), player);
    }
    func_020c0d4c(player);
}

BOOL func_020c08f0(NNSSndStrmPlayer *a, s32 b, u8 *c) {
    if (a->mAllocChannelCount == 0) {
        if (func_020bd950(&a->mStream, b, c) == 0) {
            return 0;
        }
    }
    a->mAllocChannelCount++;
    return 1;
}

void func_020c08a8(NNSSndStrmPlayer *a) {
    if (a->mAllocChannelCount == 0) {
        return;
    }
    a->mAllocChannelCount--;
    if (a->mAllocChannelCount != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&a->mStream);
}

void func_020c0830(Unk020f5ab0 *a, u32 b) {
    func_020c64f4(&a->mUnk_00, func_020bf8c4, a, &a->mUnk_494, 0x400, b);
    NNS_FndInitList(&a->mUnk_4ac, 0);
    func_020c6f30(&a->mUnk_498);
    a->mUnk_494 = 0;
    OS_WakeupThreadDirect(&a->mUnk_00);
}

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void FreeCommandBuffer(LoadCommand *command);

void RemoveCommandByPlayer(NNSFndList *commandList, NNSSndStrmPlayer *player) {
    u32 enabled;
    LoadCommand *request;
    LoadCommand *next;

    enabled = OS_DisableInterrupts();
    request = NNS_FndGetNextListObject(commandList, 0);
    if (request != 0) {
        do {
            next = NNS_FndGetNextListObject(commandList, request);
            if (request->mPlayer == player) {
                NNS_FndRemoveListObject(commandList, request);
                FreeCommandBuffer(request);
            }
            request = next;
        } while (request != 0);
    }
    OS_RestoreInterrupts(enabled);
}

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

LoadCommand *func_020c0768(NNSFndList *list) {
    u32 s;
    LoadCommand *c;

    s = OS_DisableInterrupts();
    c = NNS_FndGetNextListObject(list, 0);
    if (c != 0) {
        NNS_FndRemoveListObject(list, c);
        c->mPlayer->mCommandCount--;
    }
    OS_RestoreInterrupts(s);
    return c;
}

LoadCommand *func_020c071c(void) {
    u32 s;
    LoadCommand *c;

    s = OS_DisableInterrupts();
    c = NNS_FndGetNextListObject(&sFreeCommandList, 0);
    if (c != 0) {
        NNS_FndRemoveListObject(&sFreeCommandList, c);
    }
    OS_RestoreInterrupts(s);
    return c;
}

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void FreeCommandBuffer(LoadCommand *command) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    NNS_FndAppendListObject(&sFreeCommandList, command);
    OS_RestoreInterrupts(enabled);
}

void func_020c0638(s32 a, s32 b, NNSSndStrmPlayer *c) {
    if (a != (s32) c->mUnk_128) {
        return;
    }
    func_020c6ea4(&data_020f5e60.mUnk_498);
    if (data_020f5ab0 != 0) {
        func_020c6ea4(&data_020f5ab0->mUnk_498);
    }
    func_020c09a4(c);
    c->mUnk_128 = 0;
    c->mUnk_12c = 0;
    c->mUnk_120 = 0;
    if (c->mAllocChannelCount > 0) {
        NNS_SndStrmFreeChannel(&c->mStream);
        c->mAllocChannelCount = 0;
    }
    func_020c6e34(&data_020f5e60.mUnk_498);
    if (data_020f5ab0 != 0) {
        func_020c6e34(&data_020f5ab0->mUnk_498);
    }
}

void func_020c04e4(s32 a, s32 b, void **c, s32 d, s32 g1, NNSSndStrmPlayer *e) {
    LoadCommand *f;
    LoadCommand *g;
    s32 i;
    Unk020f5ab0 *h;

    if (e->mCommandCount >= 2) {
        for (f = NNS_FndGetNextListObject(&data_020f5e60.mUnk_4ac, 0); f != 0;
             f = NNS_FndGetNextListObject(&data_020f5e60.mUnk_4ac, f)) {
            if (f->mPlayer == e) {
                break;
            }
        }
        for (i = 0; i < f->mUnk_10; i++) {
            MI_CpuFill8(f->mUnk_14[i], 0, f->mUnk_2c);
        }
        NNS_FndRemoveListObject(&data_020f5e60.mUnk_4ac, f);
        e->mCommandCount--;
        FreeCommandBuffer(f);
    }
    g = func_020c071c();
    g->mPlayer = e;
    g->mUnk_0c = a;
    g->mUnk_10 = b;
    for (i = 0; i < b; i++) {
        g->mUnk_14[i] = c[i];
    }
    g->mUnk_2c = d;
    h = &data_020f5e60;
    if (a == 0) {
        if (data_020f5ab0 != 0) {
            h = data_020f5ab0;
        }
    }
    e->mCommandCount++;
    NNS_FndAppendListObject(&h->mUnk_4ac, g);
    func_020c63a4(&h->mUnk_494);
}

void func_020c0380(NNSSndStrmPlayer *a) {
    u32 b[2];
    u32 c[2];
    s32 *r;
    u32 d;
    u32 e;

    b[0] = a->mUnk_144;
    b[1] = a->mUnk_140;
    c[0] = a->mUnk_140;
    c[1] = 0;
    if (a->mUnk_138(0, b, c, a->mUnk_13c) == 0) {
        return;
    }
    r = func_020bdf8c(c[0]);
    if (r == 0) {
        return;
    }
    d = a->mUnk_bc;
    e = a->mUnk_c0;
    a->mUnk_160(a);
    func_020bfa68(a, *r);
    if (a->mUnk_15c(a, *r) == 0) {
        return;
    }
    if (e != a->mUnk_c0) {
        return;
    }
    if (d == 0) {
        if (a->mUnk_bc != 0) {
            return;
        }
    }
    if (d != 0) {
        if (a->mUnk_bc == 0) {
            return;
        }
    }
    a->mUnk_140 = c[0];
    a->mUnk_158 = a->mUnk_c0 * c[1] / 1000;
    if (a->mUnk_158 != 0 && a->mUnk_bc == 2) {
        a->mUnk_10c_4 = 1;
    } else {
        a->mUnk_10c_4 = 0;
    }
    a->mUnk_10c_5 = 0;
}

static const s8 data_020df5c4[16] = {-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8};

static const s16 data_020df5d4[89] = {
    7,    8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,    28,
    31,   34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,    107,   118,
    130,  143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,   408,   449,   494,
    544,  598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,
    2272, 2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845,  8630,
    9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

static inline s16 func_020bfaf0_inline(Unk020c07bcB *p, u32 n) {
    s32 f;
    s32 d;
    s32 e;
    s32 g;

    d = p->mUnk_00;
    e = p->mUnk_02;
    f = data_020df5d4[e];
    g = f >> 3;
    if (n & 4) {
        g += f;
    }
    if (n & 2) {
        g += f >> 1;
    }
    if (n & 1) {
        g += f >> 2;
    }
    if (n & 8) {
        d -= g;
        if (d < -0x8000) {
            d = -0x8000;
        }
    } else {
        d += g;
        if (d > 0x7fff) {
            d = 0x7fff;
        }
    }
    e += data_020df5c4[n];
    if (e < 0) {
        e = 0;
    } else if (e > 88) {
        e = 88;
    }
    p->mUnk_00 = d;
    p->mUnk_02 = e;
    return d;
}

void func_020bfaf0(LoadCommand *a) {
    NNSSndStrmPlayer *b;
    u32 z;
    u32 v;
    u32 n;
    u32 k;
    u32 r;
    u32 s;
    u32 m;
    u32 t;
    u32 x;
    s32 i;
    u32 q;
    u32 l;
    u32 w;

    b = a->mPlayer;
    if (b->mUnk_10c_5) {
        if (b->mFinishCounter > 0) {
            (*(u32 *) &b->mFinishCounter)--;
        }
    }
    n = a->mUnk_2c;
    v = 0;
    while (n != 0) {
        if (b->mUnk_10c_5) {
            for (i = 0; i < a->mUnk_10; i++) {
                MI_CpuFill8((u8 *) a->mUnk_14[i] + v, 0, n);
            }
            break;
        }
        q = b->mUnk_158 / b->mUnk_d8;
        if (q < b->mUnk_d0 - 1) {
            k = b->mUnk_d4;
            l = b->mUnk_d8;
        } else {
            k = b->mUnk_dc;
            l = b->mUnk_e0;
        }
        r = b->mUnk_158 - q * b->mUnk_d8;
        m = n;
        if (b->mUnk_bc != 0) {
            m = n >> 1;
        }
        if (b->mUnk_10c_4) {
            if (r == 0) {
                b->mUnk_10c_4 = 0;
            } else {
                m = r;
                r = 0;
            }
        }
        z = 0;
        if (r + m >= l) {
            m = l - r;
            if (q >= b->mUnk_d0 - 1) {
                if (b->mUnk_bd != 0) {
                    z = 1;
                } else {
                    b->mUnk_10c_5 = 1;
                }
            }
        }
        w = r;
        t = m;
        switch (b->mUnk_bc) {
            case 0:
                x = m;
                break;
            case 1:
                w = r << 1;
                t = m << 1;
                x = t;
                break;
            case 2:
                x = ((r + m + 1) >> 1) - (r >> 1);
                w = r >> 1;
                if (r == 0) {
                    x += 4;
                } else {
                    w += 4;
                }
                t = t << 1;
                break;
        }
        s = b->mUnk_be * (q * b->mUnk_d4) + w;
        s += b->mUnk_cc;
        for (i = 0; i < a->mUnk_10; i++) {
            u8 *h = (u8 *) a->mUnk_14[i] + v;
            s16 *p = (s16 *) h;
            Unk020c07bcB *u = &b->mUnk_f4[i];
            if (i < b->mUnk_be) {
                u32 y;
                if (b->mUnk_bc == 2) {
                    func_020c6ea4(&data_020f5ac4);
                    h = data_020f5ab4;
                }
                y = b->mUnk_164(b, h, x, s + i * k);
                if (y != x) {
                    t = 0;
                    m = 0;
                    z = 0;
                    b->mUnk_10c_5 = 1;
                    if (b->mUnk_bc == 2) {
                        func_020c6e34(&data_020f5ac4);
                    }
                    break;
                }
                if (b->mUnk_bc == 2) {
                    u32 o = r + m;
                    u8 *e = data_020f5ab4;
                    u8 *c = e;
                    u32 j;
                    if (r == 0) {
                        c = e + 4;
                        *u = *(Unk020c07bcB *) e;
                    }
                    j = r;
                    if (r & 1) {
                        *p = func_020bfaf0_inline(u, (*c >> 4) & 15);
                        p++;
                        j++;
                        c++;
                    }
                    o &= ~1;
                    while (j < o) {
                        *p++ = func_020bfaf0_inline(u, *c & 15);
                        j++;
                        *p++ = func_020bfaf0_inline(u, (*c >> 4) & 15);
                        j++;
                        c++;
                    }
                    if (j < r + m) {
                        *p = func_020bfaf0_inline(u, *c & 15);
                    }
                    func_020c6e34(&data_020f5ac4);
                }
            } else if (b->mUnk_10c_6) {
                MI_CpuFill8(h, 0, t);
            } else {
                MI_CpuCopy8((u8 *) a->mUnk_14[0] + v, h, t);
            }
        }
        if (b->mUnk_10c_4) {
            b->mUnk_10c_4 = 0;
        } else {
            if (z != 0) {
                b->mUnk_158 = b->mUnk_c4;
            } else {
                b->mUnk_158 = b->mUnk_158 + m;
            }
            v = v + t;
            n = n - t;
            if (b->mUnk_10c_5) {
                if (b->mUnk_138 != 0) {
                    func_020c0380(b);
                }
            }
        }
    }
    if (b->mUnk_130 != 0) {
        b->mUnk_130(a->mUnk_0c, a->mUnk_10, a->mUnk_14, a->mUnk_2c, b->mUnk_bc == 0 ? Unk020bfaf0A_0 : Unk020bfaf0A_1,
                    b->mUnk_134);
    }
    for (i = 0; i < a->mUnk_10; i++) {
        DC_FlushRange(a->mUnk_14[i], a->mUnk_2c);
    }
    if (a->mUnk_0c == 0) {
        b->mPrepareFlag = 1;
    }
}
