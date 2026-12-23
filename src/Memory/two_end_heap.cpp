#include "Memory/two_end_heap.h"
#include "Memory/two_end_heap_init.h"
#include "Memory/two_end_heap_queries.h"

#pragma thumb off

TwoEndHeap *InitTwoEndHeap(TwoEndHeap *heap, u32 *buffer, s32 size) {
    heap->mLowEnd = buffer + 1;
    heap->mHighEnd = (u32 *) ((u8 *) buffer + size - 4);
    *heap->mLowEnd = (u32) buffer;
    *buffer = 0;
    *heap->mHighEnd = *buffer;
    return heap;
}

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

BOOL IsEndBlock(TwoEndHeap *heap, u32 *block) {
    s32 result = TRUE;
    u32 *header = block - 1;
    if (*heap->mLowEnd != (u32) header) {
        if (heap->mHighEnd != header) {
            result = FALSE;
        }
    }
    return result;
}

BOOL IsInUsedBlock(TwoEndHeap *heap, u32 *address) {
    u32 *header = heap->mLowEnd;
    u32 *next = (u32 *) (*header & ~BLOCK_TAG_MASK);
    while (next != NULL) {
        if (next <= address && address < header) {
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
        if (highHeader <= address && address < highNext) {
            if (((u32) highHeader & 1) == 0) {
                return TRUE;
            }
        }
        highHeader = highNext;
        highNext = (u32 *) (*highNext & ~BLOCK_TAG_MASK);
    }
    return FALSE;
}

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

#pragma thumb on
