#include "main/code_02041624.h"
#include "main/code_020053c8.h"
#include "main/code_02003260.h"

#pragma thumb on

// Turns to a facing, changing the animation only when the picture for it differs.
void Pokemon::SetFacing(int facing) {
    int oldFacing = mFacing;
    // In two animations of some species, a facing is one of two sprite sets shown on one of two sides.
    if (mAnimData4 != 0) {
        if (mAnimation == 3) {
            switch (facing) {
                case 0:
                    if (oldFacing != 0) {
                        SetCharacterAnim(this, 0, TRUE);
                    }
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
                    if (oldFacing != 1) {
                        SetCharacterAnim(this, 1, TRUE);
                    }
                    break;
            }
        } else if (mAnimation == 4) {
            switch (facing) {
                case 0:
                    SetCharacterAnim(this, 0, TRUE);
                    SetCharacterObjDesc(this, 3);
                    break;
                case 1:
                    if (oldFacing != 0) {
                        SetCharacterAnim(this, 0, TRUE);
                    }
                    break;
                case 2:
                    if (oldFacing != 1) {
                        SetCharacterAnim(this, 1, TRUE);
                    }
                    break;
                case 3:
                    SetCharacterAnim(this, 1, TRUE);
                    SetCharacterObjDesc(this, 3);
                    break;
            }
        } else if (facing != oldFacing) {
            SetCharacterAnim(this, facing, TRUE);
        }
    } else if (facing != oldFacing) {
        SetCharacterAnim(this, facing, TRUE);
    }
}
