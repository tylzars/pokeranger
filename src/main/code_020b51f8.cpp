#include "main/code_020b51f8.h"
#include "main/code_020b20e8.h"
#include "main/code_02096248.h"

#pragma thumb off

Unk020b5214B *RemoveHeapBlock(Unk020b5214B *block) {
    Unk020b5214B *neighbor = block->mUnk_08;
    BlockHeap *heap = block->mUnk_10;
    if (neighbor != NULL) {
        neighbor->mUnk_0c = block->mUnk_0c;
    }
    neighbor = block->mUnk_0c;
    if (neighbor != NULL) {
        neighbor->mUnk_08 = block->mUnk_08;
    }
    if (heap->mHead == block) {
        heap->mHead = block->mUnk_0c;
    }
    if (heap->mTail == block) {
        heap->mTail = block->mUnk_08;
    }
    return block;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

static inline void InitHeapBlock(Unk020b5214B *block, u32 start, u32 size, Unk020b5214B *prevBlock, BlockHeap *heap) {
    block->mUnk_00 = start;
    block->mUnk_04 = size;
    block->mUnk_08 = prevBlock;
    block->mUnk_0c = prevBlock != NULL ? prevBlock->mUnk_0c : heap->mHead;
    block->mUnk_10 = heap;
}

Unk020b5214B *AllocHeapBlockFromStart(BlockHeap *heap, Unk020b5214B *node, u32 size, u32 alignment) {
    Unk020b5214B *block;
    Unk020b5214B *nextBlock;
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
        if (space > 0 && (u32) space >= size) {
            block = NULL;
        } else {
            return NULL;
        }
    } else {
        space = block->mUnk_00 - start;
        if (space > 0 && (u32) space >= size) {
            block = NULL;
        } else {
            while (block != NULL) {
                start = block->mUnk_00 + block->mUnk_04;
                if (alignment != 0) {
                    u32 pad = alignment - start % alignment;
                    if (pad < alignment) {
                        start += pad;
                    }
                }
                nextBlock = block->mUnk_0c;
                if (nextBlock != NULL) {
                    space = nextBlock->mUnk_00 - start;
                } else {
                    space = heap->mEnd - start;
                }
                if (space > 0 && (u32) space >= size) {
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
        node = (Unk020b5214B *) ::operator new(20);
    } else {
        node = new (node) Unk020b5214B;
    }
    InitHeapBlock(node, start, size, block, heap);
    if (node->mUnk_08 != NULL) {
        node->mUnk_08->mUnk_0c = node;
    } else {
        heap->mHead = node;
    }
    if (node->mUnk_0c != NULL) {
        node->mUnk_0c->mUnk_08 = node;
    } else {
        heap->mTail = node;
    }
    return node;
}

Unk020b5214B *AllocHeapBlockFromEnd(BlockHeap *heap, Unk020b5214B *node, u32 size, u32 alignment) {
    Unk020b5214B *prevBlock;
    Unk020b5214B *block;
    Unk020b5214B *lowerBlock;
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
        space = start - (block->mUnk_00 + block->mUnk_04);
        if (space >= 0) {
            prevBlock = block;
        } else {
            while (block != NULL) {
                start = block->mUnk_00 - size;
                if (alignment != 0) {
                    start -= start % alignment;
                }
                lowerBlock = block->mUnk_08;
                if (lowerBlock != NULL) {
                    space = start - (lowerBlock->mUnk_00 + lowerBlock->mUnk_04);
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
        node = (Unk020b5214B *) ::operator new(20);
    } else {
        node = new (node) Unk020b5214B;
    }
    InitHeapBlock(node, start, size, prevBlock, heap);
    if (node->mUnk_08 != NULL) {
        node->mUnk_08->mUnk_0c = node;
    } else {
        heap->mHead = node;
    }
    if (node->mUnk_0c != NULL) {
        node->mUnk_0c->mUnk_08 = node;
    } else {
        heap->mTail = node;
    }
    return node;
}
#pragma thumb on

#pragma thumb off

void NopBlockHeap(Unk020b51f8 *heap) {
    HeapBlockView *block = heap->mUnk_08;
    if (block != NULL) {
        do {
            block = block->mNext;
        } while (block != NULL);
    }
}
#pragma thumb on
