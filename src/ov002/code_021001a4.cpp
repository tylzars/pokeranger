#include "ov002/code_021001a4.h"
#include "registers.h"
#include "ov002/code_02108820.h"
#include "ov002/code_0210a5c8.h"
#include "ov002/code_0210b130.h"
#include "ov002/code_020fdeb4.h"
#include "ov002/code_020ff9c8.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "ov002/code_02105fa8.h"
#include "main/code_02007818.h"
#include "main/code_02002e6c.h"
#include "main/code_02002e00.h"
#include "main/code_02017b34.h"
#include "main/code_02017a30.h"
#include "main/code_02007bc4.h"
#include "main/code_02001650.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_02002398.h"
#include "main/code_020029a8.h"
#include "main/code_02003260.h"
#include "main/code_02007610.h"
#include "main/code_020077e0.h"
#include "main/code_0200e164.h"
#include "main/code_0200f410.h"
#include "main/code_02013eb4.h"
#include "main/code_020147d4.h"
#include "main/code_02015cb4.h"
#include "main/code_02016f20.h"
#include "main/code_020184c8.h"
#include "main/code_02019218.h"
#include "main/code_02019288.h"
#include "main/code_0201950c.h"
#include "main/code_0201a104.h"
#include "main/code_0201a2f0.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201a564.h"
#include "main/code_0201a5c8.h"
#include "main/code_0201a654.h"
#include "main/code_0201c21c.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_0201f8d4.h"
#include "main/code_020200e8.h"
#include "main/code_020201cc.h"
#include "main/code_020201f0.h"
#include "main/code_02020238.h"
#include "main/code_020202dc.h"
#include "main/code_020202e8.h"
#include "main/code_020203f8.h"
#include "main/code_02028da8.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02045a9c.h"
#include "main/code_02047210.h"
#include "main/code_02047be0.h"
#include "main/code_0204f568.h"
#include "main/code_0204fef8.h"
#include "main/code_02053dd0.h"
#include "main/code_02053f40.h"
#include "main/code_02053f70.h"
#include "main/code_02056854.h"
#include "main/code_0205e7d4.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "main/code_020701e4.h"
#include "main/code_02070808.h"
#include "main/code_02074ad4.h"
#include "main/code_02091280.h"
#include "main/code_02099b80.h"
#include "main/code_0209abc0.h"
#include "main/code_0209b2f0.h"
#include "main/code_020a5cac.h"
#include "main/code_020a5df4.h"
#include "main/code_020a604c.h"
#include "main/code_020aef18.h"
#include "main/code_020af688.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b5504.h"
#include "ov002/code_020ff090.h"
#include "ov002/code_0210a8c0.h"
#include "main/code_02040018.h"
#include "main/code_02045000.h"
#include "main/code_0201b854.h"
#include "main/code_0205e7f4.h"
#include "main/code_02063384.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_02099bd8.h"
#include "main/code_020b3b5c.h"
#include "main/code_020b567c.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_0209af3c.h"
#include "main/code_020a6d18.h"
#include "main/code_02002970.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_020a2fb4.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_02001418.h"
#include "main/code_02003e88.h"
#include "main/code_02002708.h"
#include "main/code_02001184.h"

#pragma thumb on
// non-matching: size, frame, call: 0x5eb4 vs 0x5e04; sub sp #284 vs #300; 4560 words differ (first +0x0)
s32 func_ov002_021001a4(Unk020fb90c *a) {
    s32 b = 0;
    s32 c = 0;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;

    if (a->mUnk_10 != 0 && a->mUnk_11 == 0) {
        func_ov002_02100084(a);
        func_02020278(a->mUnk_00);
    }
    if (a->mUnk_0f != a->mUnk_0e) {
        a->mUnk_0f = a->mUnk_0e;
        if (a->mUnk_0e != 0) {
            func_ov002_02107fe4(a->mUnk_00, 1);
        } else {
            func_ov002_02107fe4(a->mUnk_00, 0);
        }
    }
    if (func_020193c8(func_ov002_02106210(func_ov002_02106230(), a->mUnk_0c), 12) != 0) {
        Unk02001af4 *h = &func_ov002_02106204()->mUnk_70[func_ov002_021061f4(func_ov002_02106230(), a->mUnk_0c)];
        if ((func_02001af8(h) & func_02001afc(h)) != 0) {
            func_ov002_020fc654(a, 1);
            a->mUnk_48a = 60;
        } else if (a->mUnk_48a != 0) {
            a->mUnk_48a = a->mUnk_48a - 1;
            if (a->mUnk_48a == 0) {
                func_ov002_020fc654(a, 0);
            }
        }
    }
    if (a->mUnk_619 != 0) {
        a->mUnk_619 = 0;
        func_ov002_02108e14(a, 0);
        func_ov002_021080ac(a->mUnk_00, 1, 1);
        a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
        a->func_ov002_020fe4a4(0);
        a->mUnk_11 = 0;
        a->mUnk_10 = a->mUnk_11;
        func_0204ff28(a->mUnk_1cC, 0x5294, 10);
        a->mUnk_62a = 1;
    }
    if (func_ov002_020fb9f0(a) != 0 && a->mUnk_1c != 0) {
        a->mUnk_1cD->vfunc_5();
    }
    switch (a->mUnk_04) {
        case 0:
            return 0;
        case 2:
            if (a->func_ov002_020fe5a0() != 0) {
                a->mUnk_00->func_v83(a->mUnk_00->func_v87(), 0);
            }
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->mUnk_04 = 1;
        case 1:
            if (func_ov002_02100084(a) != 0 || (a->mUnk_00->mUnk_b9a6 & 4) > 0) {
                UnkStruct_02007bc4 *p =
                    func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                if (p != 0) {
                    func_ov002_021061d0(p, 1);
                }
            } else {
                UnkStruct_02007bc4 *p =
                    func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                if (p != 0) {
                    func_ov002_021061d0(p, 0);
                }
            }
            func_ov002_020fbc38(a);
            a->mUnk_1cD->vfunc_4();
            func_ov002_020fbdac(a);
            f = 0;
            if (a->mUnk_00->mUnk_b9a6 == 0 && func_02020414(a->mUnk_00) != 0) {
                f = 1;
            }
            if (a->mUnk_00->mUnk_b9a6 == 0) {
                g = 1;
            } else {
                g = 0;
            }
            if (a->mUnk_5f0 != 0) {
                func_ov002_02107f2c(a->mUnk_00, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                func_ov002_02108e14(a, 0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                a->mUnk_ac = 0;
                func_02007830(&a->mUnk_b0B, 0);
                a->mUnk_08 = 0;
                a->mUnk_04 = 93;
                break;
            }
            if (a->mUnk_5f1 != 0) {
                func_ov002_02107f2c(a->mUnk_00, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                func_ov002_02108e14(a, 0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                a->mUnk_ac = 0;
                func_02007830(&a->mUnk_b0B, 0);
                a->mUnk_08 = 0;
                a->mUnk_04 = 94;
                break;
            }
            if (a->mUnk_5ec != 0) {
                func_ov002_02107f2c(a->mUnk_00, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                func_ov002_02108e14(a, 0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_ac = 0;
                func_02007830(&a->mUnk_b0B, 0);
                a->mUnk_08 = 0;
                a->mUnk_04 = 41;
                break;
            }
            if (g != 0 && a->mUnk_c0 > 0) {
                func_ov002_021080ac(a->mUnk_00, 1, 0);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe510(0);
                func_ov002_02108e14(a, 0);
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_08 = 0;
                a->mUnk_04 = 56;
                break;
            }
            if (g != 0 && func_ov002_02108898(a->mUnk_0c) > 0) {
                func_020202dc(a->mUnk_00, 30);
                func_ov002_02107f2c(a->mUnk_00, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                func_ov002_02108e14(a, 0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_ac = 0;
                func_02007830(&a->mUnk_b0B, 0);
                a->mUnk_08 = 0;
                func_020201f0(a->mUnk_00, 20);
                func_02020214(a->mUnk_00, 20);
                a->mUnk_1cD->mUnk_1a1c = 2;
                a->mUnk_1cD->mUnk_1a20 = 20;
                a->mUnk_04 = 7;
                break;
            }
            if (a->mUnk_15 != 0) {
                func_ov002_02108e14(a, 0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_08 = 0;
                a->mUnk_04 = 92;
                break;
            }
            if (a->mUnk_14 != 0) {
                func_ov002_02108e14(a, 0);
                func_ov002_02107f2c(a->mUnk_00, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                a->mUnk_04 = 88;
                break;
            }
            if (a->mUnk_618 != 0) {
                a->mUnk_618 = 0;
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                a->func_ov002_020fb74c();
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                func_ov002_02108e14(a, 0);
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_08 = 0;
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                a->mUnk_04 = 78;
                break;
            }
            if (a->mUnk_61a != 0) {
                a->mUnk_61a = 0;
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                func_ov002_02108e14(a, 0);
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_08 = 0;
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                a->mUnk_04 = 81;
                break;
            }
            if (a->mUnk_61b != 0) {
                a->mUnk_61b = 0;
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                func_ov002_02108e14(a, 0);
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_08 = 0;
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                a->mUnk_04 = 79;
                break;
            }
            if (a->mUnk_68 != 0 && func_02007818(&a->mUnk_88B) != 0 && a->mUnk_7f != 0) {
                a->mUnk_ac = 0;
                func_02007830(&a->mUnk_b0B, 0);
                func_0205e7f0(a->mUnk_1cD->mUnk_368, 1);
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->mUnk_00->func_v41(a->mUnk_0c);
                {
                    UnkStruct_02007bc4 *p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                    if (func_02016ed4(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c)) !=
                        0) {
                        Vec3 *v = p->vfunc_130();
                        func_ov002_02108994(a->mUnk_0c, *v, 1, 0);
                    }
                }
                {
                    UnkStruct_02007bc4 *p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 0);
                    UnkStruct_02007bc4 *q;
                    p->func_02008940();
                    if (func_02007818(&a->mUnk_88B) != 0) {
                        q = (UnkStruct_02007bc4 *) a->mUnk_88B.mUnk_00;
                    } else {
                        q = 0;
                    }
                    func_02002e6c(data_020f1884, q);
                    q->mUnk_418 |= 2;
                    q->vfunc_f8(p);
                }
                a->mUnk_04 = 53;
                break;
            }
            if (a->mUnk_68 != 0) {
                e = 0;
                d = 0;
                a->mUnk_ac = 0;
                func_02007830(&a->mUnk_b0B, 0);
                func_0205e7f0(a->mUnk_1cD->mUnk_368, 1);
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->mUnk_00->func_v41(a->mUnk_0c);
                a->mUnk_a8 = 1;
                a->mUnk_a9 = 1;
                a->mUnk_a2 = a->mUnk_86;
                func_ov002_02108e14(a, 0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                a->func_ov002_020fe4ec(0);
                if (func_02007818(&a->mUnk_88B) != 0) {
                    UnkStruct_02007bc4 *p;
                    if (func_02007818(&a->mUnk_88B) != 0) {
                        p = (UnkStruct_02007bc4 *) a->mUnk_88B.mUnk_00;
                    } else {
                        p = 0;
                    }
                    func_02017244((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), p);
                    if (func_0204790c(data_020f44bc, a->mUnk_1cD->mUnk_08, a->mUnk_68) == 0 &&
                        func_020176e4((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) != 0) {
                        u32 h;
                        for (h = 0; h < (&data_020f18ac->mUnk_60dc[a->mUnk_0c])->mUnk_20; h++) {
                            UnkStruct_02007bc4 *q = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), h);
                            if (q != 0 && q->vfunc_08() == 4 && func_ov002_0210a7d4(q) != 0) {
                                func_02017244((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), q);
                                h = -1;
                            }
                        }
                    }
                }
                if (func_0204790c(data_020f44bc, a->mUnk_1cD->mUnk_08, a->mUnk_68) == 0 &&
                    func_020176e4((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) != 0) {
                    UnkStruct_02007bc4 *p;
                    func_ov002_021080ac(a->mUnk_00, 1, 1);
                    p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                    if (p != 0) {
                        Vec3 v1 = *p->vfunc_130();
                        Vec3 v2 = p->vfunc_124();
                        Unk0206a318C w;
                        func_0206f048(&w, func_0206a390(func_ov002_021061c4(a->mUnk_1cB), 119, (UnkStruct_020346f0 *) p,
                                                        &v1, 0, &v2, 0xffff, 0, 0, 6));
                    }
                    a->mUnk_04 = 49;
                    a->mUnk_11 = 0;
                    a->mUnk_10 = a->mUnk_11;
                    a->mUnk_08 = 60;
                    break;
                }
                a->mUnk_08 = 1;
                {
                    s32 h = (&data_020f18ac->mUnk_60dc[a->mUnk_0c])->mUnk_20;
                    s32 i;
                    if (a->mUnk_7d == 103) {
                        for (i = 0; i < h; i++) {
                            UnkStruct_02007bc4 *p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), i);
                            if (p != 0) {
                                p->vfunc_130();
                                if (p->vfunc_08() == 1) {
                                    p->vfunc_3c(56);
                                }
                            }
                        }
                        a->mUnk_08 = 40;
                    } else if (a->mUnk_7d == 104 || a->mUnk_84 == 104) {
                        for (i = 0; i < h; i++) {
                            UnkStruct_02007bc4 *p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), i);
                            if (p != 0) {
                                p->vfunc_130();
                                if (p->vfunc_08() == 1) {
                                    p->vfunc_3c(59);
                                }
                            }
                        }
                        a->mUnk_08 = 150;
                    } else if (a->mUnk_84 == 1) {
                        d = 1;
                    } else if (a->mUnk_84 == 2) {
                        d = 1;
                    } else if (a->mUnk_7d == 105 || a->mUnk_84 == 105) {
                        if (a->mUnk_68 == a->mUnk_1cD->mUnk_08) {
                            if (func_02016ed4((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) != 3) {
                                func_ov002_021089dc(a->mUnk_0c, func_ov002_0210893c(a->mUnk_1c));
                            } else {
                                Vec3 v3 = func_02050244(a->mUnk_1c,
                                                        func_0205687c(a->mUnk_1cD->mUnk_04,
                                                                      func_0205689c(a->mUnk_1cD->mUnk_04, a->mUnk_6c)));
                                func_ov002_02108994(a->mUnk_0c, v3, 1, 1);
                            }
                            a->mUnk_08 = 0;
                            e = 1;
                        } else if (func_02016ed4((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) != 3) {
                            d = 1;
                        }
                    } else if (a->mUnk_7d == 100) {
                        for (i = 0; i < h; i++) {
                            UnkStruct_02007bc4 *p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), i);
                            if (p != 0) {
                                p->vfunc_130();
                                p->vfunc_08();
                            }
                        }
                    } else if (func_02007818(&a->mUnk_88B) == 0) {
                        for (i = 0; i < h; i++) {
                            UnkStruct_02007bc4 *p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), i);
                            if (p != 0) {
                                p->vfunc_130();
                                if (p->vfunc_08() == 1) {
                                    p->vfunc_3c(62);
                                }
                            }
                        }
                    }
                }
                func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]))->mUnk_2bf &= ~0x20;
                if (d != 0) {
                    func_02015a90((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 0);
                } else {
                    if (a->mUnk_80 != 0) {
                        func_02054120(a->mUnk_1cD->mUnk_19dc, 0);
                    } else if (a->mUnk_84 == 2) {
                        UnkStruct_020346f0 *p = (UnkStruct_020346f0 *) func_ov002_021061b4(
                            (Unk020fb90c *) func_ov002_021061b8(a->mUnk_1cB));
                        while (p != 0) {
                            if (p->vfunc_10() == 130) {
                                func_020914e4((Unk02092d04 *) p, 16);
                                break;
                            }
                            p = func_ov002_021061a8(p);
                        }
                    }
                    func_0204f6b0(a->mUnk_1cB, a->mUnk_7e);
                }
                if (e != 0) {
                    a->mUnk_68 = 0;
                    func_02007830(&a->mUnk_88B, 0);
                    a->mUnk_9c = 0;
                    a->mUnk_04 = 47;
                    break;
                }
                if (d != 0) {
                    a->mUnk_04 = 43;
                    break;
                }
                a->mUnk_04 = 44;
                break;
            }
            if (a->mUnk_9c != 0) {
                a->mUnk_08 = 20;
                func_0205e7f0(a->mUnk_1cD->mUnk_368, 1);
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->mUnk_00->func_v41(a->mUnk_0c);
                a->mUnk_04 = 44;
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_ac = 0;
                func_02007830(&a->mUnk_b0B, 0);
                a->func_ov002_020fe4ec(0);
                break;
            }
            if (f != 0 && a->mUnk_ac != 0) {
                UnkStruct_02007bc4 *p;
                UnkStruct_02007bc4 *q;
                func_ov002_021080ac(a->mUnk_00, 1, 0);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe510(0);
                p = func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                if (p != 0) {
                    func_ov002_021061d0(p, 1);
                }
                func_ov002_02108e3c(a, 1);
                func_02007830(&a->mUnk_5f8B, 0);
                if (func_02007818(&a->mUnk_b0B) != 0) {
                    p = (UnkStruct_02007bc4 *) a->mUnk_b0B.mUnk_00;
                } else {
                    p = 0;
                }
                if (p != 0) {
                    q = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                    func_02007830(&a->mUnk_b8B, q);
                    if (q != 0) {
                        if (p->vfunc_08() != 4) {
                            func_02002cd8(data_020f1884, p, q, 0x6488);
                        }
                        func_02002cd8(data_020f1884, q, p, 0x6488);
                    }
                }
                a->mUnk_08 = 0;
                a->mUnk_04 = 54;
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                break;
            }
            if (a->mUnk_5f2 != 0) {
                if (func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), a->mUnk_5f4) != 0) {
                    func_ov002_021080ac(a->mUnk_00, 1, 1);
                    a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                    a->func_ov002_020fe510(0);
                    func_ov002_02108e14(a, 0);
                    func_02007830(&a->mUnk_5f8B, 0);
                    a->mUnk_08 = 20;
                    a->mUnk_04 = 58;
                }
                a->mUnk_5f2 = 0;
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                break;
            }
            if (func_02007818(&a->mUnk_5f8B) != 0) {
                UnkStruct_02007bc4 *p =
                    func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                s32 h;
                if (p == 0) {
                    h = 0;
                } else {
                    h = func_02013fdc(p);
                }
                if (h != 0) {
                    UnkStruct_02007bc4 *q;
                    if (func_02007818(&a->mUnk_5f8B) != 0) {
                        q = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
                    } else {
                        q = 0;
                    }
                    if (q == 0) {
                        h = 0;
                    } else if (q->vfunc_08() != 4) {
                        h = 0;
                    } else if (q->vfunc_d4() != 0) {
                        h = 0;
                    } else if (func_ov002_0210619c((UnkStruct_020346f0 *) q) != 0) {
                        h = 0;
                    } else {
                        h = 1;
                    }
                    if (h != 0) {
                        func_02007650(&a->mUnk_5f8B, 1);
                        func_ov002_021080ac(a->mUnk_00, 1, 1);
                        a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                        a->func_ov002_020fe510(0);
                        a->mUnk_11 = 0;
                        a->mUnk_10 = a->mUnk_11;
                        func_ov002_02106180(a->mUnk_1cB, 1);
                        func_ov002_02106164(a->mUnk_1cB, 1);
                        a->mUnk_08 = 20;
                        a->mUnk_04 = 61;
                        break;
                    }
                }
                func_02007830(&a->mUnk_5f8B, 0);
                break;
            }
            if (a->mUnk_12 != 0) {
                UnkStruct_02007bc4 *p =
                    func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                s32 h;
                if (p == 0) {
                    h = 0;
                } else {
                    h = func_02014038(p);
                }
                if (h != 0) {
                    func_ov002_02107f2c(a->mUnk_00, 1);
                    a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                    func_0204ff28(a->mUnk_1cC, 0x5294, 10);
                    a->mUnk_1cD->mUnk_1a1c = 2;
                    a->mUnk_1cD->mUnk_1a20 = 10;
                    func_ov002_02108e14(a, 0);
                    a->mUnk_11 = 0;
                    a->mUnk_10 = a->mUnk_11;
                    func_02007830(&a->mUnk_5f8B, 0);
                    if (a->mUnk_1cD->mUnk_1a2b != 0) {
                        a->mUnk_00->func_v113(9, 0, 0, 0);
                        a->mUnk_04 = 77;
                    } else {
                        func_ov002_02107048(a->mUnk_00, a->mUnk_0c, 0);
                        a->mUnk_04 = 57;
                    }
                } else {
                    a->mUnk_12 = 0;
                }
                a->mUnk_08 = 0;
                break;
            }
            if (a->mUnk_588 != -1) {
                func_ov002_02107f2c(a->mUnk_00, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fe4a4(0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                func_ov002_020fc460(a, a->mUnk_588);
                a->mUnk_588 = -1;
                a->mUnk_04 = 6;
                break;
            }
            if (a->mUnk_10 != 0 && func_ov002_02100084(a) == 0 && (a->mUnk_0d == 0 || a->mUnk_11 != 0)) {
                UnkStruct_02007bc4 *p;
                func_02045b18(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34),
                              ((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->func_ov002_020fb854(1);
                func_ov002_02108e14(a, 0);
                func_02007830(&a->mUnk_5f8B, 0);
                p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                if (p != 0) {
                    func_02002e00(data_020f1884, p);
                }
                p = func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                if (p != 0) {
                    func_ov002_021061d0(p, 1);
                }
                a->mUnk_04 = 13;
                break;
            }
            if (a->mUnk_3f0 != 0) {
                s32 h = a->mUnk_3f4.mUnk_04;
                if (func_ov002_02106158()->mUnk_0c[h].mUnk_15 != 0) {
                    func_ov002_0210731c(a->mUnk_00, a->mUnk_0c);
                } else {
                    a->mUnk_00->func_v39(a->mUnk_0c);
                }
                func_020707c8(a->mUnk_00->mUnk_bfa8);
                a->func_ov002_020fb350();
                a->mUnk_04 = 69;
                break;
            }
            if (g != 0 && a->mUnk_1cD->mUnk_1a2b != 0 && a->func_ov002_020fb82c() == 0 && a->mUnk_604 == 0 &&
                a->mUnk_608 != 0) {
                a->mUnk_60c = 1;
                a->mUnk_00->func_v92(5, 0);
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                a->mUnk_04 = 76;
                a->mUnk_08 = 0;
                func_ov002_02108e14(a, 0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                break;
            }
            if (a->mUnk_00->mUnk_b9a6 == 0 && func_ov002_02100084(a) == 0 && func_ov002_02106558(a) != 0) {
                func_ov002_02108e14(a, 0);
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
                a->mUnk_1cD->mUnk_1a29 = 1;
                a->mUnk_1cD->mUnk_1a33 = 0;
                a->func_ov002_020fe4a4(0);
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_04 = 38;
                break;
            }
            if (a->func_ov002_020fb780() != 0) {
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                func_02007830(&a->mUnk_5f8B, 0);
                func_ov002_02108e3c(a, 1);
                func_0209b34c((Unk0209b1a4 *) data_020f475c);
                break;
            }
            if (f == 0) {
                break;
            }
            if (func_ov002_02100084(a) != 0) {
                break;
            }
            if (func_ov002_020fbca0(a) == 0) {
                break;
            }
            a->mUnk_11 = 0;
            a->mUnk_10 = a->mUnk_11;
            func_02007830(&a->mUnk_5f8B, 0);
            func_ov002_02108e14(a, 0);
            break;
        case 13:
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            if (func_02020414(a->mUnk_00) != 0) {
                UnkStruct_02007bc4 *p;
                if (func_ov002_020ffbe8(a) != 0) {
                    func_ov002_020ff9c8(a);
                    if (a->mUnk_1cD->mUnk_1ae0 != 0) {
                        a->mUnk_1cD->mUnk_1ae0->func_v7(1);
                    }
                    a->mUnk_04 = 14;
                    break;
                }
                p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                if (p != 0) {
                    func_02002e6c(data_020f1884, p);
                }
                a->mUnk_11 = 0;
                a->mUnk_10 = a->mUnk_11;
                a->mUnk_04 = 2;
                break;
            }
            if (func_02020450(a->mUnk_00) == 0) {
                break;
            }
            {
                UnkStruct_02007bc4 *p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                if (p != 0) {
                    func_02002e6c(data_020f1884, p);
                }
            }
            a->mUnk_11 = 0;
            a->mUnk_10 = a->mUnk_11;
            a->mUnk_04 = 2;
            break;
        case 14:
            if (a->func_ov002_020ff9ac() == 0) {
                break;
            }
            a->func_ov002_020ff938();
            func_020202dc(a->mUnk_00, 10);
            a->mUnk_04 = 15;
            break;
        case 15:
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            func_0201a3d8(func_ov002_0210614c(), 0x11000000, 1);
            a->func_ov002_020ff7ec();
            a->mUnk_04 = 16;
            break;
        case 16: {
            s32 h = a->mUnk_00->mUnk_bfa8->mUnk_204;
            s32 i = func_ov002_02106140((Unk02063384 *) &a->mUnk_00->mUnk_bfa8->mUnk_0b4);
            s32 j = func_ov002_02106134((Unk02063384 *) &a->mUnk_00->mUnk_bfa8->mUnk_0b4);
            if (a->mUnk_216 != 0 && h <= 0) {
                if ((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9e2 > 0) {
                    func_02019940((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]),
                                  (&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9e2 - 1);
                    h = (&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9ec;
                    func_02070884(a->mUnk_00->mUnk_bfa8, h);
                    func_02070878(a->mUnk_00->mUnk_bfa8,
                                  (&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9ec);
                }
            }
            func_02019920((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]), h);
            func_020198ec((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]), i);
            func_020198a0((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]), j);
            if (h <= 0 || a->mUnk_1d8C->vfunc_32() != 0) {
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(18);
                }
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(19);
                }
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(6);
                }
                a->mUnk_1d8C->vfunc_35();
                if (a->mUnk_00->mUnk_bfa8->mUnk_204 <= 0) {
                    func_02019940((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]),
                                  (&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9e2 - 1);
                    func_02019920((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]),
                                  (&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9ec);
                }
                if ((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9e2 == 0) {
                    func_02070788(a->mUnk_00->mUnk_bfa8);
                    a->mUnk_1d8C->vfunc_44();
                    a->mUnk_04 = 19;
                    a->mUnk_08 = 120;
                    break;
                }
                if (h <= 0) {
                    a->mUnk_2bcB = 2;
                } else {
                    a->mUnk_2bcB = 1;
                }
                a->mUnk_00->func_v85(30);
                a->mUnk_04 = 18;
                a->mUnk_08 = 0;
                break;
            }
            if (a->mUnk_1d4 != 0) {
                a->mUnk_00->func_v85(30);
                a->mUnk_1d8C->vfunc_35();
                func_0204f930((Unk02040018E *) a->mUnk_1d8C, 1, 30);
                a->mUnk_1cD->mUnk_1a1c = 2;
                a->mUnk_1cD->mUnk_1a20 = 30;
                a->mUnk_2bcB = 3;
                a->mUnk_04 = 27;
                a->mUnk_08 = 31;
                break;
            }
            if (a->mUnk_1d8C->vfunc_36() != 0 && a->mUnk_1d8C->vfunc_24() != 0) {
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(18);
                }
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(19);
                }
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(6);
                }
                a->mUnk_1d8C->vfunc_26(0);
                a->mUnk_1d8C->vfunc_35();
                a->mUnk_2bcB = 0;
                a->mUnk_04 = 27;
                a->mUnk_08 = 0;
                break;
            }
            if (a->mUnk_1d8C->vfunc_36() != 0 && a->mUnk_1d8C->vfunc_23() != 0) {
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(18);
                }
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(19);
                }
                if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                    a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(6);
                }
                a->mUnk_1d8C->vfunc_35();
                a->mUnk_2bcB = 4;
                a->mUnk_04 = 27;
                a->mUnk_08 = 0;
                break;
            }
            if (a->mUnk_1d8C->vfunc_36() == 0) {
                break;
            }
            if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(18);
            }
            if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(19);
            }
            if (a->mUnk_00->mUnk_bfa8->mUnk_09c != 0) {
                a->mUnk_00->mUnk_bfa8->mUnk_09c->vfunc_13(6);
            }
            a->mUnk_00->func_v85(30);
            a->mUnk_1d8C->vfunc_35();
            a->mUnk_2bcB = 5;
            a->mUnk_04 = 18;
            a->mUnk_08 = 0;
            break;
        }
        case 27:
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            if (a->mUnk_1d8C->vfunc_36() == 0) {
                break;
            }
            func_ov002_02106204()->mUnk_54.mUnk_01 = 1;
            if (a->func_ov002_020ff694() != 0 && a->mUnk_21a != 0) {
                a->mUnk_04 = 28;
            } else {
                if (a->mUnk_2bcB == 0) {
                    a->mUnk_04 = 17;
                } else if (a->mUnk_2bcB == 4) {
                    a->mUnk_04 = 18;
                } else if (a->mUnk_2bcB == 3) {
                    a->mUnk_04 = 20;
                }
                data_020f18c8->vfunc_85(60);
                a->mUnk_08 = 30;
            }
            a->mUnk_08 = 0;
            break;
        case 28:
            func_ov002_02106204()->mUnk_54.mUnk_01 = 1;
            if (func_0201e4b4(OFFSET_PTR(Unk0201e754, data_020f18c8, 8)) == 0) {
                a->mUnk_00->func_v84(0x2c102c, 0x258);
            }
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            func_020709e4(
                a->mUnk_00->mUnk_bfa8, 6, a->mUnk_350[0],
                ((Unk02105fa8D *) func_ov002_0210612c((Unk02105fa8B *) data_020f398c, a->mUnk_350[0]))->mUnk_22, 0);
            a->mUnk_08 = 40;
            a->mUnk_04 = 29;
            break;
        case 29: {
            s32 h;
            s32 i;
            func_ov002_02106204()->mUnk_54.mUnk_01 = 1;
            if (func_0201e4b4(OFFSET_PTR(Unk0201e754, data_020f18c8, 8)) == 0) {
                a->mUnk_00->func_v84(0x2c102c, 0x258);
            }
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                if (a->mUnk_08 != 0) {
                    break;
                }
                func_02099b80(
                    func_0209ac38(
                        3, 0x12e0054,
                        ((Unk02105fa8D *) func_ov002_0210612c((Unk02105fa8B *) data_020f398c, a->mUnk_350[0]))->mUnk_22,
                        0, 0, 0),
                    2, 0);
                break;
            }
            if (func_0209ac08(3) != 0) {
                break;
            }
            func_0209abe0(3);
            a->mUnk_34e = a->mUnk_34e - 1;
            for (i = 0; i < a->mUnk_34e; i++) {
                a->mUnk_350[i] = a->mUnk_350[i + 1];
            }
            if (a->mUnk_34e != 0) {
                a->mUnk_04 = 28;
                a->mUnk_08 = 0;
                break;
            }
            if (a->mUnk_2bcB == 0) {
                a->mUnk_04 = 17;
            } else if (a->mUnk_2bcB == 4) {
                a->mUnk_04 = 18;
            } else if (a->mUnk_2bcB == 3) {
                a->mUnk_04 = 20;
            }
            data_020f18c8->vfunc_85(60);
            a->mUnk_08 = 30;
            break;
        }
        case 17:
            func_ov002_02106204()->mUnk_54.mUnk_01 = 1;
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            func_020201f0(a->mUnk_00, 30);
            func_02020214(a->mUnk_00, 30);
            a->mUnk_1d8D->mUnk_1a1c = 2;
            a->mUnk_1d8D->mUnk_1a20 = 30;
            a->mUnk_04 = 30;
            a->mUnk_08 = 0;
            break;
        case 20:
            func_ov002_02106204()->mUnk_54.mUnk_01 = 1;
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            func_0201a3d8(func_ov002_0210614c(), 0x11000004, 1);
            a->mUnk_00->func_v41(a->mUnk_0c);
            func_02020214(a->mUnk_00, 0);
            a->mUnk_1d8D->mUnk_1a1c = 2;
            a->mUnk_1d8D->mUnk_1a20 = 0;
            a->mUnk_04 = 30;
            a->mUnk_08 = 0;
            break;
        case 18:
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            func_020201f0(a->mUnk_00, 30);
            func_02020214(a->mUnk_00, 30);
            a->mUnk_1d8D->mUnk_1a1c = 2;
            a->mUnk_1d8D->mUnk_1a20 = 30;
            a->mUnk_04 = 30;
            a->mUnk_08 = 0;
            break;
        case 19:
            func_ov002_02106204()->mUnk_54.mUnk_01 = 1;
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            func_020201f0(a->mUnk_00, 180);
            func_02020214(a->mUnk_00, 180);
            a->mUnk_1d8D->mUnk_1a1c = 2;
            a->mUnk_1d8D->mUnk_1a20 = 0;
            a->mUnk_04 = 30;
            a->mUnk_08 = 0;
            break;
        case 30: {
            s32 h;
            UnkStruct_020f1878 *p;
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            if ((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9e2 == 0) {
                h = 1;
            } else {
                h = 0;
            }
            func_ov002_020ffb50(a, a->mUnk_2bcB);
            a->mUnk_00->func_v41(a->mUnk_0c);
            func_ov002_020ff090(a);
            a->mUnk_11 = 0;
            a->mUnk_10 = a->mUnk_11;
            p = func_ov002_02106204();
            p->mUnk_54.mUnk_00 = 0;
            p->mUnk_54.mUnk_01 = p->mUnk_54.mUnk_00;
            func_02045b18(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34), ((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]),
                          1);
            func_0201e6f0(OFFSET_PTR(Unk0201e754, data_020f18c8, 8));
            func_0201e584(OFFSET_PTR(Unk0201e754, data_020f18c8, 8), 6);
            data_020f18c8->vfunc_85(0);
            if (a->mUnk_1c != 0) {
                func_0204f5b4(a->mUnk_1cB);
            }
            func_020200f4((s32) a->mUnk_00, 4);
            func_ov002_02106eb0(a->mUnk_00);
            if (h != 0) {
                if (a->mUnk_608 != 0) {
                    func_02019920((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]),
                                  (&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9ec);
                    func_02019940((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]), 1);
                    a->mUnk_60e = 1;
                    data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_608, 0);
                    a->mUnk_608 = 0;
                    a->mUnk_aa = 0;
                    a->mUnk_00->func_v83(0x11000, 0);
                    a->mUnk_08 = 0;
                    a->mUnk_04 = 2;
                    break;
                }
                func_ov002_021080ac(a->mUnk_00, 1, 1);
                func_020202dc(a->mUnk_00, 240);
                a->mUnk_08 = 0;
                {
                    UnkStruct_02007bc4 *q = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                    if (q != 0) {
                        if (func_02016ed4(
                                func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c)) != 0 &&
                            func_02016ed4((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) != 3) {
                            Vec3 *v = q->vfunc_130();
                            func_ov002_02108994(a->mUnk_0c, *v, 0, 0);
                        }
                        q->vfunc_3c(1);
                        q->mUnk_418 |= 0x80000;
                    }
                }
                func_02014bd4(data_020f18ac);
                a->mUnk_04 = 39;
                break;
            }
            if (a->mUnk_217 != 0 && (u32) (a->mUnk_2bcB - 1) <= 2) {
                UnkStruct_02007bc4 *q;
                if (func_02007818(&a->mUnk_2cc[0].mUnk_08B) != 0) {
                    q = (UnkStruct_02007bc4 *) a->mUnk_2cc[0].mUnk_08B.mUnk_00;
                } else {
                    q = 0;
                }
                if (q != 0) {
                    UnkStruct_02007bc4 *r = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                    if (q->vfunc_154(r) != 0) {
                        r->vfunc_158();
                    }
                }
            }
            if (func_ov002_02108898(a->mUnk_0c) > 0) {
                func_02020360(a->mUnk_00, 10);
                func_0202036c(a->mUnk_00, 10);
                a->mUnk_1cD->mUnk_1a22 = 3;
            }
            a->mUnk_04 = 31;
            break;
        }
        case 31: {
            UnkStruct_02007bc4 *p;
            if (a->mUnk_1d0 != 0) {
                data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_1d0, 0);
            } else {
                func_020202dc(a->mUnk_00, 30);
            }
            if (a->mUnk_1cD->mUnk_1ae0 != 0) {
                a->mUnk_1cD->mUnk_1ae0->func_v7(0);
            }
            p = func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
            if (p != 0) {
                func_ov002_021061d0(p, 0);
            }
            if (a->mUnk_2bcB == 0) {
                func_ov002_021088dc(a->mUnk_0c);
            }
            a->mUnk_04 = 2;
            break;
        }
        case 43: {
            s32 h;
            s32 i;
            if (func_02015c08((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) == 0) {
                break;
            }
            func_02015b70((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 0);
            h = (&data_020f18ac->mUnk_60dc[a->mUnk_0c])->mUnk_20;
            if (a->mUnk_84 == 1) {
                for (i = 0; i < h; i++) {
                    UnkStruct_02007bc4 *p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), i);
                    if (p != 0 && p->vfunc_08() == 1) {
                        func_0200eed4(p, &a->mUnk_90B, 0, 0, 0);
                    }
                }
                a->mUnk_08 = 60;
            } else if (a->mUnk_84 == 2) {
                for (i = 0; i < h; i++) {
                    UnkStruct_02007bc4 *p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), i);
                    if (p != 0 && p->vfunc_08() == 1) {
                        func_0200eed4(p, &a->mUnk_90B, 8, 175, 60);
                    }
                }
                a->mUnk_08 = 300;
            } else if (a->mUnk_7d == 105 || a->mUnk_84 == 105) {
                UnkStruct_02007bc4 *p = func_ov002_0210893c(a->mUnk_1c);
                func_ov002_021089dc(a->mUnk_0c, p);
                if (a->mUnk_1cD->mUnk_08 == 45) {
                    Vec3 *v = p->vfunc_130();
                    func_ov002_02108adc(a->mUnk_0c);
                    a->mUnk_08 = 100;
                } else if (a->mUnk_7d == 2) {
                    func_ov002_02108b70(a->mUnk_0c, p->vfunc_130());
                    a->mUnk_08 = 90;
                } else if (a->mUnk_7d == 4) {
                    func_ov002_02108b20(a->mUnk_0c, p->vfunc_130());
                    a->mUnk_08 = 90;
                }
            }
            func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]))->mUnk_2fc = 1;
            if (a->mUnk_80 != 0) {
                func_02054120(a->mUnk_1cD->mUnk_19dc, 0);
            } else if (a->mUnk_84 == 2) {
                UnkStruct_020346f0 *p =
                    (UnkStruct_020346f0 *) func_ov002_021061b4((Unk020fb90c *) func_ov002_021061b8(a->mUnk_1cB));
                while (p != 0) {
                    if (p->vfunc_10() == 130) {
                        func_020914e4((Unk02092d04 *) p, 16);
                        break;
                    }
                    p = func_ov002_021061a8(p);
                }
            }
            func_0204f6b0(a->mUnk_1cB, a->mUnk_7e);
            a->mUnk_04 = 44;
            break;
        }
        case 44:
            a->mUnk_64 = a->mUnk_1cD->mUnk_08;
            h = a->mUnk_64;
            if (a->mUnk_68 != 0) {
                g = func_ov002_02108820(a->mUnk_68);
            } else if (a->mUnk_a0 != -1) {
                g = func_ov002_02108820(a->mUnk_9cB);
            }
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                if (a->mUnk_08 != 0) {
                    return 0;
                }
                i = a->mUnk_00->func_v86();
                if (a->mUnk_00->mUnk_b988 == 0xffff0000 && i != func_0204769c(data_020f44bc, g, 0)) {
                    i = 1;
                } else {
                    i = 0;
                }
                if (a->mUnk_1cD->mUnk_1a2b != 0 && a->mUnk_608 != 0) {
                    i = 0;
                }
                if (data_020f44bc->mUnk_6f38[h].mUnk_1c != data_020f44bc->mUnk_6f38[g].mUnk_1c) {
                    a->mUnk_a1 = 30;
                } else {
                    a->mUnk_a1 = 0;
                }
                if (a->mUnk_7c != 0) {
                    if (func_02007818(&a->mUnk_88B) != 0) {
                        func_020201cc(a->mUnk_00, 45);
                    } else if (a->mUnk_84 == 104) {
                        func_02020214(a->mUnk_00, 45);
                    } else if (a->mUnk_84 == 1) {
                        func_02020214(a->mUnk_00, 45);
                    } else if (a->mUnk_84 == 2) {
                        func_02020214(a->mUnk_00, 45);
                    } else {
                        s32 j = data_020f44bc->mUnk_6f38[h].mUnk_14 != 0 ? 1 : 0;
                        s32 k = data_020f44bc->mUnk_6f38[g].mUnk_13 != 0 ? 1 : 0;
                        s32 l = data_020f44bc->mUnk_6f38[g].mUnk_14 != 0 ? 1 : 0;
                        if (data_020f44bc->mUnk_6f38[h].mUnk_13 != 0) {
                            if (k != 0) {
                                func_0202017c(a->mUnk_00, a->mUnk_0c, 45);
                            } else {
                                func_02020130(a->mUnk_00, 45);
                            }
                        } else if (j != 0) {
                            if (l != 0) {
                                func_02020214(a->mUnk_00, 45);
                            } else {
                                func_0202017c(a->mUnk_00, a->mUnk_0c, 45);
                            }
                        } else if (k != 0) {
                            func_02020214(a->mUnk_00, 45);
                        } else if (l != 0) {
                            func_0202017c(a->mUnk_00, a->mUnk_0c, 45);
                        } else {
                            func_02020214(a->mUnk_00, 45);
                        }
                    }
                }
                func_020201f0(a->mUnk_00, 30);
                if (i != 0) {
                    a->mUnk_00->func_v85(30);
                }
                a->mUnk_1cD->mUnk_1a1c = 2;
                a->mUnk_1cD->mUnk_1a20 = 30;
                return 0;
            }
            if (a->mUnk_7c == 0 || func_02020278(a->mUnk_00) != 0) {
                if (func_02007818(&a->mUnk_88B) != 0) {
                    a->mUnk_a4 = func_020077ec(&a->mUnk_88B);
                } else {
                    a->mUnk_a4 = 0;
                }
                func_0201665c((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                func_02047be0(data_020f44bc, a->mUnk_0c);
                if (a->mUnk_608 == 0 || a->mUnk_1cD->mUnk_1a2b == 0 || h != g) {
                    func_020476d4(data_020f44bc, a->mUnk_1c);
                    a->mUnk_1c = 0;
                }
                func_020a5f58(data_020f4fb4, 0);
                func_020644b8(func_02064494());
                func_020b55d0((Unk020b5504 *) data_020f5004);
                if (a->mUnk_1cc == 0) {
                    a->mUnk_1d0 = 0;
                    a->mUnk_1cc = 0;
                }
                a->mUnk_634 = 0;
                *OFFSET_PTR(s32, func_ov002_02106120(), 0x2c) = 0;
                a->mUnk_638 = 0;
                if (*OFFSET_PTR(u8, func_ov002_02106120(), 0xd) == 0) {
                    Unk020f18b4 *x = func_ov002_02106114();
                    if (func_ov002_021060d0(x) == 0 && func_ov002_02106090(x) == 0 &&
                        func_0201a8a8(data_020f18b4, a->mUnk_0c, h, g) != 0) {
                        func_ov002_0210b854(a->mUnk_00, a->mUnk_0c, g);
                        a->mUnk_04 = 45;
                        return 0;
                    }
                }
                a->mUnk_04 = 46;
            } else {
                return 0;
            }
        case 45:
            if (a->mUnk_04 == 45) {
                return 0;
            }
        case 46: {
            s32 n;
            Unk0204efa8E v4;
            a->func_ov002_020fb854(0);
            n = *OFFSET_PTR(s32, data_020f18b8, 0);
            if (n >= 0x1000) {
                n = func_ov002_02106068(data_020f18b4, *OFFSET_PTR(s32, data_020f18b4, 0));
            }
            v4.mUnk_08 = 2;
            v4.mUnk_0c = 1;
            v4.mUnk_0d = *OFFSET_PTR(u8, data_020f18b8, 0xc);
            v4.mUnk_04 = n;
            v4.mUnk_0e = *OFFSET_PTR(u8, data_020f18b8, 0xd);
            if (a->mUnk_608 == 0) {
                v4.mUnk_0f = 0;
            } else {
                v4.mUnk_0f = 1;
            }
            if (n == 0) {
                v4.mUnk_10 = 1;
            } else {
                v4.mUnk_10 = 0;
            }
            if (a->mUnk_68 != 0) {
                v4.mUnk_00 = func_ov002_02108820(a->mUnk_68);
                if (a->mUnk_1c == 0) {
                    a->mUnk_1c = func_02047814(data_020f44bc, (Unk0204efa8A *) &v4, 0);
                }
                if (a->mUnk_a4 != 0) {
                    a->mUnk_a0 = func_02056854((Unk02056854A *) a->mUnk_1cD->mUnk_04);
                } else {
                    a->mUnk_a0 = func_0205689c(a->mUnk_1cD->mUnk_04, a->mUnk_6c);
                }
                i = func_0205687c(a->mUnk_1cD->mUnk_04, a->mUnk_a0);
            } else if (a->mUnk_a0 != -1) {
                v4.mUnk_00 = func_ov002_02108820(a->mUnk_9cB);
                if (a->mUnk_1c == 0) {
                    a->mUnk_1c = func_02047814(data_020f44bc, (Unk0204efa8A *) &v4, 0);
                }
                i = func_0205687c(a->mUnk_1cD->mUnk_04, a->mUnk_a0);
            }
            if (a->mUnk_1c != 0) {
                func_0204f5b4(a->mUnk_1cB);
            }
            g = func_ov002_0210605c(a->mUnk_1cB);
            func_0201a2f0(func_ov002_0210614c(), 0x41000000, g, 1);
            a->mUnk_00->mUnk_b98c = 1;
            a->mUnk_00->func_v83(func_0204769c(data_020f44bc, a->mUnk_1cD->mUnk_08, a->mUnk_1cB), 0);
            if (a->mUnk_a8 != 0) {
                if (((Unk02003260P *) i)->mUnk_14 != 0) {
                    func_02054120(a->mUnk_1cD->mUnk_19dc, 0);
                } else if (((Unk02003260P *) i)->mUnk_0e == 2) {
                    UnkStruct_020346f0 *p =
                        (UnkStruct_020346f0 *) func_ov002_021061b4((Unk020fb90c *) func_ov002_021061b8(a->mUnk_1cB));
                    while (p != 0) {
                        if (p->vfunc_10() == 130) {
                            func_020914e4((Unk02092d04 *) p, 16);
                            break;
                        }
                        p = func_ov002_021061a8(p);
                    }
                }
                func_0204f760(a->mUnk_1cB, ((Unk02003260P *) i)->mUnk_10);
            }
            a->mUnk_68 = 0;
            func_02007830(&a->mUnk_88B, 0);
            a->mUnk_9c = 0;
            a->mUnk_ab = func_ov002_02108254(a->mUnk_00, a->mUnk_0c, i, a->mUnk_1cD, a->mUnk_a2, a->mUnk_a8);
            func_ov002_02106d04(a, 0);
            if (a->mUnk_aa != 0) {
                func_ov002_020fbaf8(a, a->mUnk_1cD->mUnk_08);
            }
            func_ov002_0210727c(a->mUnk_00, a->mUnk_0c, a->mUnk_1c);
            if ((a->mUnk_00->mUnk_b9a6 & 4) > 0) {
                g = 1;
            } else {
                g = 0;
            }
            func_ov002_02108238(a->mUnk_00);
            if (g != 0) {
                a->mUnk_00->func_v49(1);
            }
            a->mUnk_08 = a->mUnk_a1 + 2;
            if (a->func_ov002_020fe284(i, a->mUnk_1cC) == 0) {
                func_ov002_021080ac(a->mUnk_00, 1, 0);
            }
            a->mUnk_04 = 47;
        }
        case 47: {
            UnkStruct_02007bc4 *p;
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                if (a->mUnk_08 != 0) {
                    break;
                }
                if (a->mUnk_a4 != 0) {
                    func_020202dc(a->mUnk_00, 45);
                } else {
                    s32 q = a->mUnk_64;
                    if (func_ov002_02106050()->mUnk_6f38[q].mUnk_14 != 0 &&
                        (a->mUnk_1cD->mUnk_1a68 == 0 || a->mUnk_1cD->mUnk_1a68B->mUnk_14 == 0)) {
                        func_02020150(a->mUnk_00, a->mUnk_0c, -1);
                    } else if (func_ov002_02106050()->mUnk_6f38[a->mUnk_64].mUnk_14 == 0 &&
                               (a->mUnk_1cD->mUnk_1a68 == 0 || a->mUnk_1cD->mUnk_1a68B->mUnk_14 != 0)) {
                        func_02020150(a->mUnk_00, a->mUnk_0c, -1);
                    } else if (a->mUnk_1cD->mUnk_1a68 != 0 && a->mUnk_1cD->mUnk_1a68B->mUnk_13 != 0) {
                        func_02020150(a->mUnk_00, a->mUnk_0c, -1);
                    } else {
                        func_020202dc(a->mUnk_00, 45);
                    }
                }
                a->mUnk_1cD->mUnk_1a1c = 1;
                a->mUnk_1cD->mUnk_1a20 = 40;
                break;
            }
            p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
            if (p != 0 && p->vfunc_08() == 1) {
                func_02012c44(p);
            }
            a->mUnk_11 = 0;
            a->mUnk_10 = a->mUnk_11;
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            if (a->mUnk_a9 != 0) {
                s32 q = 0;
                u32 r;
                r = a->mUnk_5e4;
                if (r != 0) {
                    a->mUnk_5e4 = 0;
                    data_020f18c8->vfunc_111(a->mUnk_0c, r, 0);
                    q = 1;
                } else if (func_0201af48(data_020f18b4, a->mUnk_1cD->mUnk_08, a->mUnk_a0, &r) != 0 && r != 0) {
                    data_020f18c8->vfunc_111(a->mUnk_0c, r, q);
                    q = 1;
                }
                if (q != 0 && a->mUnk_ab != 0) {
                    func_02015a0c((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                    a->mUnk_ab = 0;
                }
            }
            if (a->mUnk_aa != 0) {
                func_ov002_021080ac(a->mUnk_00, 1, 0);
                a->mUnk_04 = 74;
                a->mUnk_08 = 120;
                break;
            }
            if (a->mUnk_1cD->mUnk_08 == 127) {
                Vec3 v = func_02050244(a->mUnk_1c, func_0205687c(a->mUnk_1cD->mUnk_04, a->mUnk_a0));
                UnkStruct_02007bc4 *q = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 0);
                if (a->mUnk_a0 == 2) {
                    v.x += 0xa0000;
                    v.z -= 0xa0000;
                    func_02002bcc(data_020f1884, q, &v);
                    data_020f18c8->vfunc_14(a->mUnk_0c, 45, data_ov002_0210c8a4, 0);
                    a->mUnk_08 = 300;
                } else if (a->mUnk_a0 == 1) {
                    v.x -= 0xa0000;
                    v.z += 0xa0000;
                    func_02002bcc(data_020f1884, q, &v);
                    data_020f18c8->vfunc_14(a->mUnk_0c, 100, data_ov002_0210c8a8, 0);
                    a->mUnk_08 = 300;
                } else {
                    a->mUnk_08 = 0;
                }
                a->mUnk_04 = 48;
                break;
            }
            if (a->mUnk_1cD->mUnk_08 == 204) {
                a->mUnk_ab = 0;
                a->mUnk_04 = 48;
                a->mUnk_08 = 0;
                break;
            }
            a->mUnk_04 = 48;
            a->mUnk_08 = 0;
            break;
        }
        case 48: {
            UnkStruct_02007bc4 *p;
            if (a->mUnk_00->mUnk_b98c != 0 && func_02020238(a->mUnk_00) < 15) {
                a->mUnk_00->mUnk_b98c = 0;
                if (a->func_ov002_020fe5a0() != 0) {
                    a->mUnk_00->func_v83(a->mUnk_00->func_v87(), 0);
                }
            }
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 0);
            if (p != 0 && p->vfunc_198() != 0) {
                break;
            }
            if (func_02016ed4(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c)) == 0 &&
                a->mUnk_ab != 0) {
                func_02015a0c((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                a->mUnk_ab = 0;
            }
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            a->func_ov002_020fe4ec(1);
            a->mUnk_04 = 2;
            break;
        }
        case 54: {
            UnkStruct_02007bc4 *p;
            UnkStruct_02007bc4 *q;
            if (a->mUnk_08 < 10) {
                a->mUnk_08 = a->mUnk_08 + 1;
                break;
            }
            if (func_02007818(&a->mUnk_b0B) != 0) {
                p = (UnkStruct_02007bc4 *) a->mUnk_b0B.mUnk_00;
            } else {
                p = 0;
            }
            if (func_02007818(&a->mUnk_b8B) != 0) {
                q = (UnkStruct_02007bc4 *) a->mUnk_b8B.mUnk_00;
            } else {
                q = 0;
            }
            if ((p != 0 && p->vfunc_b0() == 0 && p->vfunc_08() != 3) || (q != 0 && q->vfunc_b0() == 0)) {
                a->mUnk_08 = a->mUnk_08 + 1;
                if (a->mUnk_08 <= 200) {
                    break;
                }
            }
            if (p != 0) {
                p->mUnk_418 &= 0xfffffc1f;
                p->mUnk_418 |= 0x100;
                func_0209ac60(6, func_02003810(data_020f1884, (s32) p), a->mUnk_ac);
            } else {
                func_0209ac38(6, a->mUnk_ac, 0, 0, 0, 0);
            }
            a->mUnk_04 = 55;
            break;
        }
        case 55:
            if (func_0209ac08(6) != 0) {
                break;
            }
            func_020026c0(data_020f1884, 0);
            func_0209abe0(6);
            a->mUnk_ac = 0;
            func_02007830(&a->mUnk_b0B, 0);
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe510(1);
            a->mUnk_04 = 2;
            break;
        case 56: {
            s32 j;
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            j = a->mUnk_08;
            if (j == 0) {
                s32 k = a->mUnk_c4[0].mUnk_00;
                s32 l = a->mUnk_c4[0].mUnk_04;
                s32 m;
                a->mUnk_c0 = a->mUnk_c0 - 1;
                for (m = 0; m < a->mUnk_c0; m++) {
                    a->mUnk_c4[m].mUnk_00 = a->mUnk_c4[m + 1].mUnk_00;
                    a->mUnk_c4[m].mUnk_04 = a->mUnk_c4[m + 1].mUnk_04;
                }
                func_0209ac38(3, 0x12e005b, k, l, 0, 0);
                a->mUnk_08 = 1;
                break;
            }
            a->mUnk_08 = j + 1;
            if (j <= 180) {
                break;
            }
            func_0209abe0(3);
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe510(1);
            a->mUnk_04 = 2;
            break;
        }
        case 58:
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                if (a->mUnk_08 != 0) {
                    break;
                }
                func_0209ac38(3, 0x12e0052,
                              func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), a->mUnk_5f4)->vfunc_30(), 0, 0, 0);
                break;
            }
            if (func_0209ac08(3) != 0) {
                break;
            }
            func_02070aac(data_020f4724, 7, 128, 96, 0);
            a->mUnk_04 = 59;
            break;
        case 59: {
            s32 j;
            if (func_020708b0(data_020f4724) != 0) {
                break;
            }
            if (data_020f4724->mUnk_09c != 0) {
                j = data_020f4724->mUnk_09c->vfunc_19();
            } else {
                j = -1;
            }
            if (j == 0) {
                UnkStruct_02007bc4 *p;
                UnkStruct_02007bc4 *q;
                func_0209abe0(3);
                p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                q = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), a->mUnk_5f4);
                if (p != 0 && p->vfunc_08() == 1 && q != 0 && q->vfunc_08() == 4) {
                    func_ov002_021089dc(a->mUnk_0c, q);
                }
                a->mUnk_08 = 120;
                a->mUnk_04 = 60;
                break;
            }
            if (j != 1) {
                break;
            }
            func_0209abe0(3);
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe510(1);
            a->mUnk_04 = 2;
            break;
        }
        case 60:
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe510(1);
            a->mUnk_04 = 2;
            break;
        case 61: {
            UnkStruct_02007bc4 *p =
                func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
            s32 h;
            if (p == 0) {
                h = 0;
            } else {
                h = func_02013fdc(p);
            }
            if (h != 0) {
                {
                    UnkStruct_02007bc4 *q;
                    if (func_02007818(&a->mUnk_5f8B) != 0) {
                        q = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
                    } else {
                        q = 0;
                    }
                    if (q == 0) {
                        h = 0;
                    } else if (q->vfunc_08() != 4) {
                        h = 0;
                    } else if (q->vfunc_d4() != 0) {
                        h = 0;
                    } else if (func_ov002_0210619c((UnkStruct_020346f0 *) q) != 0) {
                        h = 0;
                    } else {
                        h = 1;
                    }
                }
            }
            if (h == 0) {
                func_0209abe0(3);
                func_02007650(&a->mUnk_5f8B, 0);
                func_ov002_02106e8c(a->mUnk_00, 0);
                func_ov002_021080ac(a->mUnk_00, 0, 0);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
                a->func_ov002_020fe510(1);
                func_ov002_02106180(a->mUnk_1cB, 0);
                func_ov002_02106164(a->mUnk_1cB, 0);
                func_02007830(&a->mUnk_5f8B, 0);
                a->mUnk_04 = 2;
                break;
            }
            if (func_ov002_0210c0d4(a->mUnk_00) == 0) {
                break;
            }
            if (a->mUnk_08 > 0) {
                s32 j;
                UnkStruct_0209a610 *k;
                a->mUnk_08 = a->mUnk_08 - 1;
                if (a->mUnk_08 != 0) {
                    break;
                }
                j = func_020077b8(&a->mUnk_5f8B);
                if (func_ov002_0210623c(a) != 0) {
                    break;
                }
                if (j == 29) {
                    k = func_0209ac38(3, 0x12e0053, func_020076f8(&a->mUnk_5f8B), 0, 0, 0);
                    k->mUnk_f4 = 0;
                    k->mUnk_f6 = 0;
                    break;
                }
                if (j == 23) {
                    k = func_0209ac38(3, 0x12e0051, func_020076f8(&a->mUnk_5f8B), 0, 0, 0);
                    k->mUnk_f4 = 0;
                    k->mUnk_f6 = 0;
                    break;
                }
                if (j == 30) {
                    k = func_0209ac38(3, 0x12e0047, func_020076f8(&a->mUnk_5f8B), 0, 0, 0);
                    k->mUnk_f4 = 0;
                    k->mUnk_f6 = 0;
                    func_ov002_02106e8c(a->mUnk_00, 1);
                    break;
                }
                if (j == 7) {
                    k = func_0209ac38(3, 0x12e0047, func_020076f8(&a->mUnk_5f8B), 0, 0, 0);
                    k->mUnk_f4 = 0;
                    k->mUnk_f6 = 0;
                    func_ov002_02106e8c(a->mUnk_00, 1);
                    break;
                }
                k = func_0209ac38(3, 0x12e0043, func_020076f8(&a->mUnk_5f8B), 0, 0, 0);
                k->mUnk_f4 = 0;
                k->mUnk_f6 = 0;
                break;
            }
            if (func_ov002_0210623c(a) != 0) {
                a->mUnk_08 = 0;
                a->mUnk_04 = 62;
                break;
            }
            if (func_0209ac08(3) != 0) {
                break;
            }
            func_02070aac(data_020f4724, 7, 128, 96, 0);
            a->mUnk_08 = 0;
            a->mUnk_04 = 62;
            break;
        }
        case 62: {
            s32 j;
            if (a->mUnk_08 == 0) {
                UnkStruct_02007bc4 *p =
                    func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                s32 h;
                s32 k;
                if (p == 0) {
                    h = 0;
                } else {
                    h = func_02013fdc(p);
                }
                if (h != 0) {
                    {
                        UnkStruct_02007bc4 *q;
                        if (func_02007818(&a->mUnk_5f8B) != 0) {
                            q = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
                        } else {
                            q = 0;
                        }
                        if (q == 0) {
                            h = 0;
                        } else if (q->vfunc_08() != 4) {
                            h = 0;
                        } else if (q->vfunc_d4() != 0) {
                            h = 0;
                        } else if (func_ov002_0210619c((UnkStruct_020346f0 *) q) != 0) {
                            h = 0;
                        } else {
                            h = 1;
                        }
                    }
                }
                if (h == 0) {
                    func_0209abe0(3);
                    if (func_ov002_02106044()->mUnk_09c != 0) {
                        func_ov002_02106044()->mUnk_09c->vfunc_11(15);
                    }
                    a->mUnk_08 = 0x7d0;
                    break;
                }
                if (func_ov002_0210623c(a) != 0) {
                    k = 0;
                } else if (data_020f4724->mUnk_09c != 0) {
                    k = data_020f4724->mUnk_09c->vfunc_19();
                } else {
                    k = -1;
                }
                if (k == 0) {
                    p = func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                    if (p != 0) {
                        func_ov002_021061d0(p, 1);
                    }
                    func_0209abe0(3);
                    a->mUnk_08 = 0x3e8;
                    break;
                }
                if (k != 1) {
                    break;
                }
                p = func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
                if (p != 0) {
                    func_ov002_021061d0(p, 1);
                }
                func_0209abe0(3);
                a->mUnk_08 = 0x7d0;
                break;
            }
            j = a->mUnk_08;
            if (j >= 0x3e8 && j < 0x7d0) {
                s32 h;
                s32 k;
                Vec3 v;
                Unk02040018R v4;
                UnkStruct_02007bc4 *p;
                if (j != 0x424) {
                    a->mUnk_08 = j + 1;
                    break;
                }
                if (func_020708b0(data_020f4724) != 0) {
                    break;
                }
                {
                    UnkStruct_02007bc4 *q;
                    if (func_02007818(&a->mUnk_5f8B) != 0) {
                        q = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
                    } else {
                        q = 0;
                    }
                    if (q == 0) {
                        h = 0;
                    } else if (q->vfunc_08() != 4) {
                        h = 0;
                    } else if (q->vfunc_d4() != 0) {
                        h = 0;
                    } else if (func_ov002_0210619c((UnkStruct_020346f0 *) q) != 0) {
                        h = 0;
                    } else {
                        h = 1;
                    }
                }
                if (h == 0) {
                    a->mUnk_08 = 0x80c;
                    break;
                }
                k = func_020077b8(&a->mUnk_5f8B);
                if (k == 29) {
                    a->mUnk_04 = 67;
                    break;
                }
                if (k == 7) {
                    v = func_02053dd0(a->mUnk_20B, a->mUnk_1c);
                } else {
                    v = *func_020077c8(&a->mUnk_5f8B);
                }
                v4.mUnk_00 = 0;
                v4.mUnk_04 = v.x;
                v4.mUnk_08 = v.y;
                v4.mUnk_0c = v.z;
                v4.mUnk_10 = 0;
                v4.mUnk_12 = -1;
                {
                    Unk02003260A *u = func_020038b0(data_020f1884);
                    UnkStruct_020b7ac8 *w = 0;
                    if (u != 0) {
                        w = (UnkStruct_020b7ac8 *) func_02094888(u, &v4, a->mUnk_1cD);
                    }
                    a->mUnk_600 = w;
                }
                func_02007784(&a->mUnk_5f8B, (s32) a->mUnk_600, 0);
                func_0204fa44(a->mUnk_1cB, 1, 0);
                if (k == 30) {
                    if (func_02007818(&a->mUnk_5f8B) != 0) {
                        p = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
                    } else {
                        p = 0;
                    }
                    func_ov002_020fc014(a, 1, 0, p, 0, 0);
                } else {
                    if (func_02007818(&a->mUnk_5f8B) != 0) {
                        p = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
                    } else {
                        p = 0;
                    }
                    func_ov002_020fc014(a, 1, 0, p, 0, 1);
                }
                func_ov002_02106038((Unk02003260A *) a->mUnk_1c, 1);
                func_ov002_02106180(a->mUnk_1cB, 1);
                func_ov002_02106164(a->mUnk_1cB, 1);
                a->mUnk_08 = 0;
                a->mUnk_04 = 63;
                break;
            }
            if (j < 0x7d0) {
                break;
            }
            if (j != 0x80c) {
                a->mUnk_08 = a->mUnk_08 + 1;
                break;
            }
            if (func_020708b0(data_020f4724) != 0) {
                break;
            }
            func_02007650(&a->mUnk_5f8B, 0);
            func_ov002_02106e8c(a->mUnk_00, 0);
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe510(1);
            func_ov002_02106180(a->mUnk_1cB, 0);
            func_ov002_02106164(a->mUnk_1cB, 0);
            func_02007830(&a->mUnk_5f8B, 0);
            a->mUnk_04 = 2;
            break;
        }
        case 63:
            if (a->mUnk_08 == 0) {
                if (func_02007774(&a->mUnk_5f8B) == 0) {
                    break;
                }
                if (func_020077b8(&a->mUnk_5f8B) == 7) {
                    Vec3 v = *func_020077c8(&a->mUnk_5f8B);
                    v.z = v.z - v.y;
                    v.y = 0;
                    a->mUnk_20C->func_02053adc(&v, 20);
                }
                a->mUnk_08 = 1;
                break;
            }
            if (a->mUnk_20C->mUnk_8c != a->mUnk_20C->mUnk_90) {
                break;
            }
            func_02007754(&a->mUnk_5f8B);
            a->mUnk_08 = 0;
            a->mUnk_04 = 64;
            break;
        case 64:
            if (a->func_ov002_020fdeb4() != 0) {
                break;
            }
            func_0204fa44(a->mUnk_1cB, 0, 0);
            func_ov002_020fc014(a, 0, 0, 0, 0, 0);
            func_ov002_02106038((Unk02003260A *) a->mUnk_1c, 0);
            func_ov002_02106d04(a, 20);
            a->mUnk_04 = 65;
            break;
        case 65: {
            UnkStruct_02007bc4 *p;
            if (a->mUnk_20C->mUnk_8c != a->mUnk_20C->mUnk_90) {
                break;
            }
            func_020076c0(&a->mUnk_5f8B, 0);
            func_02007688(&a->mUnk_5f8B, 0);
            func_02007650(&a->mUnk_5f8B, 0);
            func_02007718(&a->mUnk_5f8B);
            func_0201a3d8(func_ov002_0210614c(), 0x11000011, 1);
            if (func_02007818(&a->mUnk_5f8B) != 0) {
                p = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
            } else {
                p = 0;
            }
            func_ov002_02108d70(a->mUnk_0c, p);
            func_02099b80(func_0209ac38(3, 0x12e0041, func_020076f8(&a->mUnk_5f8B), 0, 0, 0), 1, 0);
            a->mUnk_04 = 66;
            break;
        }
        case 66: {
            UnkStruct_02007bc4 *p;
            UnkStruct_02007bc4 *q;
            if (func_02007708(&a->mUnk_5f8B) == 0) {
                break;
            }
            if (func_02007818(&a->mUnk_5f8B) != 0) {
                p = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
            } else {
                p = 0;
            }
            func_02017244((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), p);
            if (func_02007818(&a->mUnk_5f8B) != 0) {
                q = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
            } else {
                q = 0;
            }
            if (q != 0) {
                q->vfunc_04();
            }
            if (a->mUnk_600 != 0) {
                delete a->mUnk_600;
            }
            a->mUnk_600 = 0;
            if (func_0209abc0(3) == 0) {
                func_0209abe0(3);
            }
            func_ov002_02106180(a->mUnk_1cB, 0);
            func_ov002_02106164(a->mUnk_1cB, 0);
            func_ov002_02106e8c(a->mUnk_00, 0);
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe510(1);
            func_02007830(&a->mUnk_5f8B, 0);
            a->mUnk_04 = 2;
            break;
        }
        case 67: {
            UnkStruct_02007bc4 *p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
            UnkStruct_02007bc4 *q;
            if (func_02016ed4(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c)) != 0) {
                Vec3 *v = p->vfunc_130();
                func_ov002_02108994(a->mUnk_0c, *v, 1, 0);
            }
            p->func_02008940();
            if (func_02007818(&a->mUnk_5f8B) != 0) {
                q = (UnkStruct_02007bc4 *) a->mUnk_5f8B.mUnk_00;
            } else {
                q = 0;
            }
            func_02002e6c(data_020f1884, q);
            q->vfunc_f8(p);
            func_0204fa44(a->mUnk_1cB, 1, 0);
            func_ov002_020fc014(a, 1, 0, q, 0, 0);
            func_ov002_02106038((Unk02003260A *) a->mUnk_1c, 1);
            func_ov002_02106180(a->mUnk_1cB, 1);
            func_ov002_02106164(a->mUnk_1cB, 1);
            a->func_ov002_020fe8b8(0, (UnkStruct_020346f0 *) q, 0, 0);
            a->mUnk_7c = 1;
            func_02007830(&a->mUnk_5f8B, 0);
            a->mUnk_04 = 68;
            break;
        }
        case 53:
        case 68:
            if (func_02017b74(&data_020f18ac->mUnk_60dc[data_020f18ac->mUnk_56e4], 0)->func_0200889c() == 0) {
                break;
            }
            a->mUnk_7f = 0;
            a->mUnk_04 = 2;
            break;
        case 57: {
            UnkStruct_02007bc4 *p =
                func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
            s32 h;
            if (p != 0) {
                func_ov002_021061d0(p, 1);
            }
            if (func_ov002_0210c0d4(a->mUnk_00) == 0) {
                break;
            }
            if (a->mUnk_588 != -1) {
                a->func_ov002_020fb14c();
                a->mUnk_08 = 0;
                a->mUnk_04 = 8;
                a->mUnk_588 = -1;
            }
            if (a->mUnk_5ec != 0) {
                a->mUnk_08 = 0;
                a->mUnk_04 = 41;
            }
            if (func_ov002_02106fc8(a->mUnk_00, a->mUnk_0c) == 0) {
                a->mUnk_12 = 0;
                func_0204ff28(a->mUnk_1cC, 0x7fff, 10);
                a->mUnk_1cD->mUnk_1a1c = 1;
                a->mUnk_1cD->mUnk_1a20 = 10;
                func_ov002_02107f2c(a->mUnk_00, 0);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
                a->func_ov002_020fe4a4(1);
                if (a->mUnk_634 > 0) {
                    data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_634, 0);
                }
                a->mUnk_04 = 2;
                a->mUnk_588 = -1;
            }
            p = func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
            if (p == 0) {
                h = 0;
            } else {
                h = func_02014038(p);
            }
            if (h == 0) {
                a->mUnk_12 = 0;
            }
            if (a->mUnk_12 != 0) {
                break;
            }
            func_0204ff28(a->mUnk_1cC, 0x7fff, 10);
            a->mUnk_1cD->mUnk_1a1c = 1;
            a->mUnk_1cD->mUnk_1a20 = 10;
            func_ov002_02107020(a->mUnk_00, a->mUnk_0c);
            func_ov002_02107f2c(a->mUnk_00, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            if (a->mUnk_634 > 0) {
                data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_634, 0);
            }
            a->mUnk_04 = 2;
            break;
        }
        case 6:
            if (func_ov002_020fc3a8(a) == 0) {
                break;
            }
            func_ov002_02107f2c(a->mUnk_00, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            a->mUnk_04 = 2;
            break;
        case 4:
            if (func_ov002_020fc3a8(a) == 0) {
                break;
            }
            if (func_0209ac08(3) != 0) {
                break;
            }
            func_0209abe0(3);
            a->mUnk_04 = 5;
            break;
        case 5:
            func_ov002_02107f2c(a->mUnk_00, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            if (a->mUnk_634 > 0) {
                data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_634, 0);
            }
            a->mUnk_04 = 2;
            break;
        case 35:
            if (func_ov002_020fc3a8(a) == 0) {
                break;
            }
            a->mUnk_04 = 36;
            break;
        case 36:
            if (func_ov002_02108898(a->mUnk_0c) > 0) {
                func_ov002_02107048(a->mUnk_00, a->mUnk_0c, 1);
                a->mUnk_04 = 34;
                break;
            }
            func_ov002_02107f2c(a->mUnk_00, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            if (a->mUnk_1d0 != 0) {
                data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_1d0, 0);
            }
            a->mUnk_04 = 2;
            break;
        case 49:
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                if (a->mUnk_08 != 0) {
                    break;
                }
                if (func_020176e4((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) == 1) {
                    func_0209ac38(3, 0x12e0038, 0, 0, 0, 0);
                    break;
                }
                func_0209ac38(3, 0x12e0039, 0, 0, 0, 0);
                break;
            }
            if (func_0209ac08(3) != 0) {
                break;
            }
            func_02070aac(data_020f4724, 7, 128, 96, 0);
            a->mUnk_08 = 0;
            a->mUnk_04 = 50;
            break;
        case 50: {
            s32 j = a->mUnk_08;
            if (j == 0) {
                s32 k;
                if (data_020f4724->mUnk_09c != 0) {
                    k = data_020f4724->mUnk_09c->vfunc_19();
                } else {
                    k = -1;
                }
                if (k == 0) {
                    func_0209abe0(3);
                    a->mUnk_08 = 0x3e8;
                    break;
                }
                if (k != 1) {
                    break;
                }
                func_0209abe0(3);
                a->mUnk_08 = 0x7d0;
                break;
            }
            if (j >= 0x3e8 && j < 0x7d0) {
                if (j != 0x424) {
                    a->mUnk_08 = j + 1;
                    break;
                }
                if (func_020708b0(data_020f4724) != 0) {
                    break;
                }
                a->mUnk_04 = 51;
                a->mUnk_5e2 = 0;
                a->mUnk_08 = 60;
                break;
            }
            if (j < 0x7d0) {
                break;
            }
            if (j != 0x80c) {
                a->mUnk_08 = a->mUnk_08 + 1;
                break;
            }
            if (func_020708b0(data_020f4724) != 0) {
                break;
            }
            func_ov002_02108bc0(a->mUnk_0c);
            a->mUnk_04 = 52;
            a->mUnk_08 = 60;
            break;
        }
        case 51:
            if (func_020176e4((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) != 0) {
                s32 j = a->mUnk_5e2;
                s32 k;
                if (j > 0) {
                    a->mUnk_5e2 = j - 1;
                    break;
                }
                if (func_ov002_020fc264(a, &k, 1) != 0) {
                    func_020172b4((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), k);
                }
                a->mUnk_5e2 = func_020b2bd4(&data_020f44bc->mUnk_04, 25) + 5;
                break;
            }
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->func_ov002_020fe4ec(1);
            a->mUnk_04 = 2;
            break;
        case 52:
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4ec(1);
            a->mUnk_68 = 0;
            func_02007830(&a->mUnk_88B, 0);
            a->mUnk_9c = 0;
            a->mUnk_04 = 2;
            break;
        case 39: {
            s32 j;
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            j = a->mUnk_08;
            if (j < 30) {
                a->mUnk_08 = j + 1;
            } else if (j == 30) {
                UnkStruct_02007bc4 *p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
                if (p != 0) {
                    p->vfunc_3c(27);
                }
                a->mUnk_08 = a->mUnk_08 + 1;
                a->mUnk_5e2 = 0;
            } else if (j < 90) {
                a->mUnk_08 = j + 1;
            } else if (j == 90) {
                func_0209ac38(3, 0x12e0033, 0, 0, 0, 0);
                a->mUnk_08 = 900;
            } else if (j == 900) {
                s32 k;
                if (func_0209ac08(3) != 0) {
                    break;
                }
                func_0209abe0(3);
                while (func_020176e4((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) != 0) {
                    if (func_ov002_020fc264(a, &k, 1) != 0) {
                        func_020172b4((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), k);
                    }
                }
                a->mUnk_1cD->mUnk_1a1c = 2;
                a->mUnk_1cD->mUnk_1a20 = 60;
                func_02020214(a->mUnk_00, 60);
                func_020201f0(a->mUnk_00, 60);
                a->mUnk_08 = 901;
            } else if (j >= 901 && j < 970) {
                s32 k;
                s32 l;
                a->mUnk_08 = a->mUnk_08 + 1;
                if (a->mUnk_08 != 970) {
                    break;
                }
                k = func_0201a62c(data_020f18b0, 0x11000013);
                a->mUnk_5e8B = (Unk020f18ac *) func_020b2118(0x56e0);
                l = func_02001f94(data_020f187c, a->mUnk_5e8B, 0x260c, 0);
                if (l == 0) {
                    DC_FlushRange(a->mUnk_5e8B, 0x260c);
                    *OFFSET_PTR(u16, a->mUnk_5e8B, 10) = *OFFSET_PTR(u16, data_020f18ac, 10);
                    func_02015730(data_020f18ac, a->mUnk_5e8B);
                } else if ((u32) (l - 1) <= 1) {
                    func_02019fcc(a->mUnk_5e8B);
                    func_02015730(data_020f18ac, a->mUnk_5e8B);
                    func_020b20cc(a->mUnk_5e8B);
                    a->mUnk_5e8B = 0;
                } else if ((u32) (l - 3) <= 2) {
                    func_020b20cc(a->mUnk_5e8B);
                    a->mUnk_5e8B = 0;
                    a->mUnk_08 = 0;
                    a->mUnk_04 = 86;
                    break;
                }
                if (a->mUnk_5e8B != 0) {
                    l = func_02001f94(data_020f187c, OFFSET_PTR(Unk02014c24, a->mUnk_5e8B, 0x260c), 0x30d4, 1);
                    if (l == 0) {
                        DC_FlushRange(OFFSET_PTR(Unk02014c24, a->mUnk_5e8B, 0x260c), 0x30d4);
                        func_02019d14(data_020f18ac, OFFSET_PTR(Unk02014c24, a->mUnk_5e8B, 0x260c));
                        func_020b20cc(a->mUnk_5e8B);
                    } else if ((u32) (l - 1) <= 1) {
                        func_02019e10(OFFSET_PTR(Unk02014c24, a->mUnk_5e8B, 0x260c));
                        func_02019d14(data_020f18ac, OFFSET_PTR(Unk02014c24, a->mUnk_5e8B, 0x260c));
                        func_020b20cc(a->mUnk_5e8B);
                        a->mUnk_5e8B = 0;
                    } else if ((u32) (l - 3) <= 2) {
                        func_020b20cc(a->mUnk_5e8B);
                        a->mUnk_5e8B = 0;
                        a->mUnk_08 = 0;
                        a->mUnk_04 = 86;
                        break;
                    }
                }
                if (k == 0) {
                    a->mUnk_5e8B = 0;
                }
                k = (s32) func_ov002_02106034((Unk020fb90c *) func_ov002_02106120());
                if (k >= 0x1039 && k <= 0x103f) {
                    a->mUnk_08 = 4000;
                } else {
                    a->mUnk_08 = 1000;
                }
            } else if (j >= 1000 && j < 1030) {
                UnkStruct_0209a610 *k;
                a->mUnk_08 = a->mUnk_08 + 1;
                if (a->mUnk_08 != 1030) {
                    break;
                }
                if (a->mUnk_5e8B == 0) {
                    a->mUnk_08 = 3000;
                    break;
                }
                func_020202dc(a->mUnk_00, 1);
                a->mUnk_1cD->mUnk_1a28 = 1;
                func_0204ff28(a->mUnk_1cC, 0, 0);
                k = func_0209ac38(3, 0x12e0013, 0, 0, 0, 0);
                k->mUnk_f4 = 0;
                k->mUnk_f6 = 0;
                func_02070aac(data_020f4724, 7, 128, 96, 0);
                a->mUnk_08 = 2000;
            } else if (j == 2000) {
                s32 k;
                if (data_020f4724->mUnk_09c != 0) {
                    k = data_020f4724->mUnk_09c->vfunc_19();
                } else {
                    k = -1;
                }
                if (k == 0) {
                    func_0209abe0(3);
                    a->mUnk_08 = 3000;
                } else if (k == 1) {
                    a->mUnk_5e8B = 0;
                    func_0209abe0(3);
                    a->mUnk_08 = 3000;
                }
            } else if (j >= 3000 && j < 3060) {
                a->mUnk_08 = a->mUnk_08 + 1;
                if (a->mUnk_08 == 3050) {
                    func_02020214(a->mUnk_00, 1);
                    func_020201f0(a->mUnk_00, 1);
                }
            } else if (j == 3060) {
                if (a->mUnk_5e8B != 0) {
                    a->mUnk_5e8B = 0;
                    func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18f8);
                } else {
                    func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18fc);
                }
            } else if (j >= 4000 && j < 4030) {
                UnkStruct_0209a610 *k;
                a->mUnk_08 = a->mUnk_08 + 1;
                if (a->mUnk_08 != 4030) {
                    break;
                }
                if (a->mUnk_5e8B == 0) {
                    func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18d4);
                    break;
                }
                a->mUnk_5e8B = 0;
                func_020202dc(a->mUnk_00, 1);
                a->mUnk_1cD->mUnk_1a28 = 1;
                func_0204ff28(a->mUnk_1cC, 0, 0);
                k = func_0209ac38(3, 0x12e0008, 0, 0, 0, 0);
                k->mUnk_f4 = 0;
                k->mUnk_f6 = 0;
                func_02070aac(data_020f4724, 7, 128, 96, 0);
                a->mUnk_08 = 4100;
            } else if (j == 4100) {
                s32 k;
                if (data_020f4724->mUnk_09c != 0) {
                    k = data_020f4724->mUnk_09c->vfunc_19();
                } else {
                    k = -1;
                }
                if (k == 0) {
                    func_0209abe0(3);
                    a->mUnk_08 = 5000;
                } else if (k == 1) {
                    func_0209abe0(3);
                    a->mUnk_08 = 6000;
                }
            } else if (j >= 5000 && j < 6000) {
                a->mUnk_08 = a->mUnk_08 + 1;
                if (a->mUnk_08 == 5050) {
                    func_02020214(a->mUnk_00, 1);
                    func_020201f0(a->mUnk_00, 1);
                    func_0201e320(data_020f18c8, *OFFSET_PTR(s32, data_020f18b8, 0));
                    func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18f8);
                }
            } else if (j >= 6000 && j < 7000) {
                a->mUnk_08 = a->mUnk_08 + 1;
                if (a->mUnk_08 == 6050) {
                    func_02020214(a->mUnk_00, 1);
                    func_020201f0(a->mUnk_00, 1);
                    func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18fc);
                }
            }
            if (a->mUnk_08 <= 60) {
                break;
            }
            if (a->mUnk_5e2 > 0) {
                a->mUnk_5e2 = a->mUnk_5e2 - 1;
                break;
            }
            {
                s32 k;
                if (func_ov002_020fc264(a, &k, 1) != 0) {
                    func_020172b4((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), k);
                }
            }
            a->mUnk_5e2 = func_020b2bd4(&data_020f44bc->mUnk_04, 25) + 5;
            break;
        }
        case 41:
            a->mUnk_08 = a->mUnk_08 + 1;
            if (a->mUnk_08 < 60) {
                break;
            }
            if (a->mUnk_08 == 60) {
                s32 j;
                UnkStruct_020519cc *p;
                UnkStruct_020346f0 *q;
                data_020f18c8->vfunc_85(60);
                j = *OFFSET_PTR(s32, data_020f18b8, 0x28);
                if (j == 0) {
                    j = 0x12e0009;
                }
                if (func_0209ac08(3) == 0) {
                    func_0209abe0(3);
                }
                func_0209ac38(3, j, 0, 0, 0, 0);
                p = a->mUnk_1cB;
                for (q = (UnkStruct_020346f0 *) func_ov002_02106024((Unk020fb90c *) func_ov002_02106028(p)); q != 0;
                     q = (UnkStruct_020346f0 *) func_ov002_02105fec(q)) {
                    func_ov002_02105ff8((Unk02003260A *) q, 0);
                }
                for (q = (UnkStruct_020346f0 *) func_ov002_02105fe8((Unk020fb90c *) p->vfunc_10()); q != 0;
                     q = func_ov002_02105fdc(q)) {
                    func_ov002_02105ff8((Unk02003260A *) q, 0);
                }
                for (q = (UnkStruct_020346f0 *) func_ov002_021061b4((Unk020fb90c *) func_ov002_021061b8(p)); q != 0;
                     q = func_ov002_021061a8(q)) {
                    func_ov002_02105ff8((Unk02003260A *) q, 0);
                }
                for (q = (UnkStruct_020346f0 *) func_ov002_02105fcc((Unk020fb90c *) func_ov002_02105fd0(p)); q != 0;
                     q = (UnkStruct_020346f0 *) func_ov002_02105fc0(q)) {
                    func_ov002_02105ff8((Unk02003260A *) q, 0);
                }
                func_0204f930(a->mUnk_1cD, 1, 120);
                func_020201f0(a->mUnk_00, 120);
                break;
            }
            if (func_0209ac08(3) == 0) {
                func_0209abe0(3);
            }
            if (a->mUnk_08 <= 200) {
                break;
            }
            if (func_0209abc0(3) == 0) {
                break;
            }
            func_02020214(a->mUnk_00, 1);
            func_020201f0(a->mUnk_00, 1);
            func_020186dc((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 1);
            a->mUnk_00->func_v106(1);
            data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_5ec, 0);
            a->mUnk_5ec = 0;
            a->mUnk_04 = 42;
            break;
        case 69:
            if (a->mUnk_1e8 != 0) {
                UnkStruct_020fae10 *p;
                a->mUnk_1e8->func_ov002_020faa4c();
                if (a->mUnk_1e8->func_ov002_020fad88() == 0) {
                    break;
                }
                p = a->mUnk_1e8;
                if (p != 0) {
                    p->func_ov002_020fad98();
                    func_020b20cc(p);
                }
                a->mUnk_1e8 = 0;
                a->mUnk_1d4 = 0;
                a->mUnk_430 = func_02045ad8(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34),
                                            ((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]));
                a->mUnk_04 = 71;
            } else {
                if (func_02020430(a->mUnk_00) != 0) {
                    a->mUnk_418 = a->mUnk_428->mUnk_314;
                    a->mUnk_41c = a->mUnk_428->mUnk_308;
                    a->mUnk_420 = a->mUnk_428->mUnk_304;
                    a->mUnk_424 = func_020a696c(a->mUnk_428);
                }
                if (func_02020278(a->mUnk_00) == 0) {
                    b = 1;
                    break;
                }
                if (a->mUnk_42c != 0xffff0000) {
                    a->mUnk_00->func_v84(a->mUnk_42c, 0);
                }
                {
                    UnkStruct_0204774c *p = func_020a60fc(a->mUnk_428);
                    UnkStruct_02053f40 *q = (UnkStruct_02053f40 *) data_020f44bc->mUnk_6f18;
                    Vec3 v1;
                    Vec3 v2;
                    Vec3 v3;
                    Vec3 m;
                    func_020b1468(&m, 0x11000, 0, 0xc800);
                    v1 = p->mUnk_19ec;
                    v2.x = v1.x;
                    v2.y = v1.y;
                    v2.z = v1.z;
                    func_020b1434(&m, &v2);
                    q->func_02053adc(&m, 0);
                }
                func_020202dc(a->mUnk_00, 30);
                a->mUnk_1d4 = 0;
                a->mUnk_04 = 70;
            }
        case 70:
            if (func_02020414(a->mUnk_00) == 0 || func_020203f8(a->mUnk_00) == 0) {
                b = 1;
                break;
            }
            a->mUnk_04 = 71;
        case 71:
            if (func_02020278(a->mUnk_00) == 0) {
                b = 1;
                break;
            }
            if ((func_02001af4(&data_020f1878->mUnk_1c) & 8) != 0 && func_020a6afc(a->mUnk_428) != 0) {
                a->mUnk_428->mUnk_333 = 1;
            }
            g = func_020a63b8(a->mUnk_428);
            func_02045ae8(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34), ((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]),
                          7);
            if (a->mUnk_416 != 0) {
                a->mUnk_418 = a->mUnk_428->mUnk_314;
                a->mUnk_41c = a->mUnk_428->mUnk_308;
                a->mUnk_420 = a->mUnk_428->mUnk_304;
                a->mUnk_424 = func_020a696c(a->mUnk_428);
            }
            if (g == 6 || a->mUnk_1d4 != 0) {
                if (a->mUnk_428->mUnk_010 == 0) {
                    a->mUnk_414 = 0;
                    a->mUnk_415 = 1;
                    a->mUnk_00->func_v41(a->mUnk_0c);
                    func_02020214(a->mUnk_00, 10);
                    a->mUnk_04 = 73;
                } else {
                    func_02020214(a->mUnk_00, 1);
                    a->mUnk_04 = 72;
                }
                b = 1;
                break;
            }
            if (g == 4) {
                a->mUnk_414 = 1;
                a->mUnk_415 = 0;
                a->mUnk_00->func_v41(a->mUnk_0c);
                func_02020214(a->mUnk_00, 30);
                a->mUnk_04 = 73;
                break;
            }
            if (g == 5) {
                a->mUnk_414 = 0;
                a->mUnk_415 = 0;
                a->mUnk_00->func_v41(a->mUnk_0c);
                func_02020214(a->mUnk_00, 30);
                a->mUnk_04 = 73;
                break;
            }
            if (g == 3) {
                b = 1;
                break;
            }
            if (g != 2) {
                break;
            }
            c = 1;
            break;
        case 72: {
            UnkStruct_0204774c *q;
            UnkStruct_020a7828 *p;
            func_ov002_020fc1e4(a, 0);
            func_ov002_020fc164(a, 0);
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            a->mUnk_3f4.mUnk_04 = a->mUnk_428->mUnk_010;
            a->mUnk_3f4.mUnk_0a = 1;
            a->mUnk_3f4.mUnk_0c = func_020a696c(a->mUnk_428);
            a->mUnk_3f4.mUnk_10 = a->mUnk_428->mUnk_304;
            a->mUnk_3f4.mUnk_14 = a->mUnk_00->mUnk_bfa8->mUnk_204;
            a->mUnk_3f4.mUnk_18 = a->mUnk_428->mUnk_314;
            a->mUnk_3f4.mUnk_1c = a->mUnk_428->mUnk_308;
            if (a->mUnk_428->mUnk_2e8 == 0) {
                q = func_020a60fc(a->mUnk_428);
                func_0201a104(data_020f18b0, 0x14000003, q->func_v69());
            }
            p = a->mUnk_428;
            if (p != 0) {
                delete p;
            }
            a->mUnk_428 = 0;
            if (func_ov002_02106158()->mUnk_0c[a->mUnk_3f4.mUnk_04].mUnk_17 == 0) {
                func_020644a0(func_02064494(), 0);
            } else {
                func_020644b8(func_02064494());
            }
            func_020707c8(a->mUnk_00->mUnk_bfa8);
            func_02070788(a->mUnk_00->mUnk_bfa8);
            a->func_ov002_020fb350();
            a->mUnk_04 = 69;
            break;
        }
        case 73: {
            UnkStruct_020a7828 *p;
            func_ov002_020fc1e4(a, 0);
            func_ov002_020fc164(a, 0);
            if (func_02020278(a->mUnk_00) == 0) {
                b = 1;
                break;
            }
            func_02045ae8(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34), ((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]),
                          a->mUnk_430);
            if (a->mUnk_414 != 0) {
                func_ov002_02106210(func_ov002_02106230(), a->mUnk_0c)->mUnk_610[a->mUnk_3f4.mUnk_04] = 1;
            }
            if (a->mUnk_416 != 0) {
                a->mUnk_418 = a->mUnk_428->mUnk_314;
                a->mUnk_41c = a->mUnk_428->mUnk_308;
                a->mUnk_420 = a->mUnk_428->mUnk_304;
                a->mUnk_424 = func_020a696c(a->mUnk_428);
                func_0201a564(data_020f18b0, 0x11200014, a->mUnk_418);
                func_0201a564(data_020f18b0, 0x11200015, a->mUnk_41c);
                func_0201a234(data_020f18b0, 0x13200001, a->mUnk_420);
                if (func_0201a62c(data_020f18b0, 0x11200014) < a->mUnk_418) {
                    a->mUnk_417 = 1;
                } else {
                    a->mUnk_417 = 0;
                }
            }
            if (a->mUnk_428->mUnk_2e8 == 0) {
                UnkStruct_0204774c *q = func_020a60fc(a->mUnk_428);
                func_0201a104(data_020f18b0, 0x14000003, q->func_v69());
            }
            p = a->mUnk_428;
            if (p != 0) {
                delete p;
            }
            a->mUnk_428 = 0;
            if (func_ov002_02106158()->mUnk_0c[a->mUnk_3f4.mUnk_04].mUnk_17 == 0) {
                func_020644a0(func_02064494(), 0);
            } else {
                func_020644b8(func_02064494());
            }
            func_ov002_02106d04(a, 0);
            ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
            func_ov002_020fc1e4(a, 0);
            func_ov002_020fc164(a, 0);
            func_02015834((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
            func_020707c8(a->mUnk_00->mUnk_bfa8);
            func_02070788(a->mUnk_00->mUnk_bfa8);
            func_ov002_02106eb0(a->mUnk_00);
            func_0200188c(data_020f1878, 0);
            a->mUnk_3f0 = 0;
            func_02045b18(OFFSET_PTR(UnkStruct_02045bc0, a->mUnk_00, 0x34), ((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]),
                          1);
            func_0201ff94(data_020f18c8, 127);
            func_0201e6f0(OFFSET_PTR(Unk0201e754, data_020f18c8, 8));
            func_0201e584(OFFSET_PTR(Unk0201e754, data_020f18c8, 8), 6);
            data_020f18c8->vfunc_85(0);
            if (a->mUnk_1c != 0) {
                func_0204f5b4(a->mUnk_1cB);
            }
            if (a->mUnk_1c != 0) {
                a->mUnk_1cD->mUnk_1a1c = 1;
                a->mUnk_1cD->mUnk_1a20 = 30;
            }
            func_020202dc(a->mUnk_00, 30);
            a->mUnk_04 = 2;
            break;
        }
        case 74: {
            UnkStruct_02007bc4 *p;
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            a->func_ov002_020fe4ec(1);
            p = func_02017b74((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 0);
            if (p != 0 && p->vfunc_198() != 0) {
                break;
            }
            a->mUnk_00->func_v92(1, 0);
            a->mUnk_04 = 75;
            break;
        }
        case 75:
            if (a->mUnk_00->func_v93() != 0) {
                break;
            }
            a->mUnk_00->mUnk_b98c = 0;
            a->mUnk_00->func_v83(a->mUnk_00->func_v87(), 0);
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v92(0, 0);
            a->mUnk_aa = 0;
            a->mUnk_04 = 2;
            break;
        case 76: {
            s32 j;
            s32 k;
            s32 l;
            if (a->mUnk_08 == 0) {
                if (a->mUnk_00->func_v93() != 0) {
                    break;
                }
                func_02020214(a->mUnk_00, 60);
                a->mUnk_08 = 1;
                break;
            }
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            func_02019920((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]]),
                          (&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_9ec);
            a->mUnk_00->func_v92(0, 0);
            func_02070788(a->mUnk_00->mUnk_bfa8);
            j = a->mUnk_610;
            k = a->mUnk_614;
            l = a->mUnk_1cD->mUnk_1a68B->mUnk_1c;
            if (l == 12) {
                func_0201a564(data_020f18b0, 0x11200018, j);
                func_0201a564(data_020f18b0, 0x11200019, k);
            } else if (l == 20) {
                func_0201a564(data_020f18b0, 0x11200016, j);
                func_0201a564(data_020f18b0, 0x11200017, k);
            }
            func_0201c324(data_020f18b8, 0x1000cb, j);
            func_0201c324(data_020f18b8, 0x1000cc, k);
            if (a->mUnk_608 != 0) {
                data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_608, 0);
            }
            a->mUnk_608 = 0;
            a->mUnk_04 = 2;
            break;
        }
        case 77: {
            s32 j;
            s32 k;
            s32 l;
            if (a->mUnk_08 == 0) {
                UnkStruct_0209a610 *m;
                if (func_02020414(a->mUnk_00) == 0) {
                    break;
                }
                if (func_020203f8(a->mUnk_00) == 0) {
                    break;
                }
                if (func_ov002_0210c0d4(a->mUnk_00) == 0) {
                    break;
                }
                j = 0;
                l = a->mUnk_1cD->mUnk_1a68B->mUnk_1c;
                if (l == 12) {
                    j = 0xdb0018;
                } else if (l == 20) {
                    j = 0xd90016;
                }
                m = func_0209ac38(3, j, 0, 0, 0, 0);
                m->mUnk_f4 = 0;
                m->mUnk_f6 = 0;
                func_02070aac(data_020f4724, 7, 128, 96, 0);
                a->mUnk_08 = 1;
                break;
            }
            if (a->mUnk_08 == 1) {
                if (data_020f4724->mUnk_09c != 0) {
                    k = data_020f4724->mUnk_09c->vfunc_19();
                } else {
                    k = -1;
                }
                if (k == 0) {
                    func_0209abe0(3);
                    func_02020214(a->mUnk_00, 60);
                    a->mUnk_00->func_v85(60);
                    a->mUnk_08 = 2;
                    break;
                }
                if (k != 1) {
                    break;
                }
                func_0209abe0(3);
                func_0204ff28(a->mUnk_1cC, 0x7fff, 10);
                a->mUnk_1cD->mUnk_1a1c = 1;
                a->mUnk_1cD->mUnk_1a20 = 10;
                func_ov002_02107f2c(a->mUnk_00, 0);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
                a->func_ov002_020fe4a4(1);
                a->mUnk_12 = 0;
                a->mUnk_04 = 2;
                break;
            }
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            func_02070788(a->mUnk_00->mUnk_bfa8);
            a->mUnk_60d = 1;
            a->mUnk_aa = 0;
            j = a->mUnk_610;
            k = a->mUnk_614;
            l = a->mUnk_1cD->mUnk_1a68B->mUnk_1c;
            if (l == 12) {
                func_0201a564(data_020f18b0, 0x11200018, j);
                func_0201a564(data_020f18b0, 0x11200019, k);
            } else if (l == 20) {
                func_0201a564(data_020f18b0, 0x11200016, j);
                func_0201a564(data_020f18b0, 0x11200017, k);
            }
            func_0201c324(data_020f18b8, 0x1000cb, j);
            func_0201c324(data_020f18b8, 0x1000cc, k);
            data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_608, 0);
            a->mUnk_608 = 0;
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            a->mUnk_12 = 0;
            a->mUnk_04 = 1;
            break;
        }
        case 78: {
            UnkStruct_02007bc4 *p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
            s32 j = a->mUnk_08;
            if (j == 0) {
                if (p != 0) {
                    a->mUnk_624 = p->vfunc_138();
                    func_02002d48(data_020f1884, p, 0x3244, 0x3244);
                    p->func_02008308(1);
                }
                a->mUnk_00->func_v92(6, 0);
                a->mUnk_00->func_v85(30);
                a->mUnk_00->func_v84(0x301030, 0);
                a->mUnk_08 = 1;
                break;
            }
            if (j < 0x200) {
                if ((j & 16) == 0 && a->mUnk_00->func_v93() == 0) {
                    a->mUnk_00->func_v92(0, 0);
                    a->mUnk_08 = a->mUnk_08 | 16;
                }
                if ((a->mUnk_08 & 0x100) == 0 && func_0201e4b4(OFFSET_PTR(Unk0201e754, data_020f18c8, 8)) == 0) {
                    a->mUnk_08 = a->mUnk_08 | 0x100;
                }
                if (a->mUnk_08 != 0x111) {
                    break;
                }
                if (p != 0) {
                    p->func_020082d4();
                    func_02002d48(data_020f1884, p, a->mUnk_624, 0x1ac);
                }
                a->mUnk_08 = 0x200;
                break;
            }
            if (p != 0 && p->vfunc_b0() == 0) {
                break;
            }
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            a->mUnk_04 = 2;
            break;
        }
        case 79: {
            UnkStruct_02007bc4 *p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
            s32 j = a->mUnk_08;
            if (j == 0) {
                Unk020af558A *q;
                a->mUnk_00->func_v85(120);
                func_02002d48(data_020f1884, p, 0x3244, 0x3244);
                q = new Unk020af558A;
                a->mUnk_620 = q;
                func_020af5cc(a->mUnk_620, p, a->mUnk_61c);
                a->mUnk_08 = 1;
                break;
            }
            if (j == 1) {
                func_020af688(a->mUnk_620);
                if (func_020af57c(a->mUnk_620) == 0) {
                    break;
                }
                p->func_02008308(1);
                a->mUnk_08 = 2;
                break;
            }
            if (j == 2) {
                Unk020af558A *q;
                func_020af688(a->mUnk_620);
                if (func_020af59c(a->mUnk_620) == 0) {
                    break;
                }
                q = a->mUnk_620;
                if (q != 0) {
                    delete q;
                }
                a->mUnk_620 = 0;
                a->mUnk_00->func_v92(7, 0);
                a->mUnk_00->func_v84(0x341033, 0);
                a->mUnk_08 = 3;
                break;
            }
            if (j == 3) {
                if (a->mUnk_00->func_v93() != 0) {
                    break;
                }
                if (func_0201e4b4(OFFSET_PTR(Unk0201e754, data_020f18c8, 8)) != 0) {
                    break;
                }
                a->mUnk_00->func_v92(0, 0);
                p->func_020082d4();
                a->mUnk_08 = 4;
                break;
            }
            if (j != 4) {
                break;
            }
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            a->mUnk_04 = 2;
            break;
        }
        case 81: {
            UnkStruct_02007bc4 *p = func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
            s32 j = a->mUnk_08;
            if (j == 0) {
                if (p != 0) {
                    Vec3 *v;
                    Unk02040018R k;
                    Unk02003260A *m;
                    p->func_02008308(0);
                    a->mUnk_624 = p->vfunc_138();
                    func_02002d48(data_020f1884, p, 0x3244, 0x3244);
                    v = p->vfunc_130();
                    k.mUnk_00 = a->mUnk_62c;
                    k.mUnk_04 = v->x;
                    k.mUnk_08 = v->y + 0x3000;
                    k.mUnk_0c = v->z + 0x200;
                    k.mUnk_10 = 0;
                    k.mUnk_12 = 0;
                    m = func_020038b0(data_020f1884);
                    if (m != 0) {
                        m = func_020b0364(m, &k, (Unk02003260C *) p->mUnk_2f8, p);
                    }
                    a->mUnk_630 = m;
                }
                a->mUnk_08 = 1;
                break;
            }
            if (j == 1) {
                if (p != 0 && p->vfunc_b0() == 0) {
                    break;
                }
                a->mUnk_08 = 2;
                break;
            }
            if (j == 2) {
                if (p != 0) {
                    func_02002d48(data_020f1884, p, a->mUnk_624, 0x1ac);
                }
                if (a->mUnk_630 != 0) {
                    delete a->mUnk_630;
                    a->mUnk_630 = 0;
                }
                a->mUnk_08 = 3;
                break;
            }
            if (j != 3) {
                break;
            }
            if (p != 0 && p->vfunc_b0() == 0) {
                break;
            }
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            a->mUnk_04 = 2;
            break;
        }
        case 38:
            if (a->mUnk_1cD->mUnk_1a29 == 0) {
                break;
            }
            func_ov002_021080ac(a->mUnk_00, 0, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
            a->func_ov002_020fe4a4(1);
            a->mUnk_04 = 2;
            break;
        case 82: {
            UnkStruct_02007bc4 *p =
                func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
            s32 j = (p != 0) ? func_02014038(p) : 0;
            if (j == 0 && a->mUnk_12 != 0) {
                a->mUnk_12 = 0;
                a->mUnk_04 = 57;
                break;
            }
            if (a->mUnk_644 == 0) {
                func_0201a3d8(func_ov002_0210614c(), 0x11000013, 1);
                func_0201c324(data_020f18b8, 0x1000d7, 0);
            }
            func_0201e6e4(OFFSET_PTR(Unk0201e754, data_020f18c8, 8));
            a->mUnk_64c = a->mUnk_00->mUnk_b980;
            a->mUnk_00->UnkStruct_020e5454::func_v84(0x31104f, 0);
            func_ov002_021080ac(a->mUnk_00, 1, 1);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
            a->func_ov002_020fe4a4(0);
            p = func_02017b34(func_ov002_021061dc(func_ov002_021061e8(func_ov002_02106230()), a->mUnk_0c));
            if (p != 0) {
                func_ov002_021061d0(p, 1);
            }
            a->mUnk_08 = 30;
            a->mUnk_04 = 83;
            break;
        }
        case 83: {
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            a->mUnk_650 = (Unk020f18ac *) func_020b2118(0x260c);
            a->mUnk_654 = (Unk02014c24 *) func_020b2118(0x30d4);
            func_0201579c(data_020f18ac, a->mUnk_650);
            func_020157b4(data_020f18ac, a->mUnk_654);
            func_02014c18(data_020f18ac);
            if (a->mUnk_644 == 0) {
                *OFFSET_PTR(u8, a->mUnk_654, 3) = 0;
                if (a->mUnk_648 > 0x1000) {
                    func_ov002_0210b130(a->mUnk_654B, 0);
                }
                e = 1;
            } else if (a->mUnk_644 == 1) {
                *OFFSET_PTR(u8, a->mUnk_654, 3) = 1;
                e = 2;
            }
            DC_FlushRange(a->mUnk_650, 0x260c);
            if (func_02001dd8(data_020f187c, a->mUnk_650, 0x260c, 0, 0) != 0) {
                a->mUnk_08 = 0;
                a->mUnk_04 = 85;
                break;
            }
            DC_FlushRange(a->mUnk_654, 0x30d4);
            f = func_02001dd8(data_020f187c, a->mUnk_654, 0x30d4, e, 0);
            if (f != 0 && f != 6) {
                a->mUnk_08 = 0;
                a->mUnk_04 = 85;
                break;
            }
            a->mUnk_08 = 0;
            a->mUnk_04 = 84;
            break;
        }
        case 84: {
            if (a->mUnk_08 == 0) {
                f = func_02001d0c(data_020f187c);
                if (f == 6) {
                    break;
                }
                if (f == 0) {
                    a->mUnk_08 = 1;
                    a->mUnk_00->UnkStruct_020e5454::func_v85(30);
                    break;
                }
                a->mUnk_08 = 0;
                a->mUnk_04 = 85;
                break;
            }
            if (func_0201e4b4(OFFSET_PTR(Unk0201e754, data_020f18c8, 8)) != 0) {
                break;
            }
            func_020b20cc(a->mUnk_650);
            a->mUnk_650 = 0;
            func_020b20cc(a->mUnk_654);
            a->mUnk_654 = 0;
            if (a->mUnk_644 == 0) {
                func_0201e6e4(OFFSET_PTR(Unk0201e754, data_020f18c8, 8));
                if (a->mUnk_1c != 0) {
                    func_0204f5b4(a->mUnk_1cB);
                }
                a->mUnk_00->UnkStruct_020e5454::func_v84(a->mUnk_64c, 120);
                func_ov002_021080ac(a->mUnk_00, 0, 0);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
                a->func_ov002_020fe4a4(1);
                a->mUnk_08 = 0;
                if (a->mUnk_12 != 0) {
                    a->mUnk_04 = 57;
                    break;
                }
                a->mUnk_04 = 2;
                break;
            }
            func_0204f930(a->mUnk_1cD, 1, 60);
            func_020201f0(a->mUnk_00, 60);
            a->mUnk_08 = 0;
            a->mUnk_04 = 87;
            break;
        }
        case 87: {
            UnkStruct_0209a610 *k;
            if (a->mUnk_08 != 0) {
                break;
            }
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            if (func_0209abc0(3) == 0) {
                break;
            }
            func_020202dc(a->mUnk_00, 1);
            a->mUnk_1cD->mUnk_1a28 = 1;
            func_0204ff28(a->mUnk_1cC, 0, 0);
            k = func_0209ac38(3, 0x12e002d, 0, 0, 0, 0);
            k->mUnk_f4 = 0;
            k->mUnk_f6 = 0;
            a->mUnk_08 = 1;
            break;
        }
        case 85: {
            UnkStruct_0209a610 *k;
            if (a->mUnk_08 == 0) {
                a->mUnk_1cD->mUnk_1a1c = 2;
                a->mUnk_1cD->mUnk_1a20 = 40;
                func_0204f930(a->mUnk_1cD, 1, 60);
                func_020201f0(a->mUnk_00, 60);
                func_ov002_02106e98(a->mUnk_00, 1);
                a->mUnk_00->func_v85(40);
                a->mUnk_08 = 1;
                break;
            }
            if (a->mUnk_08 != 1) {
                break;
            }
            if (func_0202025c(a->mUnk_00) == 0) {
                break;
            }
            k = func_0209ac38(3, 0x12e0069, 0, 0, 0, 0);
            k->mUnk_f4 = 0;
            k->mUnk_f6 = 0;
            func_ov002_02105fb4()->mUnk_14604 = 0;
            a->mUnk_08 = 2;
            break;
        }
        case 86: {
            UnkStruct_0209a610 *k;
            if (a->mUnk_08 == 0) {
                func_020202dc(a->mUnk_00, 1);
                a->mUnk_1cD->mUnk_1a28 = 1;
                func_0204ff28(a->mUnk_1cC, 0, 0);
                a->mUnk_1cD->mUnk_1a1c = 2;
                a->mUnk_1cD->mUnk_1a20 = 40;
                func_0204f930(a->mUnk_1cD, 1, 60);
                func_020201f0(a->mUnk_00, 60);
                func_ov002_02106e98(a->mUnk_00, 1);
                a->mUnk_00->func_v85(40);
                a->mUnk_08 = 1;
                break;
            }
            if (a->mUnk_08 != 1) {
                break;
            }
            if (func_0202025c(a->mUnk_00) == 0) {
                break;
            }
            k = func_0209ac38(3, 0x12e0066, 0, 0, 0, 0);
            k->mUnk_f4 = 0;
            k->mUnk_f6 = 0;
            func_ov002_02105fb4()->mUnk_14604 = 0;
            a->mUnk_08 = 2;
            break;
        }
        case 93: {
            if (a->mUnk_08 == 0) {
                s32 k = (&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_024[0x67];
                Unk02003260A *m;
                func_ov002_02106210(func_ov002_02106230(), a->mUnk_0c)->mUnk_024[0x67] = k + 1;
                func_0201a3d8(func_ov002_0210614c(), 0x1100001c, 1);
                func_0201a3d8(func_ov002_0210614c(), 0x11000013, 1);
                func_0201c324(data_020f18b8, 0x1000d7, 0);
                m = func_ov002_02106120();
                if (func_0201c21c(m, 0x10006a) == 0) {
                    func_0201c324(m, 0x10006a, 1);
                }
                a->mUnk_650 = (Unk020f18ac *) func_020b2118(0x260c);
                a->mUnk_654 = (Unk02014c24 *) func_020b2118(0x30d4);
                func_0201579c(data_020f18ac, a->mUnk_650);
                func_020157b4(data_020f18ac, a->mUnk_654);
                func_02014c18(data_020f18ac);
                func_ov002_0210b130(a->mUnk_654B, 0x101f);
                func_02019d14(data_020f18ac, a->mUnk_654);
                func_020b20cc(a->mUnk_650);
                a->mUnk_650 = 0;
                func_020b20cc(a->mUnk_654);
                a->mUnk_654 = 0;
                a->mUnk_08 = 4;
                break;
            }
            if (a->mUnk_08 != 4) {
                break;
            }
            func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18dc);
            a->mUnk_08 = 0x3e8;
            break;
        }
        case 88:
            func_ov002_021080ac(a->mUnk_00, 1, 0);
            a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 0);
            a->func_ov002_020fe4a4(0);
            a->mUnk_08 = 30;
            a->mUnk_04 = 89;
            break;
        case 89: {
            Unk020f18ac *k;
            Unk02014c24 *l;
            if (a->mUnk_08 > 0) {
                a->mUnk_08 = a->mUnk_08 - 1;
                break;
            }
            k = (Unk020f18ac *) func_020b2118(0x260c);
            l = (Unk02014c24 *) func_020b2118(0x30d4);
            func_0201579c(data_020f18ac, k);
            func_020157b4(data_020f18ac, l);
            func_02015730(data_020f18ac, k);
            func_02019d14(data_020f18ac, l);
            func_020b20cc(k);
            func_020b20cc(l);
            a->mUnk_08 = 1;
            func_02020214(a->mUnk_00, 30);
            func_020201f0(a->mUnk_00, 30);
            a->mUnk_04 = 90;
            break;
        }
        case 90:
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            if (func_0202025c(a->mUnk_00) == 0) {
                break;
            }
            func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18cc);
            break;
        case 94: {
            s32 j;
            data_ov002_0210caa0 = data_ov002_0210caa0 + 1;
            j = a->mUnk_08;
            if (j == 0) {
                a->mUnk_00->func_v85(40);
                func_ov002_02106ea4(a->mUnk_00, 1);
                func_0204f930(a->mUnk_1cD, 1, 60);
                func_02020214(a->mUnk_00, 60);
                func_020201f0(a->mUnk_00, 60);
                a->mUnk_08 = 1;
            } else if (j == 1) {
                if (func_02020278(a->mUnk_00) == 0) {
                    break;
                }
                func_020202dc(a->mUnk_00, 0);
                a->mUnk_08 = 2;
                e = 0;
                if ((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_7cc[58].mUnk_00 == 5 &&
                    func_02015480(data_020f18ac, 0x103b) == 0) {
                    func_0201544c(data_020f18ac, 0x103b);
                    e = 1;
                }
                if ((&data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[a->mUnk_0c]])->mUnk_7cc[59].mUnk_00 == 5 &&
                    func_02015480(data_020f18ac, 0x103c) == 0) {
                    func_0201544c(data_020f18ac, 0x103c);
                    e = 1;
                }
                if (e == 0) {
                    break;
                }
                func_0209ac38(3, 0x12e008d, 0, 0, 0, 0);
                a->mUnk_08 = 90;
            } else if (j == 90) {
                if (func_0209ac08(3) != 0) {
                    break;
                }
                func_0209abe0(3);
                a->mUnk_08 = 2;
            } else if (j == 2) {
                a->mUnk_650 = (Unk020f18ac *) func_020b2118(0x260c);
                a->mUnk_654 = (Unk02014c24 *) func_020b2118(0x30d4);
                func_0209ac38(3, 0x12e0003, 0, 0, 0, 0);
                data_ov002_0210caa0 = 0;
                a->mUnk_00->UnkStruct_020e5454::func_v84(0x31104f, 0);
                func_0201a3d8(func_ov002_0210614c(), 0x11000013, 1);
                func_0201c324(data_020f18b8, 0x1000d7, 0);
                func_02014c18(data_020f18ac);
                func_0201579c(data_020f18ac, a->mUnk_650);
                if (func_02001f94(data_020f187c, a->mUnk_654, 0x30d4, 1) != 0) {
                    func_020b20cc(a->mUnk_650);
                    a->mUnk_650 = 0;
                    func_020b20cc(a->mUnk_654);
                    a->mUnk_654 = 0;
                    a->mUnk_08 = 0;
                    a->mUnk_04 = 85;
                    break;
                }
                DC_FlushRange(a->mUnk_654, 0x30d4);
                func_02014c24(data_020f18ac, a->mUnk_654);
                func_02019d14(data_020f18ac, a->mUnk_654);
                DC_FlushRange(a->mUnk_650, 0x260c);
                if (func_02001dd8(data_020f187c, a->mUnk_650, 0x260c, 0, 0) != 0) {
                    a->mUnk_08 = 0;
                    a->mUnk_04 = 85;
                    break;
                }
                DC_FlushRange(a->mUnk_654, 0x30d4);
                f = func_02001dd8(data_020f187c, a->mUnk_654, 0x30d4, 1, 0);
                if (f != 0 && f != 6) {
                    a->mUnk_08 = 0;
                    a->mUnk_04 = 85;
                    break;
                }
                a->mUnk_08 = 3;
            } else if (j == 3) {
                f = func_02001d0c(data_020f187c);
                if (f != 6) {
                    func_020b20cc(a->mUnk_650);
                    a->mUnk_650 = 0;
                    func_020b20cc(a->mUnk_654);
                    a->mUnk_654 = 0;
                    if (f == 0) {
                        a->mUnk_08 = 4;
                    } else {
                        a->mUnk_08 = 0;
                        a->mUnk_04 = 85;
                        break;
                    }
                }
                if (data_ov002_0210caa0 == 0x10e) {
                    a->mUnk_00->UnkStruct_020e5454::func_v85(30);
                }
            } else if (j == 4) {
                if (data_ov002_0210caa0 == 0x10e) {
                    a->mUnk_00->UnkStruct_020e5454::func_v85(30);
                }
                if (func_0209ac08(3) != 0) {
                    break;
                }
                func_0209abe0(3);
                a->mUnk_08 = 5;
            } else if (j == 5) {
                func_02020214(a->mUnk_00, 30);
                func_020201f0(a->mUnk_00, 30);
                a->mUnk_08 = 6;
            } else if (j == 6) {
                if (func_02020278(a->mUnk_00) == 0) {
                    break;
                }
                func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18fc);
                a->mUnk_08 = 10;
            }
            break;
        }
        case 7:
            if (a->mUnk_08 == 0) {
                if (func_02020278(a->mUnk_00) == 0) {
                    break;
                }
                a->func_ov002_020fb14c();
                a->mUnk_00->func_v113(11, 0, 0, 0);
                a->mUnk_08 = 1;
                break;
            }
            if (a->mUnk_08 != 1) {
                break;
            }
            if (func_ov002_0210c0d4(a->mUnk_00) == 0) {
                break;
            }
            func_020202dc(a->mUnk_00, 20);
            a->mUnk_04 = 8;
            break;
        case 8:
            a->mUnk_5dc->vfunc_124();
            a->mUnk_04 = 9;
        case 9:
            if (a->mUnk_5dc->vfunc_128() == 0) {
                break;
            }
            func_02020214(a->mUnk_00, 20);
            a->mUnk_04 = 10;
            if (a->mUnk_5e0 != 0) {
                a->mUnk_00->func_v113(9, 0, 0, 0);
                break;
            }
            func_02070bfc(a->mUnk_00->mUnk_bfa8);
            a->mUnk_12 = 1;
            break;
        case 10:
            if (func_02020278(a->mUnk_00) == 0) {
                break;
            }
            func_ov002_02105fb4();
            data_020f1908 = 1;
            data_020f1904 = 1;
            func_020476d4(data_020f44bc, a->mUnk_5dc);
            a->mUnk_5dc = 0;
            func_020a5cac(data_020f4fb8, 0);
            func_020a5f58(func_ov002_02105fa8(), 0);
            func_020644a0(func_02064494(), 0);
            func_ov002_02106d04(a, 0);
            if (a->mUnk_5e0 != 0) {
                a->mUnk_1cD->mUnk_1a1c = 1;
                a->mUnk_1cD->mUnk_1a20 = 20;
                func_020202dc(a->mUnk_00, 20);
                func_ov002_02107f2c(a->mUnk_00, 0);
                a->mUnk_00->func_v0(((&data_020f18ac->mUnk_56e8)[a->mUnk_0c]), 1);
                a->func_ov002_020fe4a4(1);
                a->mUnk_08 = 0;
                a->mUnk_04 = 2;
                break;
            }
            func_020202dc(a->mUnk_00, 20);
            a->mUnk_08 = 0;
            a->mUnk_04 = 57;
            break;
        case 92:
            if (a->mUnk_08 == 0) {
                func_02015a90((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 1);
                a->mUnk_08 = 1;
                break;
            }
            if (func_02015c08((&data_020f18ac->mUnk_60dc[a->mUnk_0c])) == 0) {
                break;
            }
            func_02015b70((&data_020f18ac->mUnk_60dc[a->mUnk_0c]), 0);
            func_02017b34((&data_020f18ac->mUnk_60dc[a->mUnk_0c]))->func_02008194();
            a->mUnk_15 = 0;
            func_02007830(&a->mUnk_5f8B, 0);
            a->mUnk_04 = 2;
    }
    func_ov002_02100110(a);
    func_ov002_020fc814(a);
    func_ov002_02106240(a);
    func_ov002_021063cc(a);
    if (b != 0) {
        return 1;
    }
    if (c != 0) {
        return 2;
    }
    return 0;
}
#pragma thumb off
