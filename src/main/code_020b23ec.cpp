#include "main/code_020b23ec.h"

#pragma thumb off
#pragma optimize_for_size off

s32 CountTwoEndBlocks(TwoEndHeap *heap) {
    s32 count = 0;
    u32 *header = (u32 *) (*heap->mLowEnd & ~BLOCK_TAG_MASK);
    u32 link = *header;
    while (link != 0) {
        header = (u32 *) (link & ~BLOCK_TAG_MASK);
        link = *header;
        count++;
    }
    link = *heap->mHighEnd;
    while ((link & BLOCK_TAG_MASK) != 0) {
        header = (u32 *) (link & ~BLOCK_TAG_MASK);
        link = *header;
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

BOOL HasFreedBlock(TwoEndHeap *heap) {
    u32 link = *(u32 *) (*heap->mLowEnd & ~BLOCK_TAG_MASK);
    while (link != 0) {
        if (link & BLOCK_FREE) {
            return TRUE;
        }
        link = *(u32 *) (link & ~BLOCK_TAG_MASK);
    }
    link = *heap->mHighEnd;
    while (link != 0) {
        if (link & BLOCK_FREE) {
            return TRUE;
        }
        link = *(u32 *) (link & ~BLOCK_TAG_MASK);
    }
    return FALSE;
}

BOOL HasBlockOfSpan(TwoEndHeap *heap, u32 span) {
    u32 *next;
    u32 *header = heap->mLowEnd;
    u32 link;
    next = (u32 *) (*header & ~BLOCK_TAG_MASK);
    while (next != NULL && (link = *next) != 0) {
        if (span == (u32) header - (u32) next) {
            return TRUE;
        }
        header = next;
        next = (u32 *) (link & ~BLOCK_TAG_MASK);
    }
    u32 highLink;
    u32 *highHeader = heap->mHighEnd;
    u32 *highNext;
    highNext = (u32 *) (*highHeader & ~BLOCK_TAG_MASK);
    while (highNext != NULL && (highLink = *highNext) != 0) {
        if (span == (u32) highNext - (u32) highHeader) {
            return TRUE;
        }
        highHeader = highNext;
        highNext = (u32 *) (highLink & ~BLOCK_TAG_MASK);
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

BOOL IsInUsedBlock(TwoEndHeap *heap, u32 address) {
    u32 *header = heap->mLowEnd;
    u32 *next = (u32 *) (*header & ~BLOCK_TAG_MASK);
    while (next != NULL) {
        if ((u32) next <= address && address < (u32) header) {
            if ((*next & BLOCK_FREE) == 0) {
                return TRUE;
            }
        }
        header = next;
        next = (u32 *) (*next & ~BLOCK_TAG_MASK);
    }
    u32 *highHeader = heap->mHighEnd;
    u32 *highNext = (u32 *) (*highHeader & ~BLOCK_TAG_MASK);
    while (highNext != NULL) {
        if ((u32) highHeader <= address && address < (u32) highNext) {
            if (((u32) highHeader & 1) == 0) {
                return TRUE;
            }
        }
        highHeader = highNext;
        highNext = (u32 *) (*highNext & ~BLOCK_TAG_MASK);
    }
    return FALSE;
}
