#include "main/code_02017b9c.h"
#include "main/code_020140c8.h"
#include "main/code_02006e80.h"
#include "main/code_02002e6c.h"
#include "main/code_0200405c.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02012ef4.h"
#include "main/code_0202d20c.h"
#include "main/code_02092d04.h"
#include "main/code_02058918.h"
#include "main/code_02059db8.h"

#pragma thumb on

void func_02017b9c(Unk02017a30 *a, u32 b) {
    func_02017d4c(&a->mUnk_24[b]);
}

Unk02003260A *func_02017bac(Unk02017a30 *a, s32 b, Unk02040018E *c) {
    UnkStruct_02007bc4 *o = func_02017ea0(&a->mUnk_24[b], c);
    if (o != 0) {
        o->vfunc_190(b);
    }
    return o;
}

void func_02017bdc(Unk02017a30 *a, Vec3 *b, s32 c) {
    u32 i;
    a->mUnk_04 = *b;
    a->mUnk_10 = *b;
    for (i = 0; i < a->mUnk_20; i++) {
        if (a->mUnk_24[i].mUnk_00 == 2) {
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.x = b->x;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.y = b->y;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.z = b->z;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = c;
        } else if (a->mUnk_24[i].mUnk_00 == 1) {
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.x = b->x;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.y = b->y;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.z = b->z;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = c;
        }
    }
}

void func_02017c34(Unk02017a30B *a, Vec3 *b) {
    if (a->mUnk_31 != 0) {
        UnkStruct_02007bc4 *o;
        if (func_02007818(&a->mUnk_04)) {
            o = a->mUnk_04.mUnk_00;
        } else {
            o = 0;
        }
        if (o != 0) {
            if (a->mUnk_00 == 1) {
                if (a->mUnk_00 == 1) {
                    if (a->mUnk_34.mUnk_30 != 0) {
                        goto L1;
                    }
                }
                {
                    Unk02017450B v;
                    o->vfunc_d0();
                    v = *(Unk02017450B *) b;
                    v.mUnk_00.z -= 0x200;
                    o->vfunc_128(&v.mUnk_00);
                }
            } else if (a->mUnk_00 == 2) {
                func_0200411c((UnkStruct_0200568c *) o, 0);
                o->vfunc_128(b);
            }
        L1:
            func_02002e6c(data_020f1884, o);
        }
        a->mUnk_14.mUnk_00 = 0;
        a->mUnk_14.mUnk_08 = 0;
        a->mUnk_14.mUnk_0c = 0;
        a->mUnk_14.mUnk_10.x = a->mUnk_14.mUnk_10.y = a->mUnk_14.mUnk_10.z = 0;
        a->mUnk_32 = 1;
        a->mUnk_31 = 0;
    }
}

void func_02017ce8(Unk02017a30B *a) {
    if (a->mUnk_31 == 0) {
        UnkStruct_02007bc4 *o;
        if (func_02007818(&a->mUnk_04)) {
            o = a->mUnk_04.mUnk_00;
        } else {
            o = 0;
        }
        if (o != 0) {
            if (a->mUnk_00 == 1) {
                if (a->mUnk_00 == 1) {
                    if (a->mUnk_34.mUnk_30 != 0) {
                        goto L1;
                    }
                }
                o->vfunc_cc();
            } else if (a->mUnk_00 == 2) {
                func_0200411c((UnkStruct_0200568c *) o, 1);
            }
        }
    L1:
        a->mUnk_14.mUnk_00 = 0;
        a->mUnk_14.mUnk_08 = 0;
        a->mUnk_14.mUnk_0c = 0;
        a->mUnk_14.mUnk_10.x = a->mUnk_14.mUnk_10.y = a->mUnk_14.mUnk_10.z = 0;
        a->mUnk_31 = 1;
    }
}

void func_02017d4c(Unk02017a30B *a) {
    func_02017d88(a);
    if (func_02007818(&a->mUnk_04)) {
        UnkStruct_02007bc4 *o;
        if (func_02007818(&a->mUnk_04)) {
            o = a->mUnk_04.mUnk_00;
        } else {
            o = 0;
        }
        if (o != 0) {
            if (o != 0) {
                o->vfunc_04();
            }
        }
        func_02007830((Unk02003260G *) &a->mUnk_04, 0);
    }
}

void func_02017d88(Unk02017a30B *a) {
    if (func_02007818(&a->mUnk_04)) {
        UnkStruct_02007bc4 *o;
        if (func_02007818(&a->mUnk_04)) {
            o = a->mUnk_04.mUnk_00;
        } else {
            o = 0;
        }
        if (o != 0) {
            if (a->mUnk_00 == 2) {
                Vec3 *v = o->vfunc_130();
                Unk020175a8B w;
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.x = v->x;
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.y = v->y;
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.z = v->z;
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = o->vfunc_138();
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = o->mUnk_750;
                w = *(Unk020175a8B *) &o->mUnk_5f4;
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[0] = w.mUnk_00[0];
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[1] = w.mUnk_00[1];
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[2] = w.mUnk_00[2];
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[3] = w.mUnk_00[3];
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[4] = w.mUnk_00[4];
                a->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[5] = w.mUnk_00[5];
            } else if (a->mUnk_00 == 1) {
                Vec3 *v = o->vfunc_130();
                a->mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.x = v->x;
                a->mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.y = v->y;
                a->mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.z = v->z;
                a->mUnk_34.mUnk_00.mUnk_00.mUnk_18 = o->vfunc_138();
                a->mUnk_34.mUnk_00.mUnk_00.mUnk_08 = *(s32 *) &o->mUnk_4a8;
                a->mUnk_34.mUnk_31 = (o->mUnk_418 & 0x01000000) != 0 ? 1 : 0;
            }
            a->mUnk_0c = o->mUnk_46c;
            a->mUnk_0e = o->mUnk_478;
        }
    }
}

void func_02017e9c(Unk02017a30B *a) {}

UnkStruct_02007bc4 *func_02017ea0(Unk02017a30B *a, Unk02040018E *b) {
    UnkStruct_02007bc4 *o = 0;
    if (a->mUnk_00 == 2) {
        Unk02059db8E *p;
        o = (UnkStruct_02007bc4 *) new (func_020038b0(data_020f1884))
            UnkStruct_02012c6c((Unk02003260D *) &a->mUnk_34.mUnk_00, (Unk02003260C *) b);
        if (a->mUnk_34.mUnk_00.mUnk_00B.mUnk_04 == 2 && a->mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 != -1) {
            p = b->mUnk_19e4;
            if (p != 0) {
                void *q = (void *) func_02058c70(p, a->mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04);
                if (q != 0) {
                    if (q != 0) {
                        ((UnkStruct_02007bc4 *) q)->vfunc_04();
                    }
                }
                func_02058c0c(p, (Unk02003260A *) o, a->mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04);
            }
        }
    } else if (a->mUnk_00 == 1) {
        Unk02059db8E *p;
        o = (UnkStruct_02007bc4 *) func_020038b0(data_020f1884);
        if (o != 0) {
            o = (UnkStruct_02007bc4 *) func_0202d20c(o, (Unk02040018S *) &a->mUnk_34.mUnk_00, b);
        }
        if (a->mUnk_34.mUnk_00.mUnk_00.mUnk_24 == b->mUnk_08 && a->mUnk_34.mUnk_00.mUnk_00.mUnk_26 != -1) {
            p = b->mUnk_19e4;
            if (p != 0) {
                void *q = (void *) func_02058c70(p, a->mUnk_34.mUnk_00.mUnk_00.mUnk_26);
                if (q != 0) {
                    if (q != 0) {
                        ((UnkStruct_02007bc4 *) q)->vfunc_04();
                    }
                }
                func_02058c0c(p, (Unk02003260A *) o, a->mUnk_34.mUnk_00.mUnk_00.mUnk_26);
            }
        }
        if (a->mUnk_34.mUnk_30 != 0) {
            o->vfunc_cc();
        }
        if (a->mUnk_34.mUnk_31 != 0) {
            o->mUnk_418 |= 0x01000000;
        }
    }
    func_02007830((Unk02003260G *) &a->mUnk_04, o);
    o->mUnk_46c = a->mUnk_0c;
    o->mUnk_478 = a->mUnk_0e;
    if (a->mUnk_31 != 0) {
        a->mUnk_31 = 0;
        func_02017ce8(a);
    }
    return o;
}
