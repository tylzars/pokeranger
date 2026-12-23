#include "main/code_0203ea1c.h"
#include "main/code_0203f224.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02043054.h"
#include "main/code_020655e0.h"
#include "main/code_02065658.h"
#include "main/code_02065688.h"
#include "main/code_020656a4.h"
#include "main/code_020b132c.h"
#include "main/code_02041a8c.h"
#include "main/code_02041a04.h"
#include "main/code_02041954.h"
#include "main/code_0204186c.h"

// Applies the flags of an object that hit this one and enters the matching state.
void UnkStruct_020346f0::func_0203ea1c(u32 b, Unk020655e0 *c) {
    u8 f = mUnk_66a;
    s32 v = 0;
    u16 g = mState;
    s32 h1;
    s32 h2;
    s32 h3;
    s32 h4;
    s32 h5;
    s32 h6;
    s32 h7;
    s32 h8;
    s32 h9;
    s32 h10;
    Vec3 t1;
    Vec3 t2;
    Vec3 t3;
    Vec3 t4;
    Vec3 t5;
    Vec3 t6;
    Vec3 t7;
    Vec3 *w;
    Vec3 d;
    switch (b & 0x67ffff) {
        case 0x400: {
            s32 h = func_0203f224(14);
            if (f == 0 && h != 0 && g != 69) {
                func_0203e94c();
                mUnk_710 = h;
                mUnk_2be = 0;
                SetState(74);
            }
            break;
        }

        case 0x2: {
            if (mUnk_677 != 0) {
                break;
            }
            h8 = func_0203f224(9);
            if (f != 0 || h8 == 0) {
                break;
            }
            if (g == 57 || g == 58 || g == 69) {
                if (c != 0 && IsHitEffectKept(c) == 0) {
                    RequestHitEffectFinish(c);
                }
                break;
            }
            func_0203e94c();
            if (c != 0) {
                h8 += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = h8;
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            mUnk_2be = 0;
            StartHopHitState(c->mUnk_46);
            break;
        }

        case 0x10: {
            if (mUnk_623 != 0) {
                break;
            }
            if (vfunc_76()->y > 0) {
                break;
            }
            h7 = func_0203f224(12);
            if (f != 0 || h7 == 0) {
                break;
            }
            if (g == 60) {
                if (c != 0 && IsHitEffectKept(c) == 0) {
                    RequestHitEffectFinish(c);
                }
                break;
            }
            func_0203e94c();
            if (c != 0) {
                h7 += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = h7;
            if (c != 0) {
                t2 = c->mUnk_00;
                func_02041a8c(&t2);
            }
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            mUnk_2be = 0;
            SetState(60);
            break;
        }

        case 0x100: {
            if (mUnk_623 != 0) {
                break;
            }
            if (vfunc_76()->y > 0) {
                break;
            }
            h6 = func_0203f224(3);
            if (f != 0 || h6 == 0) {
                break;
            }
            if (g == 61) {
                if (c != 0 && IsHitEffectKept(c) == 0) {
                    RequestHitEffectFinish(c);
                }
                break;
            }
            func_0203e94c();
            if (c != 0) {
                h6 += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = h6;
            if (c != 0) {
                t3 = c->mUnk_00;
                func_02041a04(&t3);
            }
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            mUnk_2be = 0;
            SetState(61);
            break;
        }

        case 0x800: {
            h5 = func_0203f224(5);
            if (f != 0 || h5 == 0) {
                break;
            }
            if (g == 63) {
                if (c != 0 && IsHitEffectKept(c) == 0) {
                    RequestHitEffectFinish(c);
                }
                break;
            }
            func_0203e94c();
            if (c != 0) {
                h5 += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = h5;
            if (c != 0) {
                func_020418e0(1);
            }
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            mUnk_2be = 0;
            SetState(63);
            break;
        }

        case 0x1000: {
            h4 = func_0203f224(6);
            if (f != 0 || h4 == 0) {
                break;
            }
            if (g == 59) {
                if (c != 0 && IsHitEffectKept(c) == 0) {
                    RequestHitEffectFinish(c);
                }
                break;
            }
            func_0203e94c();
            if (c != 0) {
                h4 += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = h4;
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            if (c != 0) {
                w = (Vec3 *) (&c->mUnk_0c);
                t1 = *w;
                func_020b144c(&mUnk_6b0, &t1);
                mUnk_2be = 0;
                SetState(59);
            }
            break;
        }

        case 0x4: {
            h9 = func_0203f224(10);
            if (f != 0 || h9 == 0 || c == 0) {
                break;
            }
            if (GetHitEffectId(c) != 0x157) {
                if (IsHitEffectKept(c) == 0) {
                    RequestHitEffectFinish(c);
                }
                break;
            }
            if (g == 67 || g == 69) {
                break;
            }
            mUnk_714 = c->mUnk_34->mUnk_2e8;
            if (mUnk_714 >= 0x1000) {
                func_0203e94c();
                mUnk_710 = h9 + GetHitEffectBonus(c) / 10;
                StopHitEffect(c);
                mUnk_2be = 0;
                SetState(67);
            } else {
                RequestHitEffectFinish(c);
            }
            break;
        }

        case 0x200: {
            if (g == 68) {
                break;
            }
            h10 = func_0203f224(4);
            if (f != 0 || h10 == 0 || g == 69 || c == 0) {
                break;
            }
            func_0203e94c();
            mUnk_710 = h10 + GetHitEffectBonus(c) / 10;
            if (IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            w = (Vec3 *) (&c->mUnk_0c);
            d = *w;
            t5 = d;
            t4 = *func_020b1344(&t5, 0x4000);
            func_020b144c(&mUnk_6b0, &t4);
            mUnk_2be = 0;
            SetState(68);
            break;
        }

        case 0x20: {
            if (mUnk_676 != 0) {
                break;
            }
            if (mUnk_623 != 0) {
                break;
            }
            if (vfunc_76()->y > 0) {
                break;
            }
            h3 = func_0203f224(13);
            if (f != 0 || h3 == 0) {
                break;
            }
            if (g == 69) {
                mUnk_659 = 1;
                break;
            }
            mUnk_659 = 1;
            func_0203e94c();
            if (c != 0) {
                h3 += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = h3;
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            w = &mUnk_3b4;
            t6 = *w;
            func_020b144c(&mUnk_6b0, &t6);
            mUnk_2be = 0;
            SetState(69);
            break;
        }

        case 0x80: {
            h2 = func_0203f224(2);
            if (f != 0 || h2 == 0) {
                break;
            }
            if (g == 64) {
                if (c != 0 && IsHitEffectKept(c) == 0) {
                    RequestHitEffectFinish(c);
                }
                break;
            }
            func_0203e94c();
            if (c != 0) {
                h2 += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = h2;
            if (c != 0) {
                t7 = c->mUnk_00;
                func_02041954(&t7);
            }
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            mUnk_2be = 0;
            SetState(64);
            break;
        }

        case 0x2000: {
            h1 = func_0203f224(7);
            if (f != 0 || h1 == 0) {
                break;
            }
            if (g == 62) {
                if (c != 0 && IsHitEffectKept(c) == 0) {
                    RequestHitEffectFinish(c);
                }
                break;
            }
            func_0203e94c();
            if (c != 0) {
                h1 += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = h1;
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            mUnk_2be = 0;
            SetState(62);
            break;
        }

        case 0x8:

        case 0x20000:

        case 0x40000:
            switch (b & 0x67ffff) {
                case 8:
                    v = func_0203f224(11);
                    break;

                case 0x20000:
                    v = func_0203f224(17);
                    break;

                case 0x40000:
                    v = func_0203f224(18);
                    break;
            }

            if (f != 0 || v == 0) {
                break;
            }
            func_0203e94c();
            if (c != 0) {
                v += GetHitEffectBonus(c) / 10;
            }
            mUnk_710 = v;
            if (c != 0 && IsHitEffectKept(c) == 0) {
                RequestHitEffectFinish(c);
            }
            mUnk_2be = 0;
            SetState(71);
            break;

        default:
            v = func_0203f224(0);
            if (f != 0 || v == 0) {
                if (c != 0 && IsHitEffectKept(c) == 0) {
                    StopHitEffect(c);
                }
            } else if (g != 69 && g != 90) {
                func_0203e94c();
                mUnk_2be = 0;
                SetState(90);
            }
            break;
    }
}
