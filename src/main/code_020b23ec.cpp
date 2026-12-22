#include "main/code_020b23ec.h"

#pragma thumb off
#pragma optimize_for_size off

s32 CountTwoEndBlocks(TwoEndHeap *heap) {
    s32 count = 0;
    u32 *p = (u32 *) (*heap->mLowEnd & ~BLOCK_TAG_MASK);
    u32 x = *p;
    while (x != 0) {
        p = (u32 *) (x & ~BLOCK_TAG_MASK);
        x = *p;
        count++;
    }
    x = *heap->mHighEnd;
    while ((x & BLOCK_TAG_MASK) != 0) {
        p = (u32 *) (x & ~BLOCK_TAG_MASK);
        x = *p;
        count++;
    }
    return count;
}

s32 GetTwoEndFreeSize(TwoEndHeap *heap, s32 alignment) {
    s32 alignMask = alignment - 1;
    s32 lowEnd = (s32) heap->mLowEnd + 8 + alignment;
    s32 space = (s32) heap->mHighEnd - ((lowEnd - 1) & ~alignMask);
    if (space <= 0) {
        space = 0;
    }
    return space;
}

s32 HasFreedBlock(TwoEndHeap *heap) {
    u32 x = *(u32 *) (*heap->mLowEnd & ~BLOCK_TAG_MASK);
    while (x != 0) {
        if (x & BLOCK_FREE) {
            return TRUE;
        }
        x = *(u32 *) (x & ~BLOCK_TAG_MASK);
    }
    x = *heap->mHighEnd;
    while (x != 0) {
        if (x & BLOCK_FREE) {
            return TRUE;
        }
        x = *(u32 *) (x & ~BLOCK_TAG_MASK);
    }
    return FALSE;
}

s32 HasBlockOfSpan(TwoEndHeap *heap, u32 span) {
    u32 *q;
    u32 *p = heap->mLowEnd;
    u32 x;
    q = (u32 *) (*p & ~BLOCK_TAG_MASK);
    while (q != NULL && (x = *q) != 0) {
        if (span == (u32) p - (u32) q) {
            return TRUE;
        }
        p = q;
        q = (u32 *) (x & ~BLOCK_TAG_MASK);
    }
    u32 x2;
    u32 *p2 = heap->mHighEnd;
    u32 *q2;
    q2 = (u32 *) (*p2 & ~BLOCK_TAG_MASK);
    while (q2 != NULL && (x2 = *q2) != 0) {
        if (span == (u32) q2 - (u32) p2) {
            return TRUE;
        }
        p2 = q2;
        q2 = (u32 *) (x2 & ~BLOCK_TAG_MASK);
    }
    return FALSE;
}

s32 IsEndBlock(TwoEndHeap *heap, u32 block) {
    s32 result = TRUE;
    u32 *header = (u32 *) (block - 4);
    if (*heap->mLowEnd != (u32) header) {
        if (heap->mHighEnd != header) {
            result = FALSE;
        }
    }
    return result;
}

s32 IsInUsedBlock(TwoEndHeap *heap, u32 address) {
    u32 *p = heap->mLowEnd;
    u32 *q = (u32 *) (*p & ~BLOCK_TAG_MASK);
    while (q != NULL) {
        if ((u32) q <= address && address < (u32) p) {
            if ((*q & BLOCK_FREE) == 0) {
                return TRUE;
            }
        }
        p = q;
        q = (u32 *) (*q & ~BLOCK_TAG_MASK);
    }
    u32 *r = heap->mHighEnd;
    u32 *s = (u32 *) (*r & ~BLOCK_TAG_MASK);
    while (s != NULL) {
        if ((u32) r <= address && address < (u32) s) {
            if (((u32) r & 1) == 0) {
                return TRUE;
            }
        }
        r = s;
        s = (u32 *) (*s & ~BLOCK_TAG_MASK);
    }
    return FALSE;
}
