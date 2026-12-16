#include "code_020c7530.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

extern Unk020c7530 *data_020f6be8[];

// non-matching: regs: the pointers loaded at +0xe8 and +0x128 are in r1 and ip, not r2 and r1; 22 words from +0xe8 to
// +0x184 use other registers
s32 func_020c7530(s32 a, s32 b) {
    s32 total = 0;
    s32 x = 0;
    s32 result = -1;
    u32 s;
    Unk020c7530 *h;
    Unk020c7530E *e;
    Unk020c7530N *n;
    Unk020c7530N *m;
    Unk020c7530N *q;
    s32 size;

    s = OS_DisableInterrupts();
    h = data_020f6be8[a];
    if (h->mUnk_10 == 0) {
        goto done;
    }
    if (b < 0) {
        goto done;
    }
    if (b >= h->mUnk_04) {
        goto done;
    }
    e = &h->mUnk_10[b];
    size = e->mUnk_00;
    if (size < 0) {
        goto done;
    }
    n = e->mUnk_08;
    if (n != 0 && n->mUnk_00 != 0) {
        goto done;
    }
    while (n != 0) {
        if (h->mUnk_08 > n) {
            goto done;
        }
        if (n >= h->mUnk_0c) {
            goto done;
        }
        if ((u32) n & 31) {
            goto done;
        }
        m = n->mUnk_04;
        if (m != 0 && m->mUnk_00 != n) {
            goto done;
        }
        if (n->mUnk_08 < 0x40) {
            goto done;
        }
        if (n->mUnk_08 & 31) {
            goto done;
        }
        total += n->mUnk_08;
        if (total <= 0) {
            goto done;
        }
        if (total > size) {
            goto done;
        }
        n = m;
    }
    n = e->mUnk_04;
    if (n != 0 && n->mUnk_00 != 0) {
        goto done;
    }
    while (n != 0) {
        if (h->mUnk_08 > n) {
            goto done;
        }
        if (n >= h->mUnk_0c) {
            goto done;
        }
        if ((u32) n & 31) {
            goto done;
        }
        q = n->mUnk_04;
        if (q != 0 && q->mUnk_00 != n) {
            goto done;
        }
        if (n->mUnk_08 < 0x40) {
            goto done;
        }
        if (n->mUnk_08 & 31) {
            goto done;
        }
        if (q != 0 && (u8 *) n + n->mUnk_08 >= (u8 *) q) {
            goto done;
        }
        total += n->mUnk_08;
        x += n->mUnk_08 - 32;
        if (total <= 0) {
            goto done;
        }
        if (total > size) {
            goto done;
        }
        n = q;
    }
    if (total == size) {
        result = x;
    }
done:
    OS_RestoreInterrupts(s);
    return result;
}
