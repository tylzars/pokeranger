#include "main/code_0201c424.h"
#include "main/code_0209dfa0.h"
#include "main/code_02018fcc.h"
#include "main/code_0209cfd4.h"
#include "main/code_02003260.h"
#include "main/code_0201950c.h"
#include "main/code_020346f0.h"
#include "main/code_0206fd84.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_020147d4.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"

#pragma thumb on

s32 ScriptThread::func_0209dfa0(s32 b) {
    switch (mUnk_34[mStackTop--]) {
        case 0: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            Unk0201c78c *d = data_020f18b8;
            d->mUnk_18 = x;
            d->mUnk_1c = y;
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 1: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18b8->mUnk_20 = x;
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 2: {
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            s32 x = mUnk_34[mStackTop--];
            s32 v = x > 0x1000 ? (r->mUnk_7cc[x - 0x1000].mUnk_00 == 0 ? 1 : 0) : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 3: {
            s32 x = mUnk_34[mStackTop--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            if (x > 0x1000) {
                r->mUnk_7cc[x - 0x1000].mUnk_00 = 0;
                func_0201950c(r);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 4: {
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            s32 x = mUnk_34[mStackTop--];
            s32 v = x > 0x1000 ? (r->mUnk_7cc[x - 0x1000].mUnk_00 == 1 ? 1 : 0) : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 5: {
            s32 x = mUnk_34[mStackTop--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            if (x > 0x1000) {
                r->mUnk_7cc[x - 0x1000].mUnk_00 = 1;
                func_0201950c(r);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 6: {
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            s32 x = mUnk_34[mStackTop--];
            s32 v = x > 0x1000 ? (r->mUnk_7cc[x - 0x1000].mUnk_00 == 2 ? 1 : 0) : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 7: {
            s32 x = mUnk_34[mStackTop--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            if (x > 0x1000) {
                r->mUnk_7cc[x - 0x1000].mUnk_00 = 2;
                func_0201950c(r);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 8: {
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            s32 x = mUnk_34[mStackTop--];
            s32 v = x > 0x1000 ? (r->mUnk_7cc[x - 0x1000].mUnk_00 == 3 ? 1 : 0) : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 9: {
            s32 x = mUnk_34[mStackTop--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            if (x > 0x1000) {
                r->mUnk_7cc[x - 0x1000].mUnk_00 = 3;
                func_0201950c(r);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 10: {
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            s32 x = mUnk_34[mStackTop--];
            s32 v = x > 0x1000 ? (r->mUnk_7cc[x - 0x1000].mUnk_00 == 4 ? 1 : 0) : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 11: {
            s32 x = mUnk_34[mStackTop--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            if (x > 0x1000) {
                r->mUnk_7cc[x - 0x1000].mUnk_00 = 4;
                func_0201950c(r);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 12: {
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            s32 x = mUnk_34[mStackTop--];
            s32 v = x > 0x1000 ? (r->mUnk_7cc[x - 0x1000].mUnk_00 == 5 ? 1 : 0) : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 13: {
            s32 x = mUnk_34[mStackTop--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            if (x > 0x1000) {
                r->mUnk_7cc[x - 0x1000].mUnk_00 = 5;
                if (x > 0x1000) {
                    r->mUnk_7cc[x - 0x1000].mUnk_01 = 1;
                    func_0201950c(r);
                }
                func_0201950c(r);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 14: {
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            s32 x = mUnk_34[mStackTop--];
            s32 v = x > 0x1000 ? (r->mUnk_7cc[x - 0x1000].mUnk_01 != 0 ? 1 : 0) : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 15: {
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            mUnk_34[++mStackTop] = func_02018fcc(r) != 0x1000 ? 1 : 0;
            break;
        }
        case 16:
            mUnk_34[++mStackTop] = 0;
            break;
        case 17:
            data_020f18c8->vfunc_3();
            mUnk_34[++mStackTop] = 0;
            break;
        case 18: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_4(mUnk_34[mStackTop--], x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 19: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_5(mUnk_34[mStackTop--], x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 20: {
            s32 x = mUnk_34[mStackTop--];
            if (b == 0) {
                data_020f18c8->vfunc_58(mPartyIndex, x);
                return 1;
            }
            if (data_020f18c8->vfunc_59(mPartyIndex) == 0) {
                return 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 21: {
            s32 x = mUnk_34[mStackTop--];
            s32 j = mStackTop--;
            Unk0201c78c *d = data_020f18b8;
            d->mUnk_24 = mUnk_34[j];
            d->mUnk_28 = x;
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 22:
            data_020f18c8->vfunc_6();
            mUnk_34[++mStackTop] = 0;
            break;
        default:
            mUnk_34[++mStackTop] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
