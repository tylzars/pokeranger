#pragma once

#include "types.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_02007558.h"
#include "main/code_020071b0.h"
#include "main/code_020b60f8.h"

struct Unk02007048D {
    /* 0x00 */ u16 *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk02007048C {
    /* 0x00 */ TexturePiece *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk02007048B {
    /* 0x00 */ AnimList *mUnk_00;
    /* 0x04 */ Unk02007048C *mUnk_04;
    /* 0x08 */ Unk02007048C *mUnk_08;
    /* 0x0c */ Unk02007048D *mUnk_0c;
};

struct Billboard : public ZSort {
    Billboard();
    Billboard(Unk02007048B *b);
    inline virtual ~Billboard();
    inline virtual Vec3 *vfunc_08();
    virtual void Draw();

    /* 0x030 */ Unk02007048B *mUnk_30;
    /* 0x034 */ TexturePiece *mUnk_34;
    /* 0x038 */ TexturePiece *mUnk_38;
    /* 0x03c */ Unk020b60f8 mUnk_3c;
    /* 0x048 */ s32 mUnk_48;
    /* 0x04c */ Vec3 mUnk_4c;
    /* 0x058 */ u32 mUnk_58;
    /* 0x05c */ u32 mUnk_5c;
    /* 0x060 */ u32 mUnk_60;
    /* 0x064 */ u32 mUnk_64;
    /* 0x068 */ u32 mUnk_68;
    /* 0x06c */ u32 mUnk_6c;
    /* 0x070 */ s32 mUnk_70;
    /* 0x074 */ s32 mUnk_74;
    /* 0x078 */ s32 mUnk_78;
    /* 0x07c */ s16 mUnk_7c;
    /* 0x07e */ s16 mUnk_7e;
    /* 0x080 */ s16 mUnk_80;
    /* 0x082 */ s16 mUnk_82;
    /* 0x084 */ u16 mUnk_84;
    /* 0x086 */ u8 mUnk_86;
    /* 0x087 */ u8 mUnk_87;
    /* 0x088 */ u16 mUnk_88;
    /* 0x08a */ u8 pad_08a[0x2];
    /* 0x08c */ Unk02007558 mUnk_8c;
    /* 0x0a0 */ u8 pad_0a0[0x200];
    /* 0x2a0 */ AnimPlayer mUnk_2a0;
};

void ResetBillboardAnim(Billboard *billboard);
void RestartBillboardAnim(Billboard *billboard);
