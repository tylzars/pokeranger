#include "main/code_02041724.h"
#include "main/code_020053c8.h"
#include "main/code_02003260.h"

#pragma thumb on

void UnkStruct_020346f0::SetAnimation(int animation) {
    int oldAnimation = mAnimation;
    int facing;
    if (animation != oldAnimation) {
        if (mUnk_4cc != 0) {
            facing = mFacing;
            if (oldAnimation == 3) {
                if (facing == 0) {
                    facing = 0;
                } else {
                    facing = 3;
                }
            } else if (oldAnimation == 4) {
                if (facing == 0) {
                    facing = 1;
                } else {
                    facing = 2;
                }
            }
            if (animation == 3) {
                switch (facing) {
                    case 0:
                        func_02003d04((Unk02003260A *) this, 0, 1);
                        func_020053c8((UnkStruct_020053c8 *) this, 3);
                        break;
                    case 1:
                        func_02003d04((Unk02003260A *) this, 0, 1);
                        func_020053c8((UnkStruct_020053c8 *) this, 4);
                        break;
                    case 2:
                        func_02003d04((Unk02003260A *) this, 1, 1);
                        func_020053c8((UnkStruct_020053c8 *) this, 4);
                        break;
                    case 3:
                        func_02003d04((Unk02003260A *) this, 1, 1);
                        func_020053c8((UnkStruct_020053c8 *) this, 3);
                        break;
                }
            } else {
                func_020053c8((UnkStruct_020053c8 *) this, animation);
                func_02003d04((Unk02003260A *) this, facing, 1);
            }
        } else {
            func_020053c8((UnkStruct_020053c8 *) this, animation);
        }
    }
}
