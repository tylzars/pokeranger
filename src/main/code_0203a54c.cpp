#include "main/code_0203a54c.h"
#include "main/code_02041714.h"

void Pokemon::SetState11Animation() {
    switch (GetAnimation()) {
        case 8:
            SetAnimation(3);
            break;
        case 3:
            if (mMoveKind == 36 && mStandAttack1Desc != 0) {
                SetAnimation(8);
            }
            break;
        default:
            if (mStandAttack1Desc != 0) {
                SetAnimation(8);
            } else {
                SetAnimation(3);
            }
            break;
    }
}
