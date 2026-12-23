#include "main/code_02092d04.h"
#include "main/code_02006e80.h"
#include "main/code_02091280.h"
#include "main/code_0201a654.h"
#include "main/code_02004238.h"
#include "main/code_02004768.h"
#include "main/code_020346f0.h"
#include "main/code_0203041c.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_02058918.h"
#include "main/code_02090d04.h"
#include "main/code_020935ec.h"
#include "main/code_0209442c.h"
#include "main/code_020951d8.h"
#include "main/code_02007818.h"
#include "main/code_02002e6c.h"
#include "main/code_02005450.h"
#include "main/code_02006dbc.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_0206fd84.h"
#include "main/code_02003e88.h"
#include "main/code_0204307c.h"
#include "main/code_0201f150.h"

#pragma thumb off

static inline int func_02092d04_inline(Yakumono *a) {
    int r = 0;
    Unk02092d04I *p = a->mUnk_494;
    if (p != 0) {
        if (p->mUnk_1b != 0) {
            r = 1;
        }
    }
    return r;
}

static inline int func_02092d04_inline2(const Yakumono *a) {
    int r = 0;
    Unk02092d04I *p = a->mUnk_494;
    if (p != 0) {
        if (p->mUnk_1b != 0) {
            r = 1;
        }
    }
    return r;
}

static inline int func_02092d04_inline3(const Yakumono *a) {
    if (a == 0) {
        return 0;
    }
    if (a->mUnk_464 != 0) {
        return 0;
    }
    if (!func_02092d04_inline2(a)) {
        return 0;
    }
    if (data_020f18c8->vfunc_66() != 0) {
        return 0;
    }
    return 1;
}

void Yakumono::func_020023b8() {
    int r4 = mUnk_464 != 0;
    if (mUnk_4f3 == 0) {
        func_02093ec8(this);
    }
    func_020935ec(this);
    if (mUnk_50c == 1) {
        if ((mUnk_418 & 3) == 0) {
            func_02004388(this);
            return;
        }
    }
    func_02004a24((UnkStruct_02007bc4 *) this);
    func_02004768((UnkStruct_02007bc4 *) this);
    if ((mUnk_418 & 0xe000) == 0) {
        func_02095264(&mUnk_520, this, r4);
    }
    if (mUnk_4f8 != 0) {
        AdvanceSegmentChain(mUnk_4f8);
    }
    func_02093a2c(this);
    if (r4 != 0) {
        return;
    }
    switch (mUnk_50c) {
        case 0:
        case 6:
            break;
        case 1: {
            if (func_02092d04_inline(this)) {
                if (func_02092d04_inline3(this)) {
                    if (mUnk_4f4 == 0) {
                        if (func_020950cc(MapAccess::mUnk_00, mUnk_516) == 0) {
                            if (mUnk_518 != 0) {
                                mUnk_518 = mUnk_518 - 1;
                            } else {
                                func_02093e28(this);
                            }
                        }
                    }
                }
            }
            func_02093c1c(this);
            break;
        }
        case 2:
        case 3:
        case 4:
        case 5: {
            int c;
            AnimChannelCommand *p = mUnk_520.mUnk_00[1].mCommand;
            if (p == 0) {
                c = 1;
            } else if (mUnk_520.mUnk_00[1].mWaitTimer == -1) {
                c = 1;
                if (p->mOp != 2) {
                    if (p->mOp != 24) {
                        c = 0;
                    }
                }
            } else {
                c = 0;
            }
            if (c == 0) {
                break;
            }
            if (mUnk_51c->mUnk_10 != 0) {
                if (IsAnimEnding(&mUnk_2a0, Billboard::mUnk_30) == 0) {
                    break;
                }
            }
            Yakumono *r8 = 0;
            Unk02003260A *v1 = 0;
            int r7 = 0;
            if (mUnk_51a != -1) {
                func_02093704(this, mUnk_51a);
            }
            if (mUnk_51c->mUnk_12 == 1) {
                if (!func_02092d04_inline(this)) {
                    if (mUnk_510 != 0) {
                        mUnk_510->mUnk_04 = 5;
                    }
                }
                mUnk_418 = mUnk_418 | 4;
                if (RestoreYakumonoCells(this) != 0) {
                    Yakumono *q = *mUnk_480;
                    while (q != 0) {
                        OverrideYakumonoCells(q);
                        q = q->mUnk_488;
                    }
                }
            } else if (mUnk_51c->mUnk_12 == 2) {
                Unk02040018R s;
                if (mUnk_510 != 0) {
                    mUnk_510->mUnk_04 = 6;
                    mUnk_510->mUnk_00 = mUnk_51c->mUnk_14;
                }
                mUnk_418 = mUnk_418 | 4;
                s.mUnk_00 = mUnk_51c->mUnk_14;
                Vec3 *v = vfunc_08();
                s.mUnk_04.x = v->x;
                s.mUnk_04.y = v->y;
                s.mUnk_04.z = v->z;
                s.mUnk_04.x = s.mUnk_04.x + (mUnk_520.mUnk_48 << 9);
                s.mUnk_04.y = s.mUnk_04.y + (mUnk_520.mUnk_4a << 9);
                s.mUnk_04.z = s.mUnk_04.z + (mUnk_520.mUnk_4c << 9);
                s.mUnk_10 = mUnk_514;
                s.mUnk_12 = mUnk_516;
                r8 = ::new (func_020038b0(data_020f1884)) Yakumono(&s, MapAccess::mUnk_00);
                if (mUnk_520.mUnk_1c != 0) {
                    TryStartYakumonoCommands(r8, 1, mUnk_520.mUnk_1c);
                }
                mUnk_520.mUnk_1c = 0;
                func_02093704(r8, mUnk_51a);
            }
            s16 r6;
            MapSpawnMgr *r5 = MapAccess::mUnk_00->mUnk_19e4;
            if (mUnk_51c->mUnk_18 != 0) {
                int i;
                if (mUnk_50c == 2) {
                    i = 0;
                } else if (mUnk_50c == 3) {
                    i = 1;
                } else if (mUnk_50c == 4) {
                    i = 2;
                } else if (mUnk_50c == 5) {
                    i = 3;
                } else {
                    i = 0;
                }
                if (mUnk_5d4[i].mUnk_10 != 0) {
                    r7 = mUnk_5d4[i].mUnk_10;
                }
                r6 = mUnk_516;
                if ((mUnk_418 & 4) == 0) {
                    if (r5 != 0) {
                        if (mUnk_510 != 0) {
                            if (mUnk_510->mUnk_08 == -1) {
                                mUnk_510->mUnk_08 = func_02058e0c(r5);
                            }
                            r6 = mUnk_510->mUnk_08;
                        }
                    }
                }
                if (!(mUnk_510 != 0 && mUnk_510->mUnk_08 != -1 && func_02058c70(r5, mUnk_510->mUnk_08) != 0) &&
                    r7 != 0) {
                    Vec3 w = *vfunc_08();
                    w.x = w.x + (mUnk_51c->mUnk_19 << 9);
                    w.y = w.y + (mUnk_51c->mUnk_1a << 9);
                    w.z = w.z + (mUnk_51c->mUnk_1b << 9);
                    Unk02040018S v3;
                    v3.mUnk_00 = r7;
                    v3.mUnk_04 = 0;
                    v3.mUnk_08 = 0;
                    v3.mUnk_0c = w;
                    v3.mUnk_18 = 0x3244;
                    v3.mUnk_24 = mUnk_514;
                    v3.mUnk_26 = r6;
                    v3.mUnk_28 = 1;
                    v3.mUnk_2c = 0;
                    v3.mUnk_2a = 0;
                    v1 = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&v3, MapAccess::mUnk_00);
                    if (func_02092d04_inline(this)) {
                        ((UnkStruct_020346f0 *) v1)->SetState42();
                    } else if (mUnk_5d4[i].mUnk_1a == 1) {
                        ((UnkStruct_020346f0 *) v1)->StartState18WithAngle(GetDirectionAngle(mUnk_5d4[i].mUnk_18));
                    } else if (mUnk_5d4[i].mUnk_1a == 2) {
                        ((UnkStruct_020346f0 *) v1)->StartState15Ahead(GetDirectionAngle(mUnk_5d4[i].mUnk_18));
                    }
                    if (func_02002318() != 0) {
                        if (mUnk_51c->mUnk_1f != 0) {
                            UnkStruct_020f18c8 *g = data_020f18c8;
                            UnkStruct_0201f3d0 e = g->vfunc_50(vfunc_08(), v1);
                            e.mUnk_00 = mUnk_51a;
                            if (e.mUnk_06 < 7) {
                                e.mUnk_30.mUnk_00[e.mUnk_06].mUnk_00 = r7;
                                SetCharacterHandle(&e.mUnk_30.mUnk_00[e.mUnk_06].mUnk_0c, v1);
                                e.mUnk_30.mUnk_00[e.mUnk_06].mUnk_04 = v1->vfunc_138();
                                e.mUnk_30.mUnk_00[e.mUnk_06].mUnk_08 = 0;
                                e.mUnk_06 = e.mUnk_06 + 1;
                            } else {
                                e.mUnk_30.mUnk_00[0].mUnk_00 = r7;
                                SetCharacterHandle(&e.mUnk_30.mUnk_00[0].mUnk_0c, v1);
                                e.mUnk_30.mUnk_00[0].mUnk_04 = v1->vfunc_138();
                                e.mUnk_30.mUnk_00[0].mUnk_08 = 0;
                            }
                            data_020f18c8->vfunc_53(&e);
                        }
                    }
                }
                Unk02040018G *r4 = (Unk02040018G *) (r8 != 0 ? (void *) r8 : (void *) v1);
                if (r4 != 0) {
                    if (r5 != 0) {
                        if ((mUnk_418 & 4) != 0) {
                            int r2 = func_02058cf0(r5, (Unk02003260A *) this);
                            if (r2 != -1) {
                                func_02058c0c(r5, (Unk02003260A *) r4, r2);
                            }
                            if (mUnk_478 != 0) {
                                r4->mUnk_478 = mUnk_478;
                            }
                        } else {
                            int r2 = -1;
                            if (mUnk_510 != 0) {
                                r2 = mUnk_510->mUnk_08;
                            }
                            if (r2 != -1) {
                                func_02058c0c(r5, (Unk02003260A *) r4, r2);
                            }
                        }
                    }
                }
            }
            if (func_02002318() != 0) {
                data_020f18c8->vfunc_32(mUnk_51a, mUnk_51c->mUnk_04, this, r8, v1);
                if (mUnk_504 != 0) {
                    data_020f18c8->vfunc_33(mUnk_51a, mUnk_504);
                } else if (gMissionState != 0) {
                    s32 r2 = func_0201a92c(gMissionData, this);
                    if (r2 != 0) {
                        data_020f18c8->vfunc_33(mUnk_51a, r2);
                    }
                }
            }
            mUnk_51a = -1;
            if (mUnk_51c->mUnk_12 == 0) {
                if (mUnk_490 != 0) {
                    SetYakumonoAction(this, mUnk_490->mUnk_16);
                } else if (mUnk_494 != 0) {
                    SetYakumonoAction(this, mUnk_494->mUnk_0e);
                }
                mUnk_4f2 = 0;
                mUnk_50c = 1;
            } else {
                mUnk_4f2 = 0;
                mUnk_50c = 6;
            }
            break;
        }
    }
}
