#include "main/code_02041724.h"
#include "main/code_020053c8.h"
#include "main/code_02003260.h"

#pragma thumb on

void Pokemon::SetAnimation(int animation) {
    int oldAnimation = mAnimation;
    int facing;
    if (animation != oldAnimation) {
        if (mAnimData4 != 0) {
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
                        SetCharacterObjDesc((Character *) this, 3);
                        break;
                    case 1:
                        func_02003d04((Unk02003260A *) this, 0, 1);
                        SetCharacterObjDesc((Character *) this, 4);
                        break;
                    case 2:
                        func_02003d04((Unk02003260A *) this, 1, 1);
                        SetCharacterObjDesc((Character *) this, 4);
                        break;
                    case 3:
                        func_02003d04((Unk02003260A *) this, 1, 1);
                        SetCharacterObjDesc((Character *) this, 3);
                        break;
                }
            } else {
                SetCharacterObjDesc((Character *) this, animation);
                func_02003d04((Unk02003260A *) this, facing, 1);
            }
        } else {
            SetCharacterObjDesc((Character *) this, animation);
        }
    }
}
