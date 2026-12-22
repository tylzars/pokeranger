#pragma once

#include "types.h"
#include "main/code_020b51f8.h"
#include "main/code_020b20b0.h"

// Counted reference to one VRAM block; mSource lets equal loads share it.
struct Unk020b5504B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ Unk020b5214B *mUnk_04;
    /* 08 */ Unk020b5504B *mUnk_08;
    /* 0c */ Unk020b5504B *mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

// Texture and palette VRAM; a released block is freed by the second update after its release.
class Unk020b5504 {
public:
    Unk020b5504();
    ~Unk020b5504();
    static void operator delete(void *a) {
        ::operator delete(a);
    }

    /* 0000 */ u32 mUnk_0000;
    /* 0004 */ u32 mUnk_0004;
    /* 0008 */ Unk020b5504B *mUnk_0008;
    /* 000c */ Unk020b5504B *mUnk_000c;
    /* 0010 */ Unk020b5504B *mUnk_0010;
    /* 0014 */ u8 pad_0014[0x2800];
    /* 2814 */ BlockHeap mUnk_2814;
    /* 2824 */ Unk020b51f8 mUnk_2824;
    /* 2830 */ u32 mUnk_2830;
    /* 2834 */ Unk020b51f8 mUnk_2834;
    /* 2840 */ u32 mUnk_2840;
};

void NopVramManagerHeaps(Unk020b5504 *manager);
void FreeDelayedVramRefs(Unk020b5504 *manager);
void func_020b55d0(Unk020b5504 *manager);
void func_020b5600(Unk020b5504 *manager, u32 textureSize, u32 paletteSize);

struct Unk020b5504B;

struct Unk020b567c {
    /* 0x0000 */ Unk020b5504B *mUnk_0000;
    /* 0x0004 */ Unk020b5504B *mUnk_0004;
    /* 0x0008 */ Unk020b5504B *mUnk_0008;
    /* 0x000c */ Unk020b5504B *mUnk_000c;
    /* 0x0010 */ u8 pad_0010[0x2804];
    /* 0x2814 */ BlockHeap mUnk_2814;
    /* 0x2824 */ BlockHeap mUnk_2824;
    /* 0x2834 */ BlockHeap mUnk_2834;
};

void ReleasePaletteRef(Unk020b567c *manager, Unk020b5504B *ref);

struct Unk020b5504B;

Unk020b5504B *func_020b56d0(Unk020b567c *manager, u32 size);
Unk020b5504B *func_020b578c(Unk020b567c *manager, u32 size);

struct Unk020b567c;
struct Unk020b5504B;

void ReleaseTextureRef(Unk020b567c *manager, Unk020b5504B *ref);

Unk020b5504B *func_020b589c(Unk020b567c *manager, u32 size);
Unk020b5504B *func_020b5958(Unk020b567c *manager, u32 size);
