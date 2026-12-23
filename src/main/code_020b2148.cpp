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

// Allocates a block from the low or the high end of a heap; NULL when it does not fit.
u32 *AllocTwoEndBlock(TwoEndHeap *heap, u32 size, s32 fromLow, u32 alignment, u8 reuseFreed, u8 mark) {
    size = (size + 3) & ~3;
    u32 *end;
    u32 *header;
    u32 *payload;
    u32 word;
    u32 value;
    if (size > GetTwoEndFreeSize(heap, alignment)) {
        return NULL;
    }
    if (fromLow != 0) {
        // A freed block of exactly this size is used again first.
        if (reuseFreed != 0) {
            end = heap->mLowEnd;
            header = (u32 *) ((u32) end & ~BLOCK_TAG_MASK);
            if (header != NULL) {
                do {
                    word = *header;
                    if ((word & BLOCK_FREE) != 0) {
                        if (size == (u32) end - (u32) header - 4) {
                            *header = word & ~BLOCK_FREE;
                            return header + 1;
                        }
                    }
                    end = header;
                    header = (u32 *) (word & ~BLOCK_TAG_MASK);
                } while (header != NULL);
            }
        }
        // Each block has a header word that holds its flags and links to its neighbor.
        end = heap->mLowEnd;
        value = (u32) (end + 1) + alignment;
        payload = (u32 *) ((value - 1) & ~(alignment - 1));
        value = mark != 0 ? BLOCK_MARKED : 0;
        payload[-1] = (*end & ~BLOCK_TAG_MASK) | value;
        heap->mLowEnd = (u32 *) ((u32) payload + size);
        *heap->mLowEnd = (u32) (payload - 1);
        return payload;
    }
    if (reuseFreed != 0) {
        header = heap->mHighEnd;
        word = *header;
        if (word != 0) {
            do {
                if ((word & BLOCK_FREE) != 0) {
                    if (size == (word & ~BLOCK_TAG_MASK) - (u32) header - 4) {
                        *header = *header & ~BLOCK_FREE;
                        return header + 1;
                    }
                }
                header = (u32 *) (word & ~BLOCK_TAG_MASK);
                word = *header;
            } while (word != 0);
        }
    }
    end = heap->mHighEnd;
    value = (u32) end - size;
    payload = (u32 *) (value & ~(alignment - 1));
    heap->mHighEnd = payload - 1;
    value = mark != 0 ? BLOCK_MARKED : 0;
    *heap->mHighEnd = ((u32) end & ~BLOCK_TAG_MASK) | value;
    return payload;
}

void FreeTwoEndBlock(TwoEndHeap *heap, u32 *block) {
    u32 *header = block - 1;
    u32 *next;
    u32 word;
    if (header == (u32 *) *heap->mLowEnd) {
        next = (u32 *) (*header & ~BLOCK_TAG_MASK);
        while ((*next & BLOCK_FREE) != 0) {
            header = next;
            next = (u32 *) (*(u32 *) header & ~BLOCK_TAG_MASK);
        }
        heap->mLowEnd = header;
        *heap->mLowEnd &= ~BLOCK_TAG_MASK;
    } else if (header == heap->mHighEnd) {
        next = (u32 *) (*header & ~BLOCK_TAG_MASK);
        word = *next;
        while ((word & BLOCK_FREE) != 0) {
            next = (u32 *) (word & ~BLOCK_TAG_MASK);
            word = *next;
        }
        heap->mHighEnd = next;
        *heap->mHighEnd &= ~BLOCK_TAG_MASK;
    } else {
        *header |= BLOCK_FREE;
    }
}
