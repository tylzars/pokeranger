#include "ov002/code_020fc814_ov002.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "ov002/code_020fd920.h"
#include "ov002/code_020ff9c8.h"
#include "ov002/code_02105fa8.h"
#include "ov002/code_02106d2c.h"
#include "ov002/code_02108820.h"
#include "ov002/code_021001a4.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_02001afc.h"
#include "main/code_020147d4.h"
#include "main/code_02007bc4.h"
#include "main/code_0209a708.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_02085d20.h"
#include "main/code_02099b80.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_02003260.h"
#include "main/code_02007610.h"
#include "main/code_02015cb4.h"
#include "main/code_02016f20.h"
#include "main/code_02017b34.h"
#include "main/code_0201a3d8.h"
#include "main/code_02019218.h"
#include "main/code_020346f0.h"
#include "main/code_0204f568.h"
#include "main/code_02053f40.h"
#include "main/code_02070808.h"
#include "main/code_0209215c.h"
#include "main/code_020935ec.h"
#include "main/code_02099b80.h"
#include "main/code_0209abc0.h"
#include "main/code_02040018.h"
#include "main/code_0200405c.h"

void func_ov002_020fc814(Unk020fb90c *a) {
    Unk02003260A *t;
    Unk02003260A *x;
    UnkStruct_02007bc4 *q;
    s32 i;
    s32 n;
    s32 f;
    s32 r;
    s32 m;
    if (a->mUnk_4d4 == 0 && func_ov002_020fffac(a) != 0) {
        if (func_ov002_0210623c(a) != 0) {
            func_ov002_02108048(a->mUnk_00, 1);
        } else {
            a->mUnk_4df = 10;
        }
        func_ov002_02106ea4(a->mUnk_00, 1);
        if (a->mUnk_1c->mUnk_1ae0 != 0) {
            a->mUnk_1c->mUnk_1ae0->vfunc_20(1);
        }
        if (a->mUnk_1c->mUnk_1ae0 != 0) {
            a->mUnk_1c->mUnk_1ae0->vfunc_1c(1);
        }
        q = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
        if (q != 0) {
            q->mUnk_617 = 1;
        }
        a->mUnk_4d4 = 1;
    }
    if (a->mUnk_4d4 == 1) {
        if (func_ov002_020fffac(a) == 0) {
            t = 0;
            for (i = 0; i < 6; i++) {
                func_02007830(&a->mUnk_48c[i].mUnk_00, t);
            }
            func_0209abe0(3);
            a->mUnk_4d4 = 10;
        } else if (func_ov002_0210c0d4(a->mUnk_00) != 0) {
            if (func_ov002_0210623c(a) != 0) {
                a->mUnk_4d4 = 2;
            } else if (a->mUnk_4df != 0) {
                a->mUnk_4df--;
                if (a->mUnk_4df == 0) {
                    UnkStruct_0209a610 *w;
                    w = func_0209ac38(3, 0x012e0043, func_020076f8(&a->mUnk_48c[0].mUnk_00), 0, 0, 0);
                    w->mUnk_f4 = 0;
                    w->mUnk_f6 = 0;
                }
            } else if (func_0209ac08(3) == 0) {
                func_02070aac(data_020f4724, 7, 0x80, 0x60, 0);
                a->mUnk_4d4 = 2;
            }
        }
    }
    if (a->mUnk_4d4 == 2) {
        if (func_ov002_0210623c(a) != 0) {
            r = 0;
        } else if (data_020f4724->mUnk_09c != 0) {
            r = data_020f4724->mUnk_09c->vfunc_19();
        } else {
            r = -1;
        }
        if (func_ov002_020fffac(a) == 0) {
            func_0209abe0(3);
            if (data_020f4724->mUnk_09c != 0) {
                data_020f4724->mUnk_09c->vfunc_11(15);
            }
            a->mUnk_4df = 0;
            a->mUnk_4d4 = 4;
        } else if (r == 0) {
            a->func_ov002_020fb74c();
            a->mUnk_4df = 0;
            a->mUnk_4d4 = 3;
        } else if (r == 1) {
            a->func_ov002_020fb74c();
            a->mUnk_4df = 0;
            a->mUnk_4d4 = 4;
        }
    }
    if (a->mUnk_4d4 == 3) {
        if (func_ov002_0210623c(a) != 0 || a->mUnk_4df++ > 60) {
            func_0209abe0(3);
            if (func_ov002_020fffac(a) == 0) {
                a->mUnk_4d4 = 10;
            } else {
                a->mUnk_4dc = 0;
                a->mUnk_4d8 = func_02007818(&a->mUnk_454) != 0 ? (Unk02092d04 *) a->mUnk_454.mUnk_00 : 0;
                if (func_ov002_0210004c(a) == 14) {
                    Unk02003260A *e;
                    Unk02003260A *g;
                    if (func_02007818(&a->mUnk_454) != 0) {
                        e = a->mUnk_454.mUnk_00;
                    } else {
                        e = 0;
                    }
                    if (func_02007818(&a->mUnk_44c) != 0) {
                        g = a->mUnk_44c.mUnk_00;
                    } else {
                        g = 0;
                    }
                    func_ov002_020fdcb4(a, g, e);
                    func_0204fa44((UnkStruct_020519cc *) a->mUnk_1c, 1, 0);
                    if (func_02007818(&a->mUnk_454) != 0) {
                        e = a->mUnk_454.mUnk_00;
                    } else {
                        e = 0;
                    }
                    func_ov002_020fc014(a, 1, e, 0, 0, 0);
                    if (func_02007818(&a->mUnk_44c) != 0) {
                        g = a->mUnk_44c.mUnk_00;
                    } else {
                        g = 0;
                    }
                    func_ov002_02108d70(a->mUnk_0c, g);
                    a->mUnk_4dd = 1;
                    a->mUnk_4d4 = 16;
                } else if (func_ov002_0210004c(a) == 13) {
                    Unk02003260A *e;
                    Unk02003260A *g;
                    if (func_02007818(&a->mUnk_454) != 0) {
                        e = a->mUnk_454.mUnk_00;
                    } else {
                        e = 0;
                    }
                    if (func_02007818(&a->mUnk_44c) != 0) {
                        g = a->mUnk_44c.mUnk_00;
                    } else {
                        g = 0;
                    }
                    func_ov002_020fdc80(a, g, e);
                    func_0204fa44((UnkStruct_020519cc *) a->mUnk_1c, 1, 0);
                    if (func_02007818(&a->mUnk_454) != 0) {
                        e = a->mUnk_454.mUnk_00;
                    } else {
                        e = 0;
                    }
                    func_ov002_020fc014(a, 1, e, 0, 0, 0);
                    if (func_02007818(&a->mUnk_44c) != 0) {
                        g = a->mUnk_44c.mUnk_00;
                    } else {
                        g = 0;
                    }
                    func_ov002_02108d70(a->mUnk_0c, g);
                    a->mUnk_4dd = 1;
                    a->mUnk_4d4 = 12;
                } else {
                    func_0209215c((Unk0209215c *) a->mUnk_4d8);
                    for (i = 0; i < 6; i++) {
                        if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                            if (func_02007818(&a->mUnk_454) != 0) {
                                x = a->mUnk_454.mUnk_00;
                            } else {
                                x = 0;
                            }
                            func_02007784(&a->mUnk_48c[i].mUnk_00, (s32) x, i);
                        }
                    }
                    if (func_02007818(&a->mUnk_454) != 0) {
                        x = a->mUnk_454.mUnk_00;
                    } else {
                        x = 0;
                    }
                    func_02002e6c(data_020f1884, x);
                    func_0204fa44((UnkStruct_020519cc *) a->mUnk_1c, 1, 0);
                    if (func_02007818(&a->mUnk_454) != 0) {
                        x = a->mUnk_454.mUnk_00;
                    } else {
                        x = 0;
                    }
                    func_ov002_020fc014(a, 1, x, 0, func_ov002_0210004c(a), 1);
                    a->mUnk_4d4 = 5;
                }
                a->mUnk_4de = 0;
            }
        }
    } else if (a->mUnk_4d4 == 4) {
        if (a->mUnk_4df++ > 60) {
            func_0209abe0(3);
            t = 0;
            for (i = 0; i < 6; i++) {
                func_02007830(&a->mUnk_48c[i].mUnk_00, t);
            }
            func_ov002_02106ea4(a->mUnk_00, 0);
            if (a->mUnk_1c->mUnk_1ae0 != 0) {
                a->mUnk_1c->mUnk_1ae0->vfunc_20(0);
            }
            if (a->mUnk_1c->mUnk_1ae0 != 0) {
                a->mUnk_1c->mUnk_1ae0->vfunc_1c(0);
            }
            func_ov002_02108e3c(a, 0);
            a->mUnk_4df = 0;
            a->mUnk_4d4 = 11;
        }
    }
    if (a->mUnk_4d4 == 5) {
        if (func_02007818(&a->mUnk_454) == 0) {
            t = 0;
            for (i = 0; i < 6; i++) {
                if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                    func_02007764(&a->mUnk_48c[i].mUnk_00);
                }
                func_02007830(&a->mUnk_48c[i].mUnk_00, t);
            }
            a->mUnk_4dd = 0;
            a->mUnk_4d4 = 10;
        } else if (a->mUnk_4dc != 0) {
            s32 i;
            for (i = 0; i < 6; i++) {
                if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0 && a->mUnk_48c[i].mUnk_08 > 0) {
                    func_02007764(&a->mUnk_48c[i].mUnk_00);
                    func_02007830(&a->mUnk_48c[i].mUnk_00, 0);
                }
            }
            a->mUnk_4dd = 1;
            a->mUnk_4d4 = 6;
        } else {
            s32 i;
            f = 1;
            n = 0;
            for (i = 0; i < 6; i++) {
                if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                    n++;
                    if (a->mUnk_48c[i].mUnk_08 > 0) {
                        if (func_02007774(&a->mUnk_48c[i].mUnk_00) != 0) {
                            if (--a->mUnk_48c[i].mUnk_08 == 0) {
                                func_02007754(&a->mUnk_48c[i].mUnk_00);
                                if (a->mUnk_4de == 0) {
                                    a->mUnk_20C->func_02053adc(func_020077c8(&a->mUnk_454), 20);
                                    a->mUnk_4de = 1;
                                }
                            }
                        }
                        f = 0;
                    } else if (func_02007738(&a->mUnk_48c[i].mUnk_00) != 0) {
                        if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                            x = a->mUnk_48c[i].mUnk_00.mUnk_00;
                        } else {
                            x = 0;
                        }
                        func_02002e00(data_020f1884, x);
                    } else {
                        f = 0;
                    }
                }
            }
            if (n == 0) {
                a->mUnk_4dd = 0;
                a->mUnk_4d4 = 10;
            } else if (f != 0) {
                func_ov002_02108048(a->mUnk_00, 0);
                func_ov002_02108048(a->mUnk_00, 1);
                if (func_02007818(&a->mUnk_44c) == 0) {
                    a->mUnk_4e0 = 0;
                }
                if (a->mUnk_4e0 != 0) {
                    func_0209ac38(5, a->mUnk_4e0, func_020076f8(&a->mUnk_44c), a->mUnk_4ec, a->mUnk_4e4, a->mUnk_4e8);
                }
                a->mUnk_4dd = 0;
                a->mUnk_4d4 = 7;
            }
        }
    }
    if (a->mUnk_4d4 == 6) {
        if (func_02007818(&a->mUnk_454) == 0 || func_02007738(&a->mUnk_454) != 0) {
            func_ov002_02108048(a->mUnk_00, 0);
            func_ov002_02108048(a->mUnk_00, 1);
            if (func_02007818(&a->mUnk_44c) == 0) {
                a->mUnk_4e0 = 0;
            }
            if (a->mUnk_00->mUnk_b998 != 0) {
                a->mUnk_4e0 = 0;
            }
            if (a->mUnk_4e0 != 0) {
                func_0209ac38(5, a->mUnk_4e0, func_020076f8(&a->mUnk_44c), a->mUnk_4ec, a->mUnk_4e4, a->mUnk_4e8);
            }
            func_0201a3d8(data_020f18b0, 0x11000012, 1);
            a->mUnk_4dd = 1;
            a->mUnk_4d4 = 7;
        }
    }
    if (a->mUnk_4d4 == 7) {
        if (a->mUnk_4e0 == 0 || func_0209ac08(5) == 0) {
            func_0204fa44((UnkStruct_020519cc *) a->mUnk_1c, 0, 0);
            func_ov002_020fc014(a, 0, 0, 0, 0, 0);
            a->mUnk_1c->mUnk_3b5 = 0;
            if (a->mUnk_4de != 0) {
                func_ov002_02106d04(a, 20);
            }
            if (a->mUnk_4e0 != 0) {
                func_0209abe0(5);
            }
            a->mUnk_4e0 = 0;
            a->mUnk_4d4 = 8;
        }
    }
    if (a->mUnk_4d4 == 12 && func_02007610(&a->mUnk_44c) != 0) {
        if (func_02007818(&a->mUnk_44c) != 0) {
            x = a->mUnk_44c.mUnk_00;
        } else {
            x = 0;
        }
        Vec3 v = func_ov002_020fdb98((UnkStruct_020346f0 *) x, a->mUnk_4d8);
        q = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
        if (q != 0) {
            q->mUnk_60c = 1;
        }
        func_ov002_02108cdc(a->mUnk_0c, &v);
        a->mUnk_20C->func_02053adc(func_020077c8(&a->mUnk_454), 20);
        a->mUnk_4de = 1;
        a->mUnk_4d4 = 13;
    }
    if (a->mUnk_4d4 == 16 && func_02007610(&a->mUnk_44c) != 0) {
        func_020077c8(&a->mUnk_454);
        if (func_02007818(&a->mUnk_454) != 0) {
            x = a->mUnk_454.mUnk_00;
        } else {
            x = 0;
        }
        func_02007784(&a->mUnk_44c, (s32) x, 0);
        func_02007754(&a->mUnk_44c);
        q = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
        if (q != 0) {
            q->mUnk_60c = 1;
        }
        func_ov002_02108cb0(a->mUnk_0c, 1);
        func_ov002_02108cdc(a->mUnk_0c, func_020077c8(&a->mUnk_44c));
        a->mUnk_20C->func_02053adc(func_020077c8(&a->mUnk_454), 20);
        a->mUnk_4de = 1;
        a->mUnk_4d4 = 17;
    }
    if (a->mUnk_4d4 == 13 && func_ov002_02108aac(a->mUnk_0c) != 0) {
        func_ov002_020fdb90(a->mUnk_4d8, (UnkStruct_0200568c *) func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
        a->mUnk_4d4 = 14;
    }
    if (a->mUnk_4d4 == 17 && func_02007738(&a->mUnk_44c) != 0 && func_ov002_02108aac(a->mUnk_0c) != 0) {
        Vec3 *p1;
        Vec3 *p2;
        func_ov002_02108cb0(a->mUnk_0c, 0);
        p1 = func_020077c8(&a->mUnk_44c);
        p2 = func_020077c8(&a->mUnk_454);
        a->mUnk_574 = func_ov002_020fd94c(a->mUnk_1c, p1, p2);
        if (func_02007818(&a->mUnk_44c) != 0) {
            x = a->mUnk_44c.mUnk_00;
        } else {
            x = 0;
        }
        ((UnkStruct_020fb560 *) &a->mUnk_4f4[0])->func_ov002_020fb6f8(x, &a->mUnk_574, 0);
        ((UnkStruct_020fb560 *) &a->mUnk_4f4[1])
            ->func_ov002_020fb6f8(func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]), &a->mUnk_574, 1);
        a->mUnk_4d4 = 18;
    }
    if (a->mUnk_4d4 == 14 && func_ov002_020fdb88(a->mUnk_4d8) != 0) {
        a->mUnk_574 = func_ov002_020fdbd0((Unk02040018E *) a->mUnk_1c, func_020077c8(&a->mUnk_454));
        func_ov002_020fdb80(a->mUnk_4d8, (UnkStruct_0200568c *) func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]));
        ((UnkStruct_020fb560 *) &a->mUnk_4f4[0])
            ->func_ov002_020fb6f8(func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]), &a->mUnk_574, 0);
        a->mUnk_4d4 = 15;
    }
    if (a->mUnk_4d4 == 18) {
        ((UnkStruct_020fb560 *) &a->mUnk_4f4[0])->func_ov002_020fb560();
        ((UnkStruct_020fb560 *) &a->mUnk_4f4[1])->func_ov002_020fb560();
        if (a->mUnk_4f4[0].mUnk_08 != 0 && a->mUnk_4f4[1].mUnk_08 != 0) {
            func_02093704(a->mUnk_4d8, a->mUnk_0c);
            m = data_020f18ac->mUnk_60dc[a->mUnk_0c].mUnk_20;
            for (i = 0; i < m; i++) {
                q = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_0c], i);
                Vec3 u = *q->vfunc_130();
                u.x = a->mUnk_574.x;
                u.z = a->mUnk_574.z;
                q->vfunc_128(&u);
            }
            q = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
            if (q != 0) {
                q->mUnk_60c = 0;
            }
            func_0201665c(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
            func_0204fa44((UnkStruct_020519cc *) a->mUnk_1c, 0, 0);
            func_ov002_020fc014(a, 0, 0, 0, 0, 0);
            a->mUnk_1c->mUnk_3b5 = 0;
            if (a->mUnk_4de != 0) {
                func_ov002_02106d04(a, 20);
            }
            a->mUnk_4e0 = 0;
            a->mUnk_4d4 = 8;
        }
    }
    if (a->mUnk_4d4 == 15) {
        ((UnkStruct_020fb560 *) &a->mUnk_4f4[0])->func_ov002_020fb560();
        if (a->mUnk_4f4[0].mUnk_08 != 0) {
            func_02093704(a->mUnk_4d8, a->mUnk_0c);
            if (func_02007818(&a->mUnk_44c) != 0) {
                x = a->mUnk_44c.mUnk_00;
            } else {
                x = 0;
            }
            func_ov002_020fdb6c((UnkStruct_020346f0 *) x, a->mUnk_4d8);
            m = data_020f18ac->mUnk_60dc[a->mUnk_0c].mUnk_20;
            for (i = 0; i < m; i++) {
                q = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_0c], i);
                if (func_02007818(&a->mUnk_44c) != 0) {
                    x = a->mUnk_44c.mUnk_00;
                } else {
                    x = 0;
                }
                if (q != x) {
                    Vec3 u = *q->vfunc_130();
                    u.x = a->mUnk_574.x;
                    u.z = a->mUnk_574.z;
                    q->vfunc_128(&u);
                }
            }
            q = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
            if (q != 0) {
                q->mUnk_60c = 0;
            }
            func_0201665c(&data_020f18ac->mUnk_60dc[a->mUnk_0c]);
            func_0204fa44((UnkStruct_020519cc *) a->mUnk_1c, 0, 0);
            func_ov002_020fc014(a, 0, 0, 0, 0, 0);
            a->mUnk_1c->mUnk_3b5 = 0;
            if (a->mUnk_4de != 0) {
                func_ov002_02106d04(a, 20);
            }
            a->mUnk_4e0 = 0;
            a->mUnk_4d4 = 8;
        }
    }
    if (a->mUnk_4d4 == 8) {
        if (a->mUnk_4de != 0) {
            if (a->mUnk_20C->mUnk_8c == a->mUnk_20C->mUnk_90) {
                a->mUnk_4de = 0;
            }
        } else {
            t = 0;
            for (i = 0; i < 6; i++) {
                if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                    if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                        x = a->mUnk_48c[i].mUnk_00.mUnk_00;
                    } else {
                        x = t;
                    }
                    func_02002e6c(data_020f1884, x);
                }
            }
            if (a->mUnk_4dd != 0) {
                func_0201a3d8(data_020f18b0, 0x11000012, 1);
                n = 0;
                for (i = 0; i < 6; i++) {
                    if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                        func_02007718(&a->mUnk_48c[i].mUnk_00);
                        func_020076c0(&a->mUnk_48c[i].mUnk_00, 0);
                        func_02007688(&a->mUnk_48c[i].mUnk_00, 0);
                        func_02007650(&a->mUnk_48c[i].mUnk_00, 0);
                        func_0201a3d8(data_020f18b0, 0x11000011, 1);
                        if (n == 0) {
                            if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                                x = a->mUnk_48c[i].mUnk_00.mUnk_00;
                            } else {
                                x = 0;
                            }
                            func_ov002_02108d70(a->mUnk_0c, x);
                        }
                        n++;
                    }
                }
                if (func_02007818(&a->mUnk_00->mUnk_b990) != 0) {
                    Unk02003260G *k = &a->mUnk_00->mUnk_b990;
                    s32 y;
                    if (func_02007818(k) != 0) {
                        y = (s32) k->mUnk_00;
                    } else {
                        y = 0;
                    }
                    y = func_02003810(data_020f1884, y);
                    data_020f4754->mUnk_08 = func_020076f8(&a->mUnk_44c);
                    func_0209ac60(1, y, 0x012e0041);
                } else if (a->mUnk_00->mUnk_b998 == 0) {
                    if (n == 1) {
                        func_02099b80(func_0209ac38(3, 0x012e0041, func_020076f8(&a->mUnk_44c), 0, 0, 0), 1, 0);
                    } else {
                        Unk020fc814A w = data_ov002_0210c4f0;
                        data_ov002_0210caa4 = (data_ov002_0210caa4 + 1) & 3;
                        func_02099b80(
                            func_0209ac38(3, w.mUnk_00[data_ov002_0210caa4], func_020076f8(&a->mUnk_44c), 0, 0, 0), 1,
                            0);
                    }
                }
            }
            a->mUnk_4d4 = 9;
        }
    }
    if (a->mUnk_4d4 == 9) {
        f = 1;
        if (a->mUnk_4dd != 0) {
            for (i = 0; i < 6; i++) {
                if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                    if (func_02007708(&a->mUnk_48c[i].mUnk_00) != 0) {
                        if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                            x = a->mUnk_48c[i].mUnk_00.mUnk_00;
                        } else {
                            x = 0;
                        }
                        func_02017244(&data_020f18ac->mUnk_60dc[a->mUnk_0c], x);
                        if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0) {
                            x = a->mUnk_48c[i].mUnk_00.mUnk_00;
                        } else {
                            x = 0;
                        }
                        if (x != 0) {
                            x->vfunc_04();
                        }
                    }
                    f = 0;
                }
            }
            if (func_02007818(&a->mUnk_00->mUnk_b990) != 0) {
                if (f != 0 && func_0209abc0(6) == 0) {
                    func_0209abe0(6);
                }
            } else if (f != 0 && func_0209abc0(3) == 0) {
                func_0209abe0(3);
            }
        } else {
            for (i = 0; i < 6; i++) {
                if (func_02007818(&a->mUnk_48c[i].mUnk_00) != 0 && func_02007728(&a->mUnk_48c[i].mUnk_00) != 0) {
                    f = 0;
                }
            }
        }
        if (f != 0) {
            t = 0;
            for (i = 0; i < 6; i++) {
                func_02007830(&a->mUnk_48c[i].mUnk_00, t);
            }
            a->mUnk_4d4 = 10;
        }
    }
    if (a->mUnk_4d4 == 10) {
        func_02007830(&a->mUnk_00->mUnk_b990, 0);
        func_ov002_02106ea4(a->mUnk_00, 0);
        func_0204fa44((UnkStruct_020519cc *) a->mUnk_1c, 0, 0);
        func_ov002_020fc014(a, 0, 0, 0, 0, 0);
        a->mUnk_1c->mUnk_3b5 = 0;
        if (a->mUnk_1c->mUnk_1ae0 != 0) {
            a->mUnk_1c->mUnk_1ae0->vfunc_20(0);
        }
        if (a->mUnk_1c->mUnk_1ae0 != 0) {
            a->mUnk_1c->mUnk_1ae0->vfunc_1c(0);
        }
        if (a->mUnk_4de != 0) {
            func_ov002_02106d04(a, 20);
            a->mUnk_4de = 0;
        }
        if (a->mUnk_4dd != 0 && a->mUnk_4f0 != 0) {
            data_020f18c8->vfunc_111(a->mUnk_0c, a->mUnk_4f0, 0);
        }
        a->mUnk_4f0 = 0;
        a->mUnk_4dc = 0;
        func_ov002_02108e3c(a, 0);
        a->mUnk_4df = 0;
        a->mUnk_4d4 = 11;
    }
    if (a->mUnk_4d4 == 11) {
        if (a->mUnk_4df++ > 20) {
            a->mUnk_4d4 = 0;
        }
    }
    if (a->mUnk_4d4 == 0) {
        a->func_ov002_020fe4c8(1);
        func_ov002_02108048(a->mUnk_00, 0);
    } else {
        a->func_ov002_020fe4c8(0);
        func_ov002_02108048(a->mUnk_00, 1);
    }
}
