#include "main/code_020353cc.h"
#include "main/code_0203fe78.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02041724.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_02027080.h"
#include "main/code_02035760.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"

#pragma thumb on
void UnkStruct_020346f0::func_020353cc(Vec3 *b) {
    switch (mStep) {
        case 0:
            mUnk_628 = 0;
            mHidden = 0;
            if ((mPokemonFlags & 0x10) == 0) {
                SetAnimation(0);
            }
            ClearCaptureBlockedFlag();
            StopEffects();
            mUnk_634 = 1;
            mUnk_62e = 0x1000;
            mUnk_88 = 0;
            s32 d = mUnk_3b0;
            mUnk_84 = mUnk_3a8;
            mUnk_86 = d;
            mStateValue = 2;
            mUnk_714 = 0;
            mStateTimer = 90;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                mUnk_88 = 0;
                mStateTimer = 20;
                mStep = 10;
            } else {
                func_020355a4();
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                Vec3 v;
                Vec3 *w = vfunc_80();
                s32 e;
                s32 f;
                v.x = w->x;
                v.y = w->y;
                v.z = w->z;
                e = vfunc_34();
                f = vfunc_33();
                if (data_020f44bc->mUnk_6f2c != 0 && data_020f44bc->mUnk_6f2c->mUnk_19e8 != 0) {
                    func_02027080(data_020f44bc->mUnk_6f2c->mUnk_19e8, (Unk02003260A *) this, &v, f, e);
                }
                mStep = 20;
            } else {
                mUnk_62e -= mUnk_62e / 20;
                if (mUnk_62e < 0) {
                    mUnk_62e = 0;
                }
            }
            break;
        case 20:
            mUnk_634 = 0;
            SetCollisionEnabled(1);
            ResetCaptureCount();
            ResetActionFields();
            if (DoesVanish() != 0) {
                SpawnEffectPairBelow();
                if (mUnk_626 != 0) {
                    mHidden = 1;
                }
            }
            if (vfunc_33() == 0) {
                SetState(73);
            } else if (TryStartActionState() == 0) {
                SetState(2);
            }
            break;
    }
}
#pragma thumb off
