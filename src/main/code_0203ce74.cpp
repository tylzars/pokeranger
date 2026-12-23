#include "main/code_0203ce74.h"
#include "main/code_02015cb4.h"
#include "main/code_02007010.h"
#include "main/code_0203f27c.h"
#include "main/code_02005008.h"
#include "main/code_02004f14.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0205f51c.h"
#include "main/code_0203bfa4.h"
#include "main/code_02041ce8.h"
#include "main/code_02041724.h"
#include "main/code_02041584.h"
#include "main/code_0203fd6c.h"
#include "main/code_020414fc.h"
#include "main/code_02042b98.h"
#include "main/code_02042d84.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"
#include "main/code_0204307c.h"
#include "main/code_020448bc.h"
#include "main/code_0206bd20.h"
#include "fixed_vector_math.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

#pragma thumb on

void func_0203d5fc(UnkStruct_020346f0 *a) {
    s32 b = a->mUnk_680 - 1;
    a->mUnk_680 = b;
    if (b == 0) {
        func_0203d5c4(a);
    }
}

void func_0203d5c4(UnkStruct_020346f0 *a) {
    if (a->GetIdleAction() == 9) {
        StopEffectByIdOwner(&a->mUnk_2f8->mUnk_19b0, a->GetIdleActionValue(), (s32) a);
    }
    a->mUnk_680 = 0;
}

int func_0203d5a4(UnkStruct_020346f0 *a) {
    if (a->GetIdleAction() == 9 && (s32) a->mUnk_680 > 0) {
        return 1;
    }
    return 0;
}

int func_0203d56c(UnkStruct_020346f0 *a) {
    a->mUnk_65e = 0;
    a->mUnk_621++;
    if (a->mUnk_622 != 0) {
        return func_0203d4f4(a);
    }
    return func_0203d1ec(a);
}

int func_0203d4f4(UnkStruct_020346f0 *a) {
    switch (a->mState) {
        case 15:
        case 16:
        case 17:
        case 32:
        case 75:
            return 1;
    }
    if (a->mMoveKind == 26) {
        a->SetAnimation(5);
        a->SetState(2);
    } else {
        a->func_02041584();
        a->SetState(2);
    }
    a->mHeading = a->GetPlayerHeading();
    a->FaceHeading();
    return 1;
}

int func_0203d1ec(UnkStruct_020346f0 *a) {
    a->mUnk_620++;
    if (a->mUnk_61c != 0) {
        a->mUnk_61c--;
    }
    if (a->mUnk_67e != 0) {
        a->mUnk_67e--;
        u32 b = a->mUnk_67e;
        if (b == 0) {
            if (*(s32 *) &a->mUnk_4a8 & 8) {
                a->mUnk_4a8 &= ~8;
                func_02005008((Unk02003260A *) a, 0);
            }
            if (*(s32 *) &a->mUnk_4a8 & 2) {
                a->mUnk_4a8 &= ~2;
            }
            if (*(s32 *) &a->mUnk_4a8 & 4) {
                a->mUnk_4a8 &= ~4;
                func_02004f14((Unk02003260A *) a, 0);
            }
            if (*(s32 *) &a->mUnk_4a8 & 0x800) {
                a->mUnk_4a8 &= 0xfffff7ff;
            }
        } else {
            if ((a->mUnk_4a8 & 2) && (b & 31) == 0) {
                a->func_02041ce8();
            }
            if (a->mUnk_4a8 & 4) {
                if ((s32) a->mUnk_682 < 10) {
                    if ((s32) * (const u16 *) &a->mUnk_682 < 10) {
                        a->mUnk_682 = 10;
                    }
                }
            }
        }
    }
    if (a->mUnk_6f0 != 0) {
        a->mUnk_6f0--;
        if (a->mUnk_6f0 == 0) {
            a->mUnk_6f3 = 1;
        }
    }
    if (a->mSmoothTurnTimer != 0) {
        a->mSmoothTurnTimer--;
    }
    a->mPositionHistory[a->mHistoryIndex] = *a->vfunc_76();
    a->mHistoryIndex++;
    if (a->mHistoryIndex >= 41) {
        a->mHistoryIndex = 0;
    }
    if (a->mUnk_6f5 == 0 && func_0203cc28(a) == 0) {
        a->mUnk_6f5 = 1;
    }
    if (a->mKind == 2) {
        if (a->mUnk_2f8->vfunc_42() != 0) {
            if (a->mUnk_686 != 0) {
                a->mUnk_686--;
            }
        }
        if (a->mUnk_686 < 0x258 && a->func_02042b98() != 0) {
            switch (a->mState) {
                case 44:
                case 45:
                case 54:
                case 92:
                    break;
                default:
                    if ((a->mUnk_620 & 31) == 0) {
                        if (data_020f18c8->vfunc_24(0) == 0) {
                            a->SpawnTimeLimitEffect();
                        }
                    }
                    break;
            }
        }
        if (a->mUnk_632 != 0) {
            if (a->mUnk_630 != 0) {
                a->mUnk_630--;
            }
        }
        if (a->mUnk_63d != 0) {
            if (a->mUnk_63a < 0x270f) {
                a->mUnk_63a++;
            }
        } else {
            a->mUnk_63a = 0;
        }
        func_0203cd98(a);
        if (a->mUnk_636 == 0) {
            if (a->mUnk_639 != 0) {
                a->func_0203fbd8();
            } else if (a->mUnk_640 == 1) {
                a->func_0203fb9c();
            }
        }
        if (a->mUnk_676 != 0) {
            a->mUnk_676--;
        }
        if (a->mUnk_677 != 0) {
            a->mUnk_677--;
        }
        if (a->mIdleActionTimer != 0) {
            a->mIdleActionTimer--;
        }
    } else if (a->mKind == 1) {
        func_0203cf30(a);
        if (a->mUnk_66e == 0 && func_0203ce74(a) != 0) {
            return 1;
        }
    }
    if (a->mUnk_67a != 0) {
        a->mUnk_67a--;
    }
    return 0;
}

void func_0203cf30(UnkStruct_020346f0 *a) {
    s32 b = a->vfunc_13();
    s32 c = a->vfunc_99();
    Vec3 *d = &a->mUnk_694;
    s32 e = func_020448bc(b);
    s32 f;
    s32 g;
    if (e < 3 || func_02044920() < 45 ||
        ((a->mUnk_2f8->mUnk_1a68 != 0) ? ((a->mUnk_2f8->mUnk_1a68->mUnk_15 != 0) ? (1) : (0)) : (0)) != 0) {
        a->mUnk_662 = 1;
        a->mUnk_663 = 0;
        a->mUnk_664 = 0;
        a->func_0204462c(b, c, d);
        return;
    }
    if (data_020f18ac->mUnk_60dc[b].func_020161f4(c) == 0) {
        return;
    }
    if (data_020f18ac->mUnk_60dc[b].func_02016144(c) != 0) {
        return;
    }
    a->mUnk_662 = 0;
    if (a->mUnk_663 != 0) {
        return;
    }
    a->mUnk_663 = 1;
    *d = *func_02044934();
    if (e == 3) {
        switch (c) {
            case 1:
                f = 0x1922;
                break;

            case 2:
                f = 0x4b66;
                break;
        }

    } else {
        f = func_0204487c(0x6488 / (e - 1) * (c - 1));
    }
    if (f >= 0) {
        g = data_020df688[(((f << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        g = -data_020df688[(((-f << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    d->x += g * 0x1400 >> 12;
    d->z += data_020df688[(((((f < 0) ? (-f) : (f)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1400 >> 12;
    for (s32 h = 0; h < e; h++) {
        if (f >= 0) {
            g = *((s16 *) ((u8 *) data_020df688 + (((f << 16) / 0x6488 & 0xffff) >> 4) * 4));
        } else {
            g = -*((s16 *) ((u8 *) data_020df688 + (((-f << 16) / 0x6488 & 0xffff) >> 4) * 4));
        }
        d->x += g * 0xa00 >> 12;
        d->z += data_020df688[(((((f < 0) ? (-f) : (f)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0xa00 >> 12;
        if (a->IsBlockedPosition(d) != 0) {
            if (h <= 2) {
                a->mUnk_662 = 1;
                a->func_0204462c(b, c, d);
                return;
            }
            if (f >= 0) {
                g = *((s16 *) ((s32) data_020df688 + (((f << 16) / 0x6488 & 0xffff) >> 4) * 4));
            } else {
                g = -*((s16 *) ((s32) data_020df688 + (((-f << 16) / 0x6488 & 0xffff) >> 4) * 4));
            }
            d->x -= g * 0xa00 >> 12;
            d->z -= data_020df688[(((((f < 0) ? (-f) : (f)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0xa00 >> 12;
            return;
        }
    }
}

int func_0203ce74(UnkStruct_020346f0 *a) {
    s32 f;
    if (a->func_020043d8() == 0) {
        int b = a->vfunc_13();
        s32 c = a->vfunc_99();
        if (data_020f18ac->mUnk_60dc[b].func_02016144(c) != 0) {
            Vec3 d = data_020f18ac->mUnk_60dc[b].func_020160c0(c);
            s32 e = a->mUnk_4b8->mUnk_08;
            s32 g = e / 2;
            f = 0;
            f = (s32) (f + e);
            f += g;
            if (func_02044678(&d, f) == 0) {
                a->vfunc_74(d);
                SetBillboardPosition(&a->mUnk_08, &d);
                data_020f18ac->mUnk_60dc[b].func_02016048(c);
                return 1;
            }
        }
    }
    return 0;
}
