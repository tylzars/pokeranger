#include "main/code_02041724.h"
#include "main/code_020053c8.h"
#include "main/code_02003260.h"

#pragma thumb on

// Switches the animation and keeps the facing.
void Pokemon::SetAnimation(int animation) {
    int oldAnimation = mAnimation;
    int facing;
    if (animation != oldAnimation) {
        if (mAnimData4 != 0) {
            facing = mFacing;
            // In these two animations mFacing holds one of two sides, turned back here.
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
                        SetCharacterAnim(this, 0, TRUE);
                        SetCharacterObjDesc(this, 3);
                        break;
                    case 1:
                        SetCharacterAnim(this, 0, TRUE);
                        SetCharacterObjDesc(this, 4);
                        break;
                    case 2:
                        SetCharacterAnim(this, 1, TRUE);
                        SetCharacterObjDesc(this, 4);
                        break;
                    case 3:
                        SetCharacterAnim(this, 1, TRUE);
                        SetCharacterObjDesc(this, 3);
                        break;
                }
            } else {
                SetCharacterObjDesc(this, animation);
                SetCharacterAnim(this, facing, TRUE);
            }
        } else {
            SetCharacterObjDesc(this, animation);
        }
    }
}
