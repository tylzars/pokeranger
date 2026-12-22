#include "code_020c7530.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

OSHeapInfo *gHeapInfos[9];

static inline Unk020c7530N *func_020c7530_inline(HeapDesc *e) {
    return e->mFree;
}

s32 CheckHeap(s32 a, s32 b) {
    s32 total = 0;
    s32 x = 0;
    s32 result = -1;
    u32 s;
    OSHeapInfo *h;
    Unk020c7530N *k;
    HeapDesc *e;
    Unk020c7530N *n;
    Unk020c7530N *m;
    s32 size;

    s = OS_DisableInterrupts();
    h = gHeapInfos[a];
    if (h->mHeapArray == 0) {
        goto done;
    }
    if (b < 0) {
        goto done;
    }
    if (b >= h->mNumHeaps) {
        goto done;
    }
    e = &h->mHeapArray[b];
    size = e->mSize;
    if (size < 0) {
        goto done;
    }
    n = e->mAllocated;
    if (n != 0 && n->prev != 0) {
        goto done;
    }
    while (n != 0) {
        if (h->mArenaStart > n) {
            goto done;
        }
        if (n >= h->mArenaEnd) {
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
    n = func_020c7530_inline(e);
    if (n != 0 && n->prev != 0) {
        goto done;
    }
    if (n != 0) {
        k = h->mArenaStart;
        do {
            if (k > n) {
                goto done;
            }
            if (n >= h->mArenaEnd) {
                goto done;
            }
            if ((u32) n & 31) {
                goto done;
            }
            if (n->next != 0 && n->next->prev != n) {
                goto done;
            }
            if ((u32) n->size < 0x40) {
                goto done;
            }
            if (n->size & 31) {
                goto done;
            }
            if (n->next != 0 && (u8 *) n + n->size >= (u8 *) n->next) {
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
            n = n->next;
        } while (n != 0);
    }
    if (total == size) {
        result = x;
    }
done:
    OS_RestoreInterrupts(s);
    return result;
}
