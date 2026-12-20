#include "code_020c76dc.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

Unk020c7530N *func_020c7a14(Unk020c7530N *a, Unk020c7530N *b) {
    Unk020c7530N *q = 0;
    Unk020c7530N *p = a;

    while (p != 0) {
        if (b <= p) {
            break;
        }
        q = p;
        p = p->next;
    }
    b->next = p;
    b->prev = q;
    if (p != 0) {
        p->prev = b;
        if ((u8 *) b + b->size == (u8 *) p) {
            b->size = b->size + p->size;
            p = p->next;
            b->next = p;
            if (p != 0) {
                p->prev = b;
            }
        }
    }
    if (q != 0) {
        q->next = b;
        if ((u8 *) q + q->size == (u8 *) b) {
            q->size = q->size + b->size;
            q->next = p;
            if (p != 0) {
                p->prev = q;
            }
        }
        return a;
    }
    return b;
}

// non-matching: size: the size round-up is two adds (#32, #31) and a bic, here one add of #63 and a bic; the compare
// loop uses r5 and r7; 4 bytes smaller
void *func_020c78e8(s32 a, s32 b, s32 c) {
    u32 s = OS_DisableInterrupts();
    Unk020c7530 *h = data_020f6be8[a];
    Unk020c7530E *e;
    Unk020c7530N *p;
    Unk020c7530N *q;
    Unk020c7530N *r;
    u32 d;

    if (h == 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    if (b < 0) {
        b = h->mUnk_00;
    }
    e = &h->mUnk_10[b];
    p = e->mUnk_04;
    c = c + 32;
    c = (c + 31) & ~31;
    for (q = p; q != 0; q = q->next) {
        if (c <= q->size) {
            break;
        }
    }
    if (q == 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    d = q->size - c;
    if (d < 0x40) {
        e->mUnk_04 = DLExtract(p, q);
    } else {
        q->size = c;
        r = (Unk020c7530N *) ((u8 *) q + c);
        r->size = d;
        r->prev = q->prev;
        r->next = q->next;
        if (r->next != 0) {
            r->next->prev = r;
        }
        if (r->prev != 0) {
            r->prev->next = r;
        } else {
            e->mUnk_04 = r;
        }
    }
    e->mUnk_08 = DLAddFront(e->mUnk_08, q);
    OS_RestoreInterrupts(s);
    return (u8 *) q + 32;
}

// non-matching: regs: the first three parameters and the interrupt state use r7, r5, r4, r6; here each is in another of
// r4-r6; same instructions
void func_020c7874(s32 a, s32 b, void *c) {
    u32 s = OS_DisableInterrupts();
    Unk020c7530 *h = data_020f6be8[a];
    Unk020c7530E *e;

    if (b < 0) {
        b = h->mUnk_00;
    }
    e = &h->mUnk_10[b];
    c = (u8 *) c - 32;
    e->mUnk_08 = DLExtract(e->mUnk_08, c);
    e->mUnk_04 = func_020c7a14(e->mUnk_04, c);
    OS_RestoreInterrupts(s);
}

s32 func_020c7838(s32 a, s32 b) {
    u32 s = OS_DisableInterrupts();
    Unk020c7530 *h = data_020f6be8[a];
    s32 r = h->mUnk_00;

    h->mUnk_00 = b;
    OS_RestoreInterrupts(s);
    return r;
}

// non-matching: regs: the -1 store value is in r4 and the entry pointer in ip, here ip and r4
void *func_020c777c(s32 a, void *b, void *c, s32 d) {
    Unk020c7530 *h = b;
    s32 i;
    s32 t;
    Unk020c7530E *e;
    u32 s = OS_DisableInterrupts();

    data_020f6be8[a] = h;
    h->mUnk_10 = (Unk020c7530E *) (h + 1);
    h->mUnk_04 = d;
    t = d * 12;
    for (i = 0; i < h->mUnk_04; i++) {
        e = h->mUnk_10;
        e[i].mUnk_00 = -1;
        e = &e[i];
        e->mUnk_08 = 0;
        e->mUnk_04 = e->mUnk_08;
    }
    h->mUnk_00 = -1;
    h->mUnk_08 = (Unk020c7530N *) (((u32) h->mUnk_10 + t + 31) & ~31);
    h->mUnk_0c = (Unk020c7530N *) ((u32) c & ~31);
    OS_RestoreInterrupts(s);
    return h->mUnk_08;
}

// non-matching: regs, sched: the first parameter and the counter share r4, the second parameter is in r6 and the third
// in r5; here the first parameter is in r6, the second in r5, the third in r4 and the counter in r6; same instructions
s32 func_020c76dc(s32 a, void *b, u8 *c) {
    u32 s = OS_DisableInterrupts();
    Unk020c7530 *h = data_020f6be8[a];
    Unk020c7530E *e;
    Unk020c7530N *x;
    s32 n;
    s32 i;

    b = (void *) (((u32) b + 31) & ~31);
    c = (u8 *) ((u32) c & ~31);
    x = b;
    n = h->mUnk_04;
    i = 0;
    for (e = h->mUnk_10; i < n; i++, e++) {
        if (e->mUnk_00 < 0) {
            e->mUnk_00 = (u32) c - (u32) b;
            x->prev = 0;
            x->next = 0;
            x->size = e->mUnk_00;
            e->mUnk_04 = x;
            e->mUnk_08 = 0;
            OS_RestoreInterrupts(s);
            return i;
        }
    }
    OS_RestoreInterrupts(s);
    return -1;
}
