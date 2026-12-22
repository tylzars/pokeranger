#include "main/code_020b5504.h"
#include "main/code_020b51f8.h"
#include "main/code_020b62ac.h"

#pragma thumb off

Unk020b5504B *func_020b5958(Unk020b567c *manager, u32 size) {
    Unk020b5214B *node = manager->mUnk_2814.mHead;
    Unk020b5214B *block;
    Unk020b5504B *ref;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromStart(&manager->mUnk_2824, node, size, 16);
    if (block == NULL) {
        AllocHeapBlockFromStart(&manager->mUnk_2814, node, 1, 1);
        return NULL;
    }
    ref = manager->mUnk_0008;
    manager->mUnk_0008 = ref->mUnk_0c;
    if (manager->mUnk_0008 != NULL) {
        manager->mUnk_0008->mUnk_08 = NULL;
    }
    InitVramRef(ref, block);
    ref->mUnk_0c = manager->mUnk_0000;
    if (manager->mUnk_0000 != NULL) {
        manager->mUnk_0000->mUnk_08 = ref;
    }
    ref->mUnk_08 = NULL;
    manager->mUnk_0000 = ref;
    return ref;
}

Unk020b5504B *func_020b589c(Unk020b567c *manager, u32 size) {
    Unk020b5214B *node = manager->mUnk_2814.mHead;
    Unk020b5214B *block;
    Unk020b5504B *ref;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromEnd(&manager->mUnk_2824, node, size, 16);
    if (block == NULL) {
        AllocHeapBlockFromStart(&manager->mUnk_2814, node, 1, 1);
        return NULL;
    }
    ref = manager->mUnk_0008;
    manager->mUnk_0008 = ref->mUnk_0c;
    if (manager->mUnk_0008 != NULL) {
        manager->mUnk_0008->mUnk_08 = NULL;
    }
    InitVramRef(ref, block);
    ref->mUnk_0c = manager->mUnk_0000;
    if (manager->mUnk_0000 != NULL) {
        manager->mUnk_0000->mUnk_08 = ref;
    }
    ref->mUnk_08 = NULL;
    manager->mUnk_0000 = ref;
    return ref;
}
#pragma thumb on

#pragma thumb off

void ReleaseTextureRef(Unk020b567c *manager, Unk020b5504B *ref) {
    Unk020b5504B *neighbor = ref->mUnk_0c;
    if (neighbor != NULL) {
        neighbor->mUnk_08 = ref->mUnk_08;
    }
    neighbor = ref->mUnk_08;
    if (neighbor != NULL) {
        neighbor->mUnk_0c = ref->mUnk_0c;
    }
    if (manager->mUnk_0000 == ref) {
        manager->mUnk_0000 = ref->mUnk_0c;
    }
    ref->mUnk_0c = manager->mUnk_000c;
    if (ref->mUnk_0c != NULL) {
        ref->mUnk_0c->mUnk_08 = ref;
    }
    ref->mUnk_08 = NULL;
    manager->mUnk_000c = ref;
}
#pragma thumb on

#pragma thumb off

Unk020b5504B *func_020b578c(Unk020b567c *manager, u32 size) {
    Unk020b5214B *node = manager->mUnk_2814.mHead;
    Unk020b5214B *block;
    Unk020b5504B *ref;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromStart(&manager->mUnk_2834, node, size, 16);
    if (block == NULL) {
        AllocHeapBlockFromStart(&manager->mUnk_2814, node, 1, 1);
        return NULL;
    }
    ref = manager->mUnk_0008;
    manager->mUnk_0008 = ref->mUnk_0c;
    if (manager->mUnk_0008 != NULL) {
        manager->mUnk_0008->mUnk_08 = NULL;
    }
    InitVramRef(ref, block);
    ref->mUnk_0c = manager->mUnk_0004;
    if (manager->mUnk_0004 != NULL) {
        manager->mUnk_0004->mUnk_08 = ref;
    }
    ref->mUnk_08 = NULL;
    manager->mUnk_0004 = ref;
    return ref;
}

Unk020b5504B *func_020b56d0(Unk020b567c *manager, u32 size) {
    Unk020b5214B *node = manager->mUnk_2814.mHead;
    Unk020b5214B *block;
    Unk020b5504B *ref;

    if (node == NULL) {
        return NULL;
    }
    RemoveHeapBlock(node);
    block = AllocHeapBlockFromEnd(&manager->mUnk_2834, node, size, 16);
    if (block == NULL) {
        AllocHeapBlockFromStart(&manager->mUnk_2814, node, 1, 1);
        return NULL;
    }
    ref = manager->mUnk_0008;
    manager->mUnk_0008 = ref->mUnk_0c;
    if (manager->mUnk_0008 != NULL) {
        manager->mUnk_0008->mUnk_08 = NULL;
    }
    InitVramRef(ref, block);
    ref->mUnk_0c = manager->mUnk_0004;
    if (manager->mUnk_0004 != NULL) {
        manager->mUnk_0004->mUnk_08 = ref;
    }
    ref->mUnk_08 = NULL;
    manager->mUnk_0004 = ref;
    return ref;
}
#pragma thumb on

#pragma thumb off

void ReleasePaletteRef(Unk020b567c *manager, Unk020b5504B *ref) {
    Unk020b5504B *neighbor = ref->mUnk_0c;
    if (neighbor != NULL) {
        neighbor->mUnk_08 = ref->mUnk_08;
    }
    neighbor = ref->mUnk_08;
    if (neighbor != NULL) {
        neighbor->mUnk_0c = ref->mUnk_0c;
    }
    if (manager->mUnk_0004 == ref) {
        manager->mUnk_0004 = ref->mUnk_0c;
    }
    ref->mUnk_0c = manager->mUnk_000c;
    if (ref->mUnk_0c != NULL) {
        ref->mUnk_0c->mUnk_08 = ref;
    }
    ref->mUnk_08 = NULL;
    manager->mUnk_000c = ref;
}
#pragma thumb on

#pragma thumb off

void func_020b5600(Unk020b5504 *manager, u32 textureSize, u32 paletteSize) {
    func_020b55d0(manager);
    if (manager->mUnk_2824.mUnk_08 != NULL) {
        NopBlockHeap(&manager->mUnk_2824);
    }
    manager->mUnk_2824.mUnk_00 = 16;
    manager->mUnk_2824.mUnk_04 = textureSize;
    if (manager->mUnk_2834.mUnk_08 != NULL) {
        NopBlockHeap(&manager->mUnk_2834);
    }
    manager->mUnk_2834.mUnk_00 = 16;
    manager->mUnk_2834.mUnk_04 = paletteSize;
    NopVramManagerHeaps(manager);
}

void func_020b55d0(Unk020b5504 *manager) {
    while (manager->mUnk_000c != NULL || manager->mUnk_0010 != NULL) {
        FreeDelayedVramRefs(manager);
    }
}

void FreeDelayedVramRefs(Unk020b5504 *manager) {
    Unk020b5504B *ref;
    Unk020b5504B *nextRef;
    ref = manager->mUnk_0010;
    if (ref != NULL) {
        do {
            nextRef = ref->mUnk_0c;
            if (ref->mUnk_04 != NULL) {
                RemoveHeapBlock(ref->mUnk_04);
                AllocHeapBlockFromStart(&manager->mUnk_2814, ref->mUnk_04, 1, 1);
            }
            InitVramRef(ref, NULL);
            ref->mUnk_0c = manager->mUnk_0008;
            if (manager->mUnk_0008 != NULL) {
                manager->mUnk_0008->mUnk_08 = ref;
            }
            ref->mUnk_08 = NULL;
            manager->mUnk_0008 = ref;
            ref = nextRef;
        } while (nextRef != NULL);
    }
    manager->mUnk_0010 = manager->mUnk_000c;
    manager->mUnk_000c = NULL;
}

void NopVramManagerHeaps(Unk020b5504 *manager) {
    NopBlockHeap(&manager->mUnk_2824);
    NopBlockHeap(&manager->mUnk_2834);
}
#pragma thumb on
