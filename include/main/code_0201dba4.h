#pragma once

#include "types.h"
#include "main/code_02090c28.h"
#include "main/code_02029640.h"
#include "main/code_02095b14.h"
#include "main/code_02095d48.h"
#include "main/code_0202ac88.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_0201d4e4.h"
#include "main/code_02020470.h"
#include "main/code_0201f034.h"
#include "main/code_020b6508.h"
#include "main/code_020a5c54.h"
#include "main/code_0201a5c8.h"
#include "main/code_02016f20.h"
#include "main/code_02019288.h"
#include "main/code_020147d4.h"
#include "main/code_0201b174.h"
#include "code_020c22f0.h"
#include "registers.h"

extern "C" char SDK_OVERLAY_OV014_ID[];

extern "C" char SDK_OVERLAY_OV013_ID[];

extern "C" char SDK_OVERLAY_OV012_ID[];

extern "C" char SDK_OVERLAY_OV009_ID[];

extern "C" char SDK_OVERLAY_OV008_ID[];

extern "C" char SDK_OVERLAY_OV011_ID[];

extern "C" char SDK_OVERLAY_OV010_ID[];

extern "C" char SDK_OVERLAY_OV001_ID[];

extern "C" char SDK_OVERLAY_OV006_ID[];

extern "C" char SDK_OVERLAY_OV007_ID[];

extern "C" char SDK_OVERLAY_OV005_ID[];

extern "C" char SDK_OVERLAY_OV002_ID[];

extern "C" char SDK_OVERLAY_OV000_ID[];

struct Unk0201e754;
struct Unk02003260A;
struct Unk02014c24;
struct Unk02092d04E;
struct Unk020fb90cC;
class Unk0210b404B;
class UnkStruct_020346f0;
struct ModeBank;
struct Unk020f4fbcB;
struct Unk020f4fbcC;
struct Unk020f4fbcE;
class Mode;
class UnkStruct_0201f3d0;

void func_0201ef40(ModeBank *a);

struct Unk0201e8d0C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

void func_0201eec4(Unk0201e8d0C *a);

struct Unk0201e330 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
};

void func_0201e320(void *a, s32 b);
s32 func_0201e4b4(Unk0201e754 *a);
s32 func_0201e4c4(Unk0201e754 *a, s32 b);
void func_0201e4d4(Unk0201e754 *a, s32 b, s32 c, s32 d);
void func_0201e54c(Unk0201e754 *a, s32 b);
void func_0201e578(Unk0201e754 *a, s32 b);
void func_0201e584(Unk0201e754 *a, s32 b);
void func_0201e590(Unk0201e754 *a, s32 b);
s32 func_0201e59c(Unk0201e754 *a, s32 b, s32 c);
s32 func_0201e5d0(Unk0201e754 *a, s32 b, s32 c);
void func_0201e65c(Unk0201e754 *a, s32 b);
void func_0201e6e4(Unk0201e754 *a);
void func_0201e6f0(Unk0201e754 *a);
void func_0201e6fc(Unk0201e754 *a, s32 b);
void func_0201e754(Unk0201e754 *a);
s32 func_0201e784(Unk0201e754 *a, s32 b);
s32 func_0201e7a4(Unk0201e754 *a, s32 b, s32 c);
s32 func_0201e7cc(Unk0201e754 *a, s32 b);

typedef struct Unk020f4fb0 {
    /* 00 */ u8 mUnk_00[0x1e];
    /* 1e */ u8 mUnk_1e[0x1e];
    /* 3c */ u32 mUnk_3c;
    /* 40 */ u32 mUnk_40;
    /* 44 */ u32 mUnk_44;
    /* 48 */ u32 mUnk_48;
    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
} Unk020f4fb0;

typedef struct Unk020f4fbc {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ Unk020f4fbcB *mUnk_0c;
    /* 10 */ Unk020f4fbcE *mUnk_10;
    /* 14 */ Unk020f4fbcC *mUnk_14;
} Unk020f4fbc;

class ModeBase {
public:
    ModeBase();
    virtual s32 func_v0(s32 b, u8 c);
    virtual s32 func_v1(s32 b, s32 c);
    virtual void func_v2(s32 b, s32 c);
    virtual void func_v3();
    virtual void func_v4(s32 b, u8 c);
    virtual void func_v5(s32 b, s32 c);
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual s32 func_v11(s32 a, u32 b, s32 c);
    virtual s32 func_v12(s32 a, s32 b);
    virtual s32 func_v13(s32 a, s32 b, s32 c);
    virtual s32 func_v14(s32 a, s32 b, const char *c, s32 d);
    virtual s32 func_v15(s32 a, s32 b, UnkStruct_020346f0 *c, u8 d, u8 e);
    virtual s32 func_v16(s32 a, s32 b, u8 c, u8 d);
    virtual s32 func_v17(s32 a, s32 b, const char *c, s32 d);
    virtual s32 func_v18(s32 a, s32 b, u8 c);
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
    virtual s32 func_v30(s32 a, s32 b, Unk02003260A *c);
    virtual s32 func_v31(s32 a, UnkStruct_020346f0 *b, UnkStruct_020346f0 *c);
    virtual s32 func_v32(s32 a, s32 b, UnkStruct_020346f0 *c, UnkStruct_020346f0 *d, UnkStruct_020346f0 *e);
    virtual s32 func_v33(s32 a, s32 b);
    virtual s32 func_v34(s32 a, s32 b);
    virtual s32 func_v35(s32 a);
    virtual void func_v36(s32 a, u8 b);
    virtual s32 func_v37(s32 a);
    virtual s32 func_v38(s32 a, UnkStruct_020346f0 *b);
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
    virtual UnkStruct_0201f3d0 func_v50(Vec3 *a, UnkStruct_020346f0 *b);
    virtual s32 func_v51(s32 b, Vec3 *c, Unk0210b404B *d);
    virtual s32 func_v52(s32 b, Vec3 *c, Unk0210b404B *d);
    virtual s32 func_v53(Unk02092d04E *b);
    virtual s32 *func_v54(s32 a);
    virtual s32 func_v55(Unk020fb90cC *b);
    virtual u8 *func_v56(s32 a);
    virtual u8 *func_v57(s32 a);
    virtual void func_v58(s32 a, s32 b);
    virtual s32 func_v59(s32 a);
    virtual void func_v60(s32 a, s32 b);
    virtual void func_v61(s32 a, s32 b);
    virtual void func_v62(s32 a, u8 b);
    virtual s32 func_v63(s32 a);
    virtual u8 func_v64(s32 a);
    virtual u8 func_v65(s32 a);
    virtual s32 func_v66(s32 a, s32 b);
    virtual void func_v67(s32 a);
    virtual void func_v68(s32 a, s32 b, u8 c);
    virtual s32 func_v69(s32 a);
    virtual void func_v70(s32 a, s32 b, s32 c, u8 d);
    virtual s32 func_v71(s32 a);
    virtual void func_v72(s32 a, s32 b, s32 c);
    virtual s32 func_v73(s32 a);
    virtual void func_v74(s32 a, s32 b);
    virtual void func_v75(s32 a, s32 b);
    virtual s32 func_v76(s32 a, s32 b);
    virtual s32 func_v77(s32 a, UnkStruct_020346f0 *b, s32 c);
    virtual s32 func_v78(s32 a, UnkStruct_020346f0 *b);
    virtual s32 func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void func_v81(s32 a);
    virtual void func_v82(s32 a, s32 b);
    virtual void func_v83(s32 a, s32 b);
    virtual void func_v84(s32 a, s32 b);
    virtual void func_v85(s32 a);
    virtual s32 func_v86();
    virtual s32 func_v87();
    virtual s32 func_v88(s32 a, u32 b);
    virtual s32 func_v89(s32 a);
    virtual s32 func_v90(s32 a);
    virtual s32 func_v91(s32 a, s32 b);
    virtual void func_v92(s32 a, s32 b);
    virtual s32 func_v93();
    virtual s32 func_v94(s32 a);
    virtual void func_v95(s32 a, s32 b);
    virtual s32 func_v96(s32 b, s32 c);
    virtual s32 func_v97();
    virtual void func_v98(Unk02014c24 *b);
    virtual void func_v99(s32 a);
    virtual void func_v100(s32 a);
    virtual void func_v101(u8 a);
    virtual void func_v102(u8 a);
    virtual void func_v103(Unk02003260A *a);
    virtual void func_v104(u8 a);
    virtual void func_v105(u8 a);
    virtual void func_v106(u8 a);
    virtual u8 func_v107();
    virtual void func_v108(s32 a, s32 b, u8 c);
    virtual BOOL func_v109(s32 a);
    virtual void func_v110(s32 a);
    virtual s32 func_v111(s32 b, s32 c, Unk02003260A *d);
    virtual void func_v112(s32 b, s32 c, Unk02003260A *d, u8 e);
    virtual s32 func_v113(s32 b, s32 c, s32 d, s32 e);
    virtual s32 func_v114(s32 b);
    virtual void func_v115(s32 b);

    /* 04 */ s32 mUnk_04;
};

class ModeTitle;
class ModeField;
class ModeNameselect;
class ModeDistselect;
class ModeLetter;
class ModeWarning;
class ModeCopyright;
class ModeTravel;
class ModeStaffroll;
class ModeSaveComplete;
class ModeCheckSystem;
class ModeCommu;
class ModeDictionary;

class ObjPlttVramSubMgr;
class ObjPlttVramMainMgr;
class ObjMainMgr;
class ObjSubMgr;

extern ObjPlttVramMainMgr *data_020f473c;
extern ObjPlttVramSubMgr *data_020f4740;
extern ObjMainMgr *data_020f197c;

class ObjPlttVramMainMgr : public ObjPlttVramMgrBase {
public:
    ObjPlttVramMainMgr() {
        data_020f473c = this;
    }
    ~ObjPlttVramMainMgr() {
        data_020f473c = NULL;
    }
    virtual s32 func_v0() {
        return GetObjExtPlttBank() != 0;
    }
};

class ObjPlttVramSubMgr : public ObjPlttVramMgrBase {
public:
    ObjPlttVramSubMgr() {
        data_020f4740 = this;
    }
    ~ObjPlttVramSubMgr() {
        data_020f4740 = NULL;
    }
    virtual s32 func_v0() {
        return GetSubObjExtPlttBank() != 0;
    }
};

class ObjMgrBase {
public:
    ObjMgrBase(s32 b) {
        mUnk_0004 = -1;
        mUnk_0408 = 0;
        mUnk_040c = 0;
        mUnk_0410 = 0;
        mUnk_0414 = 0;
        func_02095c48(&mUnk_0418, b);
        func_0202ac88(&mUnk_3c38);
    }
    virtual ~ObjMgrBase() {}
    virtual void func_v2(s32 a, s32 b) = 0;
    virtual void func_v3(s32 a, s32 b) = 0;

    /* 0004 */ u32 mUnk_0004;
    /* 0008 */ Unk020f1984C mUnk_0008[32];
    /* 0408 */ Obj *mUnk_0408;
    /* 040c */ Obj *mUnk_040c;
    /* 0410 */ Obj *mUnk_0410;
    /* 0414 */ Obj *mUnk_0414;
    /* 0418 */ Unk02095b54 mUnk_0418;
    /* 3c38 */ u32 mUnk_3c38;
};

class ObjMainMgr : public ObjMgrBase {
public:
    ObjMainMgr(s32 b);
    virtual ~ObjMainMgr() {
        data_020f197c = NULL;
    }
    virtual void func_v2(s32 a, s32 b) {
        ((u8 *) &reg_G2_MOSAIC)[1] = a | (b << 4);
    }
    virtual void func_v3(s32 a, s32 b) {
        func_020b6674(data_020f5008, 53, a, 0, b);
    }

    /* 3c3c */ ObjPlttVramMainMgr mUnk_3c3c;
};

class ObjSubMgr : public ObjMgrBase {
public:
    ObjSubMgr(s32 b);
    virtual ~ObjSubMgr() {
        data_020f1984 = NULL;
    }
    virtual void func_v2(s32 a, s32 b) {
        ((u8 *) &reg_G2S_DB_MOSAIC)[1] = a | (b << 4);
    }
    virtual void func_v3(s32 a, s32 b) {
        func_020b6674(data_020f5008, 102, a, 0, b);
    }

    /* 3c3c */ ObjPlttVramSubMgr mUnk_3c3c;
};

class ModeSoundLoad {
public:
    virtual ~ModeSoundLoad();
};

class FactoryBase {
public:
    virtual Mode *func_v0() = 0;
    virtual s32 func_v1() = 0;
};

template <class F, class M> class Factory : public FactoryBase {
public:
    Factory(F **p) {
        *p = (F *) this;
    }
    virtual Mode *func_v0();
};

class FactoryModeTitle : public Factory<FactoryModeTitle, ModeTitle> {
public:
    inline FactoryModeTitle();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV000_ID;
    }
};

class FactoryModeField : public Factory<FactoryModeField, ModeField> {
public:
    inline FactoryModeField();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV002_ID;
    }
};

class FactoryModeNameselect : public Factory<FactoryModeNameselect, ModeNameselect> {
public:
    inline FactoryModeNameselect();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV005_ID;
    }
};

class FactoryModeDistselect : public Factory<FactoryModeDistselect, ModeDistselect> {
public:
    inline FactoryModeDistselect();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV007_ID;
    }
};

class FactoryModeLetter : public Factory<FactoryModeLetter, ModeLetter> {
public:
    inline FactoryModeLetter();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV006_ID;
    }
};

class FactoryModeWarning : public Factory<FactoryModeWarning, ModeWarning> {
public:
    inline FactoryModeWarning();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV001_ID;
    }
};

class FactoryModeCopyright : public Factory<FactoryModeCopyright, ModeCopyright> {
public:
    inline FactoryModeCopyright();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV010_ID;
    }
};

class FactoryModeTravel : public Factory<FactoryModeTravel, ModeTravel> {
public:
    inline FactoryModeTravel();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV011_ID;
    }
};

class FactoryModeStaffroll : public Factory<FactoryModeStaffroll, ModeStaffroll> {
public:
    inline FactoryModeStaffroll();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV008_ID;
    }
};

class FactoryModeSaveComplete : public Factory<FactoryModeSaveComplete, ModeSaveComplete> {
public:
    inline FactoryModeSaveComplete();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV009_ID;
    }
};

class FactoryModeCheckSystem : public Factory<FactoryModeCheckSystem, ModeCheckSystem> {
public:
    inline FactoryModeCheckSystem();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV012_ID;
    }
};

class FactoryModeCommu : public Factory<FactoryModeCommu, ModeCommu> {
public:
    inline FactoryModeCommu();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV013_ID;
    }
};

class FactoryModeDictionary : public Factory<FactoryModeDictionary, ModeDictionary> {
public:
    inline FactoryModeDictionary();
    virtual s32 func_v1() {
        return (s32) SDK_OVERLAY_OV014_ID;
    }
};

extern FactoryModeDictionary *data_020f18cc;
extern FactoryModeCommu *data_020f18d0;
extern FactoryModeCheckSystem *data_020f18d4;
extern FactoryModeSaveComplete *data_020f18d8;
extern FactoryModeStaffroll *data_020f18dc;
extern FactoryModeTravel *data_020f18e0;
extern FactoryModeCopyright *data_020f18e4;
extern FactoryModeWarning *data_020f18e8;
extern FactoryModeLetter *data_020f18ec;
extern FactoryModeDistselect *data_020f18f0;
extern FactoryModeNameselect *data_020f18f4;
extern FactoryModeField *data_020f18f8;
extern FactoryModeTitle *data_020f18fc;

struct Unk0201ecd4A {
    Unk0201ecd4A() : mUnk_0000(0x10000), mUnk_5a78(0x4000) {}

    /* 0000 */ ObjMainMgr mUnk_0000;
    /* 5a78 */ ObjSubMgr mUnk_5a78;
};

class Mode : public ModeBank, public ModeBase, public ModeFade {
public:
    Mode();
    virtual ~Mode();
    virtual FactoryBase *func_v118() = 0;
    virtual void func_v119();
};

typedef struct Unk020f458c {
    /* 00 */ u32 mUnk_00[8];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u8 mUnk_24;
} Unk020f458c;

extern Unk020f458c *data_020f458c;

class ModeMgr : public ModeBase, public ModeFade, public ModeSoundLoad {
public:
    ModeMgr();
    virtual s32 func_v0(s32 b, u8 c);
    virtual void func_v2(s32 b, s32 c);
    virtual void func_v3();
    virtual void func_v4(s32 b, u8 c);
    virtual void func_v5(s32 b, s32 c);
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual s32 func_v11(s32 a, u32 b, s32 c);
    virtual s32 func_v12(s32 a, s32 b);
    virtual s32 func_v13(s32 a, s32 b, s32 c);
    virtual s32 func_v14(s32 a, s32 b, const char *c, s32 d);
    virtual s32 func_v15(s32 a, s32 b, UnkStruct_020346f0 *c, u8 d, u8 e);
    virtual s32 func_v16(s32 a, s32 b, u8 c, u8 d);
    virtual s32 func_v17(s32 a, s32 b, const char *c, s32 d);
    virtual s32 func_v18(s32 a, s32 b, u8 c);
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
    virtual s32 func_v30(s32 a, s32 b, Unk02003260A *c);
    virtual s32 func_v31(s32 a, UnkStruct_020346f0 *b, UnkStruct_020346f0 *c);
    virtual s32 func_v32(s32 a, s32 b, UnkStruct_020346f0 *c, UnkStruct_020346f0 *d, UnkStruct_020346f0 *e);
    virtual s32 func_v33(s32 a, s32 b);
    virtual s32 func_v34(s32 a, s32 b);
    virtual s32 func_v35(s32 a);
    virtual void func_v36(s32 a, u8 b);
    virtual s32 func_v37(s32 a);
    virtual s32 func_v38(s32 a, UnkStruct_020346f0 *b);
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
    virtual UnkStruct_0201f3d0 func_v50(Vec3 *a, UnkStruct_020346f0 *b);
    virtual s32 func_v51(s32 b, Vec3 *c, Unk0210b404B *d);
    virtual s32 func_v52(s32 b, Vec3 *c, Unk0210b404B *d);
    virtual s32 func_v53(Unk02092d04E *b);
    virtual s32 *func_v54(s32 a);
    virtual s32 func_v55(Unk020fb90cC *b);
    virtual u8 *func_v56(s32 a);
    virtual u8 *func_v57(s32 a);
    virtual void func_v58(s32 a, s32 b);
    virtual s32 func_v59(s32 a);
    virtual void func_v60(s32 a, s32 b);
    virtual void func_v61(s32 a, s32 b);
    virtual void func_v62(s32 a, u8 b);
    virtual s32 func_v63(s32 a);
    virtual u8 func_v64(s32 a);
    virtual u8 func_v65(s32 a);
    virtual s32 func_v66(s32 a, s32 b);
    virtual void func_v67(s32 a);
    virtual void func_v68(s32 a, s32 b, u8 c);
    virtual s32 func_v69(s32 a);
    virtual void func_v70(s32 a, s32 b, s32 c, u8 d);
    virtual s32 func_v71(s32 a);
    virtual void func_v72(s32 a, s32 b, s32 c);
    virtual s32 func_v73(s32 a);
    virtual void func_v74(s32 a, s32 b);
    virtual void func_v75(s32 a, s32 b);
    virtual s32 func_v76(s32 a, s32 b);
    virtual s32 func_v77(s32 a, UnkStruct_020346f0 *b, s32 c);
    virtual s32 func_v78(s32 a, UnkStruct_020346f0 *b);
    virtual s32 func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void func_v81(s32 a);
    virtual void func_v82(s32 a, s32 b);
    virtual void func_v83(s32 a, s32 b);
    virtual void func_v84(s32 a, s32 b);
    virtual void func_v85(s32 a);
    virtual s32 func_v86();
    virtual s32 func_v87();
    virtual s32 func_v88(s32 a, u32 b);
    virtual s32 func_v89(s32 a);
    virtual s32 func_v90(s32 a);
    virtual s32 func_v91(s32 a, s32 b);
    virtual void func_v92(s32 a, s32 b);
    virtual s32 func_v93();
    virtual s32 func_v94(s32 a);
    virtual void func_v95(s32 a, s32 b);
    virtual s32 func_v96(s32 b, s32 c);
    virtual s32 func_v97();
    virtual void func_v98(Unk02014c24 *b);
    virtual void func_v99(s32 a);
    virtual void func_v100(s32 a);
    virtual void func_v101(u8 a);
    virtual void func_v102(u8 a);
    virtual void func_v103(Unk02003260A *a);
    virtual void func_v104(u8 a);
    virtual void func_v105(u8 a);
    virtual void func_v106(u8 a);
    virtual u8 func_v107();
    virtual void func_v108(s32 a, s32 b, u8 c);
    virtual BOOL func_v109(s32 a);
    virtual void func_v110(s32 a);
    virtual s32 func_v111(s32 b, s32 c, Unk02003260A *d);
    virtual void func_v112(s32 b, s32 c, Unk02003260A *d, u8 e);
    virtual s32 func_v113(s32 b, s32 c, s32 d, s32 e);
    virtual s32 func_v114(s32 b);
    virtual void func_v115(s32 b);
    virtual ~ModeMgr();
    void func_0201e8d0();
    s32 func_0201e7f8(s32 a, s32 b);
    s32 func_0201e834(s32 a);
    s32 func_0201e868(s32 a, s32 b);

    /* 0000c */ u8 pad_0000c[0x58];
    /* 00064 */ Mode *mUnk_00064;
    /* 00068 */ FactoryBase *mUnk_00068;
    /* 0006c */ FactoryBase *mUnk_0006c;
    /* 00070 */ Unk0201d4f8A mUnk_00070;
    /* 00170 */ Unk0201c9c4 mUnk_00170;
    /* 01030 */ Unk0201cf54 mUnk_01030;
    /* 01360 */ Unk0201ecd4A mUnk_01360;
    /* 0c850 */ Unk020a5c54 mUnk_0c850;
    /* 0c9a4 */ Unk0201a5c8 mUnk_0c9a4;
    /* 0ce6c */ u8 pad_0ce6c[0x30];
    /* 0ce9c */ Unk020f398c mUnk_0ce9c;
    /* 0ceac */ Unk020f4734 mUnk_0ceac;
    /* 0cec0 */ Unk020f4fc8 mUnk_0cec0;
    /* 0ced4 */ Unk020f4fbc mUnk_0ced4;
    /* 0ceec */ Unk020f458c mUnk_0ceec;
    /* 0cf14 */ Unk020f4fb0 mUnk_0cf14;
    /* 0cf64 */ Unk020f18ac mUnk_0cf64;
    /* 143e0 */ Unk0201b174 mUnk_143e0;
    /* 145c8 */ u8 pad_145c8[0x3c];
    /* 14604 */ u8 mUnk_14604;
    /* 14605 */ u8 mUnk_14605;
    /* 14606 */ u8 mUnk_14606;
    /* 14607 */ u8 mUnk_14607;
    /* 14608 */ u8 mUnk_14608;
};

void func_0201f008(void *a, u32 b);
void func_0201efe8(void *a, u32 b, u32 c);
