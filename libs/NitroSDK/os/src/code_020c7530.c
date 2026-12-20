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
    if (n != 0 && n->prev != 0) {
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
        m = n->next;
        if (m != 0 && m->prev != n) {
            goto done;
        }
        if ((u32) n->size < 0x40) {
            goto done;
        }
        if (n->size & 31) {
            goto done;
        }
        total += n->size;
        if (total <= 0) {
            goto done;
        }
        if (total > size) {
            goto done;
        }
        n = m;
    }
    n = e->mUnk_04;
    if (n != 0 && n->prev != 0) {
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
        q = n->next;
        if (q != 0 && q->prev != n) {
            goto done;
        }
        if ((u32) n->size < 0x40) {
            goto done;
        }
        if (n->size & 31) {
            goto done;
        }
        if (q != 0 && (u8 *) n + n->size >= (u8 *) q) {
            goto done;
        }
        total += n->size;
        x += n->size - 32;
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
