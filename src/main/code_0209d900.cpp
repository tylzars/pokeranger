#include "main/code_0209d900.h"
#include "main/code_02003260.h"
#include "main/code_0201f8d4.h"
#include "main/code_02007bc4.h"
#include "main/code_020148d4.h"
#include "main/code_02047210.h"
#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02092d04.h"
#include "main/code_020147d4.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_02001afc.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"

#pragma thumb on

s32 ScriptThread::func_0209d900(s32) {
    s32 v = mUnk_34[mStackTop--];
    Map *r = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mUnk_2f8;
    switch (v) {
        case 0:
            func_0204f90c(r, mUnk_34[mStackTop--]);
            mUnk_34[++mStackTop] = 0;
            break;
        case 1:
            func_0204f8cc(r, mUnk_34[mStackTop--]);
            mUnk_34[++mStackTop] = 0;
            break;
        case 2: {
            s32 x = mUnk_34[mStackTop--];
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->ResetFlowKindSpeed(x);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 3: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = r->mUnk_1ae0 != 0 ? r->mUnk_1ae0->GetFlowKindSpeed(x) : 0;
            if (y < 0) {
                y = -y;
            }
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->ResetFlowKindSpeed(y);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 4: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = r->mUnk_1ae0 != 0 ? r->mUnk_1ae0->GetFlowKindSpeed(x) : 0;
            if (y < 0) {
                y = -y;
            }
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->ResetFlowKindSpeed(y);
            }
            s32 z = -(r->mUnk_1ae0 != 0 ? r->mUnk_1ae0->GetFlowKindSpeed(x) : 0);
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->SetFlowKindSpeed(x, z);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 5: {
            s32 x = mUnk_34[mStackTop--];
            s32 z = -(r->mUnk_1ae0 != 0 ? r->mUnk_1ae0->GetFlowKindSpeed(x) : 0);
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->SetFlowKindSpeed(x, z);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 24: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->SetFlowKindSpeed(y, (x << 9) / 60);
            }
            break;
        }
        case 6: {
            s32 x = mUnk_34[mStackTop--];
            r->mUnk_1a1c = 2;
            r->mUnk_1a20 = x;
            func_0202017c(data_020f18c8, mPartyIndex, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 7: {
            s32 x = mUnk_34[mStackTop--];
            r->mUnk_1a1c = 1;
            r->mUnk_1a20 = x;
            func_02020150(data_020f18c8, mPartyIndex, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 8:
            r->mUnk_1a1c = 1;
            r->mUnk_1a20 = 30;
            func_02020130(data_020f18c8, 0);
            mUnk_34[++mStackTop] = 0;
            break;
        case 9: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = x != 0 ? 1 : 0;
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->SetDisabled(y);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 10: {
            s32 x = mUnk_34[mStackTop--];
            s32 j = mStackTop--;
            s32 f = x != 0 ? 1 : 0;
            func_02050318(r, mUnk_34[j], f);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 11:
            mUnk_34[++mStackTop] = func_020502bc(r, mUnk_34[mStackTop--]);
            break;
        case 12: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_18(mPartyIndex, mUnk_34[mStackTop--], x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 13:
            if (data_020f18c8->vfunc_63(mPartyIndex) != 0) {
                mUnk_34[++mStackTop] = 0;
                return 3;
            }
            return 1;
        case 14:
            mUnk_34[++mStackTop] = data_020f18c8->vfunc_63(mPartyIndex);
            break;
        case 15: {
            s32 x = mUnk_34[mStackTop--];
            func_0204fb34(r, x != 0 ? 1 : 0, 0, 0xffff);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 16: {
            u8 x = r->mUnk_1a2d;
            mUnk_34[++mStackTop] = x;
            break;
        }
        case 17:
            mUnk_34[++mStackTop] = func_0204f810(r, mUnk_34[mStackTop--]);
            break;
        case 18: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            s32 k = mStackTop--;
            s32 f = x != 0 ? 1 : 0;
            data_020f18c8->vfunc_16(mPartyIndex, mUnk_34[k], y, f);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 19: {
            s32 x = mUnk_34[mStackTop--];
            StartPartyMapColorFade(mPartyIndex, mUnk_34[mStackTop--], x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 20: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            Unk02003260A *o = func_02003758(gCharacterMgr, mUnk_34[mStackTop--]);
            if (o != 0) {
                data_020f18c8->vfunc_15(mPartyIndex, y, o, x != 0 ? 1 : 0, 0);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 21: {
            s32 x = mUnk_34[mStackTop--];
            switch (mUnk_34[mStackTop--]) {
                case 0:
                    if (r->mUnk_1ae0 != 0) {
                        r->mUnk_1ae0->ShowKiriWhite(x);
                    }
                    break;
                case 1:
                    if (r->mUnk_1ae0 != 0) {
                        r->mUnk_1ae0->ShowKiriBlack(x);
                    }
                    break;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 22: {
            s32 x = mUnk_34[mStackTop--];
            switch (mUnk_34[mStackTop--]) {
                case 0:
                    if (r->mUnk_1ae0 != 0) {
                        r->mUnk_1ae0->HideKiriWhite(x);
                    }
                    break;
                case 1:
                    if (r->mUnk_1ae0 != 0) {
                        r->mUnk_1ae0->HideKiriBlack(x);
                    }
                    break;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 23: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_13(mPartyIndex, mUnk_34[mStackTop--], x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 25: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            if (y == 1) {
                func_0204f930(r, 1, x);
                r->mUnk_1a1c = 2;
                r->mUnk_1a20 = x;
                StartSubFadeToBlack(data_020f18c8, x);
            } else {
                func_0204f930(r, 0, x);
                r->mUnk_1a1c = 1;
                r->mUnk_1a20 = x;
                FadeInSubScreen(data_020f18c8, x);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
    }
    return 3;
}

#pragma thumb off
