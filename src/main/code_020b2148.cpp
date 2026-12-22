#include "main/code_020b2148.h"
#include "main/code_020b23ec.h"

#pragma thumb off
#pragma optimize_for_size off

// Follows both block chains without changing or reporting anything
u32 WalkTwoEndHeap(TwoEndHeap *heap) {
    u32 *stop = NULL;
    u32 *found;
    u32 *walk;
    u32 *first = heap->mLowEnd;
    u32 link;
    if (first != NULL) {
        do {
            found = NULL;
            walk = first;
            if (first != stop) {
                do {
                    found = walk;
                    walk = (u32 *) (*walk & ~BLOCK_TAG_MASK);
                } while (walk != stop);
            }
            stop = found;
        } while (stop != first);
    }
    link = *heap->mHighEnd;
    if (link == 0) {
        return link;
    }
    do {
        link = *(u32 *) (link & ~BLOCK_TAG_MASK);
    } while (link != 0);
    return link;
}

u32 *AllocTwoEndBlock(TwoEndHeap *heap, u32 size, s32 fromLow, u32 alignment, u8 reuseFreed, u8 mark) {
    size = (size + 3) & ~3;
    u32 *n;
    u32 *m;
    u32 *o;
    u32 t;
    u32 g;
    if (size > GetTwoEndFreeSize(heap, alignment)) {
        return NULL;
    }
    if (fromLow != 0) {
        if (reuseFreed != 0) {
            n = heap->mLowEnd;
            m = (u32 *) ((u32) n & ~BLOCK_TAG_MASK);
            if (m != NULL) {
                do {
                    t = *m;
                    if ((t & BLOCK_FREE) != 0) {
                        if (size == (u32) n - (u32) m - 4) {
                            *m = t & ~BLOCK_FREE;
                            return m + 1;
                        }
                    }
                    n = m;
                    m = (u32 *) (t & ~BLOCK_TAG_MASK);
                } while (m != NULL);
            }
        }
        n = heap->mLowEnd;
        g = (u32) (n + 1) + alignment;
        o = (u32 *) ((g - 1) & ~(alignment - 1));
        g = mark != 0 ? BLOCK_MARKED : 0;
        o[-1] = (*n & ~BLOCK_TAG_MASK) | g;
        heap->mLowEnd = (u32 *) ((u32) o + size);
        *heap->mLowEnd = (u32) (o - 1);
        return o;
    }
    if (reuseFreed != 0) {
        m = heap->mHighEnd;
        t = *m;
        if (t != 0) {
            do {
                if ((t & BLOCK_FREE) != 0) {
                    if (size == (t & ~BLOCK_TAG_MASK) - (u32) m - 4) {
                        *m = *m & ~BLOCK_FREE;
                        return m + 1;
                    }
                }
                m = (u32 *) (t & ~BLOCK_TAG_MASK);
                t = *m;
            } while (t != 0);
        }
    }
    n = heap->mHighEnd;
    g = (u32) n - size;
    o = (u32 *) (g & ~(alignment - 1));
    heap->mHighEnd = o - 1;
    g = mark != 0 ? BLOCK_MARKED : 0;
    *heap->mHighEnd = ((u32) n & ~BLOCK_TAG_MASK) | g;
    return o;
}

void FreeTwoEndBlock(TwoEndHeap *heap, u32 *block) {
    u32 *n = block - 1;
    u32 *m;
    u32 t;
    if (n == (u32 *) *heap->mLowEnd) {
        m = (u32 *) (*n & ~BLOCK_TAG_MASK);
        while ((*m & BLOCK_FREE) != 0) {
            n = m;
            m = (u32 *) (*(u32 *) n & ~BLOCK_TAG_MASK);
        }
        heap->mLowEnd = n;
        *heap->mLowEnd &= ~BLOCK_TAG_MASK;
    } else if (n == heap->mHighEnd) {
        m = (u32 *) (*n & ~BLOCK_TAG_MASK);
        t = *m;
        while ((t & BLOCK_FREE) != 0) {
            m = (u32 *) (t & ~BLOCK_TAG_MASK);
            t = *m;
        }
        heap->mHighEnd = m;
        *heap->mHighEnd &= ~BLOCK_TAG_MASK;
    } else {
        *n |= BLOCK_FREE;
    }
}
