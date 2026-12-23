#include "main/code_020353cc.h"
#include "main/code_0203fe78.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02041724.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_02021cc0.h"
#include "main/code_02035760.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

#pragma thumb on
// Wobble, then shrink the ring around the character
void Pokemon::UpdateShrinkRingState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mCapturable = 0;
            mHidden = 0;
            if ((mPokemonFlags & 0x10) == 0) {
                SetAnimation(0);
            }
            ClearCaptureBlockedFlag();
            StopEffects();
            mShrinkRingVisible = 1;
            mRingScale = 0x1000;
            mAngle = 0;
            s32 d = mBodyOffsetZ;
            mPivotX = mBodyOffsetX;
            mPivotY = d;
            mStateValue = 2;
            mStateExtraValue = 0;
            mStateTimer = 90;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                mAngle = 0;
                mStateTimer = 20;
                mStep = 10;
            } else {
                UpdateWobble();
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                Vec3 v;
                Vec3 *w = GetShapePosition();
                s32 e;
                s32 f;
                v.x = w->x;
                v.y = w->y;
                v.z = w->z;
                e = GetLineTypeValue();
                f = GetLineType();
                if (gMapMgr->mCurrentMap != 0 && gMapMgr->mCurrentMap->mCaptureLine != 0) {
                    SpawnCaptureLineTypeEffect(gMapMgr->mCurrentMap->mCaptureLine, (Unk02003260A *) this, &v, f, e);
                }
                mStep = 20;
            } else {
                mRingScale -= mRingScale / 20;
                if (mRingScale < 0) {
                    mRingScale = 0;
                }
            }
            break;
        case 20:
            mShrinkRingVisible = 0;
            SetCollisionEnabled(1);
            ResetCaptureCount();
            ResetActionFields();
            if (DoesVanish() != 0) {
                SpawnEffectPairBelow();
                if (mCanHide != 0) {
                    mHidden = 1;
                }
            }
            if (GetLineType() == 0) {
                SetState(73);
            } else if (TryStartActionState() == 0) {
                SetState(2);
            }
            break;
    }
}
#pragma thumb off
