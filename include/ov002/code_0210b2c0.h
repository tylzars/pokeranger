#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_02014158.h"
#include "main/code_02095958.h"
#include "main/code_02045bc0.h"
#include "main/code_02046ed8.h"
#include "main/code_02063c04.h"
#include "main/code_02096af4.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "main/code_020147d4.h"
#include "main/code_02098a3c.h"
#include "main/code_02097f4c.h"
#include "main/code_020697bc.h"
#include "main/code_02088c34.h"
#include "main/code_0201f150.h"
#include "main/code_02064648.h"

struct Unk0201c78c;
struct Unk02092d04E;
struct Unk020fb90c;
struct Unk020fb90cC;
class UnkStruct_020346f0;
class ModeField;
class Unk02108820B;
struct Unk02108820C;

extern s32 data_ov002_0210c520;
extern s32 data_ov002_0210c524;
extern s32 data_ov002_0210c528;
extern s32 data_ov002_0210caa8;

class Unk0210b404B {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual s32 func_v4();
};

struct Unk0210b870B {
    Unk0210b870B() {}
    ~Unk0210b870B() {}
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
};

void func_ov002_0210b2c0();
s32 func_ov002_0210b364(void *a, s32 b, s32 c, Unk02003260A *d);
void func_ov002_0210b870(ModeField *a, s32 b, s32 c);
void func_ov002_0210c0a4();

class ModeFieldInit : public Mode {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ModeFieldInit();
    virtual ~ModeFieldInit() {}
};

struct Unk0210b9d8F : public Unk020f46b4 {
    Unk0210b9d8F() {
        func_02069824(this);
    }
    ~Unk0210b9d8F() {
        func_02069804(this);
    }

    /* 08 */ u8 pad_08[0x24];
};

struct Unk02097f4cB : public Unk02097f4c {
    Unk02097f4cB() {
        func_0209892c(this);
    }
};

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
    ~Unk020f4754B() {
        func_02098f18(this);
    }
};

struct Unk0210b9d8I : public Unk02003260G {
    Unk0210b9d8I() {
        mUnk_00 = 0;
    }
};

struct Unk0210b9d8G : public Unk020f1898 {
    Unk0210b9d8G() {
        func_020147d4(this);
    }
    ~Unk0210b9d8G() {
        func_020147b4((Unk020147b4A *) this);
    }
};

struct Unk0210b9d8H : public Unk02095958A {
    Unk0210b9d8H() {
        func_02095ad8((u8 *) this);
    }
    ~Unk0210b9d8H() {
        func_02095ab8((u8 *) this);
    }
};

class ModeField : public ModeFieldInit, public TPTargetMgr {
public:
    ModeField();
    s32 func_ov002_020fa88c(s32 a, s32 b);
    s32 func_ov002_020fa8e4(s32 a, s32 b);
    void func_ov002_020fa3a0();
    void func_ov002_020fa3b8();
    void func_ov002_020fa3d0();
    s32 func_ov002_020fa3e8(s32 a);
    s32 func_ov002_020fa3fc(s32 a);
    s32 func_ov002_020fa40c(s32 a, s32 b);
    s32 func_ov002_020fa424(s32 a);
    s32 func_ov002_020fa434(s32 a);
    s32 func_ov002_020fa444(s32 a);
    void func_ov002_020fa454();
    s32 *func_ov002_020fa460(s32 a);
    u8 func_ov002_020fa478(s32 a);
    s32 func_ov002_020fa488();
    u8 *func_ov002_020fa498(s32 a);
    u8 func_ov002_020fa4b0(s32 a);
    u8 *func_ov002_020fa4c8(s32 a);
    void func_ov002_020fa4e0(s32 a, s32 b);
    s32 func_ov002_020fa4f8(s32 a);
    void func_ov002_020fa50c(s32 a, s32 b);
    void func_ov002_020fa524(s32 a, s32 b);
    void func_ov002_020fa544(s32 a, u8 b);
    void func_ov002_020fa564(s32 a, s32 b, u8 c);
    s32 func_ov002_020fa584(s32 a);
    void func_ov002_020fa59c(s32 a, s32 b, s32 c, u8 d);
    s32 func_ov002_020fa5d8(s32 a);
    void func_ov002_020fa5f0(s32 a, s32 b, s32 c);
    s32 func_ov002_020fa610(s32 a);
    void func_ov002_020fa628(s32 a, s32 b);
    void func_ov002_020fa640(s32 a, s32 b);
    s32 func_ov002_020fa658();
    s32 func_ov002_020fa664();
    void func_ov002_020fa670(s32 a);
    void func_ov002_020fa68c(s32 a);
    void func_ov002_020fa6a8(s32 a);
    void func_ov002_020fa6b4(u8 a);
    void func_ov002_020fa6c0(u8 a);
    void func_ov002_020fa6cc(Unk02003260A *a);
    void func_ov002_020fa6dc(u8 a);
    u8 func_ov002_020fa6e8();
    void func_ov002_020fa6f4(s32 a, s32 b, u8 c);
    BOOL func_ov002_020fa720(s32 a);
    void func_ov002_020fa748(s32 a);
    void func_ov002_020fa764(s32 a, u8 b);
    void func_ov002_020fa778();
    void func_ov002_020fa77c(s32 a);
    void func_ov002_020fa798(s32 a, Vec3 *b);
    void func_ov002_020fa7d0(s32 a, Vec3 *b);
    void func_ov002_020fa808(s32 a, u8 b);
    void func_ov002_020fa81c(s32 a);
    void func_ov002_020fa834(s32 a);
    void func_ov002_020fa84c(s32 a, u8 b);
    void func_ov002_020fa860(s32 a);
    virtual ~ModeField();
    s32 func_ov002_02107ed0(s32 a, s32 b);
    s32 func_ov002_02107da0(s32 a, UnkStruct_020346f0 *b, s32 c);
    s32 func_ov002_02107d38(s32 a, UnkStruct_020346f0 *b);
    s32 func_ov002_02107ce4(s32 a);
    void func_ov002_02107ca4(s32 a);
    void func_ov002_02107c58(s32 a);
    void func_ov002_02107c30(s32 a, s32 b);
    void func_ov002_02107c00(s32 a, s32 b);
    void func_ov002_02107bc8(s32 a, s32 b);
    void func_ov002_02107bb0(s32 a);
    UnkStruct_0201f3d0 func_ov002_02107914(Vec3 *a, UnkStruct_020346f0 *b);
    s32 func_ov002_02108134(s32 a);
    s32 func_ov002_021078f0(s32 a, u32 b, s32 c);
    s32 func_ov002_021078cc(s32 a, s32 b);
    s32 func_ov002_021078a8(s32 a, s32 b, s32 c);
    s32 func_ov002_02107880(s32 a, s32 b, const char *c, s32 d);
    s32 func_ov002_02107854(s32 a, s32 b, UnkStruct_020346f0 *c, u8 d, u8 e);
    s32 func_ov002_02107824(s32 a, s32 b, u8 c, u8 d);
    s32 func_ov002_021077fc(s32 a, s32 b, const char *c, s32 d);
    s32 func_ov002_021077d8(s32 a, s32 b, u8 c);
    s32 func_ov002_021077b4(s32 a, s32 b);
    s32 func_ov002_02107794(s32 a);
    s32 func_ov002_02107774(s32 a);
    s32 func_ov002_02107754(s32 a);
    s32 func_ov002_02107734(s32 a);
    s32 func_ov002_02107714(s32 a);
    s32 func_ov002_021076f4(s32 a);
    void func_ov002_021076d4(s32 a, s32 b);
    s32 func_ov002_021076b4(s32 a);
    s32 func_ov002_02107694(s32 a);
    void func_ov002_02107674(s32 a, s32 b);
    s32 func_ov002_02107650(s32 a, s32 b, Unk02003260A *c);
    s32 func_ov002_0210762c(s32 a, UnkStruct_020346f0 *b, UnkStruct_020346f0 *c);
    s32 func_ov002_02107600(s32 a, s32 b, UnkStruct_020346f0 *c, UnkStruct_020346f0 *d, UnkStruct_020346f0 *e);
    s32 func_ov002_021075dc(s32 a, s32 b);
    s32 func_ov002_021075b8(s32 a, s32 b);
    void func_ov002_02107598(s32 a, u8 b);
    s32 func_ov002_02107578(s32 a);
    s32 func_ov002_02107558(s32 a);
    s32 func_ov002_02107384(s32 a, UnkStruct_020346f0 *b);
    s32 func_ov002_02107350(s32 a);
    s32 func_ov002_021072d8(s32 a);
    s32 func_ov002_021072a4(s32 a);
    s32 func_ov002_02107244(s32 a);
    s32 func_ov002_021071f8(s32 a, s32 b);
    s32 func_ov002_021071ac(s32 a, s32 b);
    s32 func_ov002_0210713c(s32 a, s32 b);
    s32 func_ov002_02107118(s32 a, u32 b);
    s32 func_ov002_02106f78(s32 a);
    s32 func_ov002_02106f38(s32 a);
    s32 func_ov002_02106eec(s32 a, s32 b);
    void func_ov002_02106edc(s32 a, s32 b);
    s32 func_ov002_02106ebc();
    void func_ov002_02106e80(u8 a);
    void func_ov002_02106e60(u8 a);
    virtual s32 func_v0(s32 a, s32 b);
    virtual s32 func_v1(s32 a, s32 b);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual void func_v4(s32 a, s32 b);
    virtual void func_v5(s32 a, s32 b);
    virtual s32 func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual s32 func_v12(s32 a, s32 b);
    virtual s32 func_v13(s32 a, s32 b, s32 c);
    virtual s32 func_v14(s32 a, s32 b, s32 c);
    virtual s32 func_v15(s32 a, s32 b, s32 c);
    virtual s32 func_v16(s32 a, s32 b, s32 c, s32 d);
    virtual s32 func_v17(s32 a, s32 b, s32 c);
    virtual s32 func_v18(s32 a, s32 b, s32 c);
    virtual s32 func_v19(s32 a, s32 b);
    virtual s32 func_v20(s32 a);
    virtual s32 func_v21(s32 a);
    virtual s32 func_v22(s32 a, s32 b);
    virtual s32 func_v23(s32 a);
    virtual s32 func_v24(s32 a);
    virtual s32 func_v25(s32 a);
    virtual void func_v26(s32 a, s32 b);
    virtual s32 func_v27(s32 a);
    virtual s32 func_v28(s32 a);
    virtual void func_v29(s32 a, s32 b);
    virtual s32 func_v30(s32 a, s32 b, s32 c);
    virtual s32 func_v31(s32 a, s32 b, s32 c);
    virtual s32 func_v32(s32 a, s32 b, s32 c);
    virtual s32 func_v33(s32 a, s32 b);
    virtual s32 func_v34(s32 a, s32 b);
    virtual s32 func_v35(s32 a);
    virtual void func_v36(s32 a, s32 b);
    virtual s32 func_v37(s32 a);
    virtual s32 func_v38(s32 a, Unk02003260A *b);
    virtual s32 func_v39(s32 a);
    virtual s32 func_v40(s32 a);
    virtual s32 func_v41(s32 a);
    virtual s32 func_v42(s32 a);
    virtual s32 func_v43(s32 a, s32 b);
    virtual s32 func_v44(s32 a, s32 b);
    virtual s32 func_v45(s32 a, s32 b);
    virtual s32 func_v46(s32 a);
    virtual s32 func_v47(s32 a);
    virtual s32 func_v48(s32 a);
    virtual s32 func_v49(s32 a);
    virtual UnkStruct_0201f3d0 func_v50(s32 a, s32 b);
    virtual s32 func_v51(s32 a, s32 b, s32 c);
    virtual s32 func_v52(s32 a, s32 b, s32 c);
    virtual s32 func_v53(s32 a);
    virtual s32 func_v54(s32 a);
    virtual s32 func_v55(s32 a);
    virtual s32 func_v56(s32 a);
    virtual s32 func_v57(s32 a);
    virtual void func_v58(s32 a, s32 b);
    virtual s32 func_v59(s32 a);
    virtual void func_v60(s32 a, s32 b);
    virtual void func_v61(s32 a, s32 b);
    virtual void func_v62(s32 a, s32 b);
    virtual s32 func_v63(s32 a);
    virtual s32 func_v64(s32 a);
    virtual s32 func_v65(s32 a);
    virtual s32 func_v66(s32 a, s32 b);
    virtual void func_v67(s32 a);
    virtual void func_v68(s32 a, s32 b, s32 c);
    virtual s32 func_v69(s32 a);
    virtual void func_v70(s32 a, s32 b, s32 c, u8 d);
    virtual s32 func_v71(s32 a);
    virtual void func_v72(s32 a, s32 b, s32 c);
    virtual s32 func_v73(s32 a);
    virtual void func_v74(s32 a, s32 b);
    virtual void func_v75(s32 a, s32 b);
    virtual s32 func_v76(s32 a, s32 b);
    virtual s32 func_v77(s32 a, s32 b, s32 c);
    virtual s32 func_v78(s32 a, s32 b);
    virtual s32 func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void func_v81(s32 a);
    virtual void func_v82(s32 a, s32 b);
    virtual void func_v83(s32 a, s32 b);
    virtual void func_v84(s32 a, s32 b);
    virtual void func_v85(s32 a);
    virtual s32 func_v86();
    virtual s32 func_v87();
    virtual s32 func_v88(s32 a, s32 b);
    virtual s32 func_v89(s32 a);
    virtual s32 func_v90(s32 a);
    virtual s32 func_v91(s32 a, s32 b);
    virtual void func_v92(s32 a, s32 b);
    virtual s32 func_v93();
    virtual s32 func_v94(s32 a);
    virtual void func_v95(s32 a, s32 b);
    virtual s32 func_v96(s32 a, s32 b);
    virtual s32 func_v97();
    virtual void func_v98(s32 a);
    virtual void func_v99(s32 a);
    virtual void func_v100(s32 a);
    virtual void func_v101(s32 a);
    virtual void func_v102(s32 a);
    virtual void func_v103(s32 a);
    virtual void func_v104(s32 a);
    virtual void func_v105(s32 a);
    virtual void func_v106(s32 a);
    virtual s32 func_v107();
    virtual void func_v108(s32 a, s32 b, s32 c);
    virtual s32 func_v109(s32 a);
    virtual void func_v110(s32 a);
    virtual void func_v111(s32 a, s32 b);
    virtual void func_v112(s32 a, s32 b, s32 c);
    virtual s32 func_v113(s32 a, s32 b, s32 c, s32 d);
    virtual s32 func_v114(s32 a);
    virtual void func_v115(s32 a);
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();
    virtual s32 func_v120(s32 a);
    virtual s32 func_v121(s32 a, s32 b);
    virtual s32 func_v122(s32 a);
    virtual s32 func_v123(s32 a);
    virtual s32 func_v124(s32 a, s32 b);
    virtual s32 func_v125(s32 a, s32 b);
    virtual s32 func_v126(s32 a, s32 b);
    virtual void func_v127(s32 a);
    virtual void func_v128();
    virtual s32 func_v129(s32 a, s32 b);
    virtual s32 func_v130(s32 a, s32 b, s32 c);
    virtual s32 func_v131(s32 a, s32 b);
    virtual s32 func_v132(s32 a, s32 b);
    virtual void vfunc_2(s32 a);
    virtual void vfunc_3();
    virtual void vfunc_4(s32 a);
    virtual void vfunc_5(s32 a);
    virtual void vfunc_6(s32 a, s32 b);
    virtual void vfunc_7(s32 a, Vec3 *b);
    virtual void vfunc_8(s32 a, Vec3 *b);
    virtual void vfunc_9(s32 a);
    virtual void vfunc_10(s32 a);
    virtual void vfunc_11(s32 a, s32 b);
    virtual s32 vfunc_12(s32 a, Unk020346f0D *b, Unk02003260A *c);
    virtual s32 vfunc_13(s32 a, Unk02003260A *b);
    virtual s32 vfunc_14(s32 a, Unk02003260A *b);
    s32 func_ov002_02106ca8();
    s32 func_ov002_02106cd8(s32 b, s32 c);
    void func_ov002_02106d2c();
    void func_ov002_02106e8c(u8 b);
    void func_ov002_02106e98(u8 b);
    void func_ov002_02106ea4(u8 b);
    void func_ov002_02106eb0();
    s32 func_ov002_02106fb8(u8 b);
    s32 func_ov002_02106fc8(u8 b);
    void func_ov002_02107020(u8 b);
    void func_ov002_02107048(u8 b, s32 c);
    s32 func_ov002_0210727c(s32 b, Unk02003260C *c);
    s32 func_ov002_0210731c(s32 b);
    s32 func_ov002_02107f2c(s32 b);
    s32 func_ov002_02107fe4(s32 b);
    s32 func_ov002_02108048(s32 b);
    s32 func_ov002_021080ac(s32 b, s32 c);
    void func_ov002_02108238();
    s32 func_ov002_02108254(s32 b, s32 c, Unk02040018E *d, s32 e, s32 f);
    s32 func_ov002_0210a5c8(s32 b, s32 c);
    s32 func_ov002_0210a5d8(s32 b, u8 c);
    void func_ov002_0210a858();
    s32 func_ov002_0210b2fc(s32 b);
    void func_ov002_0210b31c(s32 b);
    void func_ov002_0210b338(s32 b, s32 c, Unk02003260A *d, u8 e);
    s32 func_ov002_0210b37c(Unk020fb90cC *b);
    s32 func_ov002_0210b3a0(Unk02092d04E *b);
    s32 func_ov002_0210b3c8(s32 b, Vec3 *c, Unk0210b404B *d);
    s32 func_ov002_0210b404(s32 b, Vec3 *c, Unk0210b404B *d);
    void func_ov002_0210b4c0();
    void func_ov002_0210b4f8();
    void func_ov002_0210b530();
    void func_ov002_0210b55c(Unk02014c24 *b);
    void func_ov002_0210b598();
    void func_ov002_0210b5e0();
    void func_ov002_0210b6a0(s32 b, s32 c);
    void func_ov002_0210b6f4(s32 b, s32 c);
    void func_ov002_0210b710();
    void func_ov002_0210b7a8(s32 b);
    void func_ov002_0210b854(s32 b, s32 c);
    void func_ov002_0210b8cc(Unk02014c24 *b);
    s32 func_ov002_0210c0d4();
    void func_ov002_0210c0f4();
    s32 func_ov002_0210c2a8(s32 b, s32 c, s32 d, s32 e);
    s32 func_ov002_02108fe0(s32 b, Unk02108820B *c);
    s32 func_ov002_021090c4(s32 b, Unk02108820B *c);
    s32 func_ov002_02109194(s32 b, Unk02108820C *c, Unk02108820B *d);
    s32 func_ov002_021092a0(s32 b, Unk02108820B *c);
    s32 func_ov002_02109314(s32 b, Unk02108820B *c);
    s32 func_ov002_02109318(s32 b, Unk02108820B *c);
    s32 func_ov002_0210931c(s32 b, Unk02108820B *c);
    s32 func_ov002_021093d4(s32 b, Unk02108820B *c);
    s32 func_ov002_02109408(s32 b, Unk02108820B *c);
    s32 func_ov002_0210940c(s32 b, Unk02108820B *c);
    s32 func_ov002_021094b8(s32 b, Unk02108820B *c);
    s32 func_ov002_021094d4(s32 b, Unk02108820B *c);
    s32 func_ov002_0210955c(s32 b, Unk02108820B *c);
    s32 func_ov002_02109684(s32 b, Unk02108820B *c);
    s32 func_ov002_021098f0(s32 b, Unk02108820B *c);
    s32 func_ov002_02109f14(s32 b, Unk02108820C *c, Unk02108820B *d);

    /* 00c8 */ UnkStruct_02064648 mUnk_00c8;
    /* 00d0 */ Unk0201c78c *mUnk_00d0;
    /* 00d4 */ Unk0210b9d8G mUnk_00d4;
    /* 00e4 */ Unk0210b9d8H mUnk_00e4;
    /* 00f4 */ u8 pad_00f4[0x7f0];
    /* 08e4 */ Unk0210b9d8F mUnk_08e4;
    /* 0910 */ MapMgr mUnk_0910;
    /* 7ce0 */ UnkStruct_02096d18 mUnk_7ce0;
    /* b2c4 */ Unk02097f4cB mUnk_b2c4;
    /* b2f0 */ UnkStruct_02097f74 mUnk_b2f0;
    /* b320 */ Unk020f4754B mUnk_b320;
    /* b38c */ UnkStruct_02063c04 mUnk_b38c;
    /* b974 */ s32 mUnk_b974;
    /* b978 */ s32 mUnk_b978;
    /* b97c */ s32 mUnk_b97c;
    /* b980 */ s32 mUnk_b980;
    /* b984 */ s32 mUnk_b984;
    /* b988 */ s32 mUnk_b988;
    /* b98c */ u8 mUnk_b98c;
    /* b98d */ u8 mUnk_b98d;
    /* b98e */ u8 mUnk_b98e;
    /* b98f */ u8 mUnk_b98f;
    /* b990 */ Unk0210b9d8I mUnk_b990;
    /* b998 */ u8 mUnk_b998;
    /* b999 */ u8 mUnk_b999;
    /* b99a */ u8 mUnk_b99a;
    /* b99b */ u8 mUnk_b99b;
    /* b99c */ u8 mUnk_b99c;
    /* b99d */ u8 mUnk_b99d;
    /* b99e */ u8 mUnk_b99e;
    /* b99f */ u8 mUnk_b99f;
    /* b9a0 */ u8 mUnk_b9a0;
    /* b9a1 */ u8 pad_b9a1[0x1];
    /* b9a2 */ u16 mUnk_b9a2;
    /* b9a4 */ u16 mUnk_b9a4;
    /* b9a6 */ u8 mUnk_b9a6;
    /* b9a7 */ u8 mUnk_b9a7;
    /* b9a8 */ Unk020b5214B **mUnk_b9a8;
    /* b9ac */ void *mUnk_b9ac;
    /* b9b0 */ Unk02014c24 *mUnk_b9b0;
    /* b9b4 */ s32 mUnk_b9b4;
    /* b9b8 */ UnkStruct_02047104 mUnk_b9b8[1];
    /* bf90 */ s32 mUnk_bf90;
    /* bf94 */ u16 mUnk_bf94;
    /* bf96 */ u8 pad_bf96[0x2];
    /* bf98 */ s32 mUnk_bf98;
    /* bf9c */ union {
        s32 mUnk_bf9c;
        u16 mUnk_bf9cB[2];
    };
    /* bfa0 */ union {
        s32 mUnk_bfa0;
        u8 mUnk_bfa0B;
    };
    /* bfa4 */ Unk020fb90c *mUnk_bfa4[1];
    /* bfa8 */ MenuMgr *mUnk_bfa8;
    /* bfac */ UnkStruct_020fa8f8 mUnk_bfac;
};
