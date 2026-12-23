#include "Memory/block_heap.h"
#include "Memory/new_and_block_alloc.h"
#include "Message/text_printer.h"

#pragma thumb off

HeapBlock *RemoveHeapBlock(HeapBlock *block) {
    HeapBlock *neighbor = block->mPrev;
    BlockHeap *heap = block->mHeap;
    if (neighbor != NULL) {
        neighbor->mNext = block->mNext;
    }
    neighbor = block->mNext;
    if (neighbor != NULL) {
        neighbor->mPrev = block->mPrev;
    }
    if (heap->mHead == block) {
        heap->mHead = block->mNext;
    }
    if (heap->mTail == block) {
        heap->mTail = block->mPrev;
    }
    return block;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

static inline void InitHeapBlock(HeapBlock *block, u32 start, u32 size, HeapBlock *prevBlock, BlockHeap *heap) {
    block->mStart = start;
    block->mSize = size;
    block->mPrev = prevBlock;
    block->mNext = prevBlock != NULL ? prevBlock->mNext : heap->mHead;
    block->mHeap = heap;
}

// Reserves room in the lowest gap that is large enough and returns the new block, or NULL.
HeapBlock *AllocHeapBlockFromStart(BlockHeap *heap, HeapBlock *node, u32 size, u32 alignment) {
    HeapBlock *block;
    HeapBlock *nextBlock;
    u32 start;
    s32 space;
    start = heap->mStart;
    if (alignment != 0) {
        u32 pad = alignment - start % alignment;
        if (pad < alignment) {
            start += pad;
        }
    }
    block = heap->mHead;
    if (block == NULL) {
        space = heap->mEnd - start;
        if (space > 0 && space >= size) {
            block = NULL;
        } else {
            return NULL;
        }
    } else {
        space = block->mStart - start;
        if (space > 0 && space >= size) {
            block = NULL;
        } else {
            while (block != NULL) {
                start = block->mStart + block->mSize;
                if (alignment != 0) {
                    u32 pad = alignment - start % alignment;
                    if (pad < alignment) {
                        start += pad;
                    }
                }
                nextBlock = block->mNext;
                if (nextBlock != NULL) {
                    space = nextBlock->mStart - start;
                } else {
                    space = heap->mEnd - start;
                }
                if (space > 0 && space >= size) {
                    break;
                }
                block = nextBlock;
            }
            if (block == NULL) {
                return NULL;
            }
        }
    }
    if (node == NULL) {
        node = (HeapBlock *) ::operator new(20);
    } else {
        node = new (node) HeapBlock;
    }
    InitHeapBlock(node, start, size, block, heap);
    if (node->mPrev != NULL) {
        node->mPrev->mNext = node;
    } else {
        heap->mHead = node;
    }
    if (node->mNext != NULL) {
        node->mNext->mPrev = node;
    } else {
        heap->mTail = node;
    }
    return node;
}

// Reserves room in the highest gap that is large enough and returns the new block, or NULL.
HeapBlock *AllocHeapBlockFromEnd(BlockHeap *heap, HeapBlock *node, u32 size, u32 alignment) {
    HeapBlock *prevBlock;
    HeapBlock *block;
    HeapBlock *lowerBlock;
    u32 start;
    s32 space;
    start = heap->mEnd - size;
    if (alignment != 0) {
        start -= start % alignment;
    }
    if (heap->mHead == NULL) {
        space = start - heap->mStart;
        if (space >= 0) {
            prevBlock = NULL;
        } else {
            return NULL;
        }
    } else {
        block = heap->mTail;
        space = start - (block->mStart + block->mSize);
        if (space >= 0) {
            prevBlock = block;
        } else {
            while (block != NULL) {
                start = block->mStart - size;
                if (alignment != 0) {
                    start -= start % alignment;
                }
                lowerBlock = block->mPrev;
                if (lowerBlock != NULL) {
                    space = start - (lowerBlock->mStart + lowerBlock->mSize);
                } else {
                    space = start - heap->mStart;
                }
                if (space >= 0) {
                    prevBlock = lowerBlock;
                    break;
                }
                block = lowerBlock;
            }
            if (block == NULL) {
                return NULL;
            }
        }
    }
    if (node == NULL) {
        node = (HeapBlock *) ::operator new(20);
    } else {
        node = new (node) HeapBlock;
    }
    InitHeapBlock(node, start, size, prevBlock, heap);
    if (node->mPrev != NULL) {
        node->mPrev->mNext = node;
    } else {
        heap->mHead = node;
    }
    if (node->mNext != NULL) {
        node->mNext->mPrev = node;
    } else {
        heap->mTail = node;
    }
    return node;
}
#pragma thumb on

#pragma thumb off

void NopBlockHeap(BlockHeap *heap) {
    HeapBlock *block = heap->mHead;
    if (block != NULL) {
        do {
            block = block->mNext;
        } while (block != NULL);
    }
}
#pragma thumb on
