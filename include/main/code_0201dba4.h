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
struct Unk020f1984;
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

extern ObjPlttVramMainMgr *data_020f473c;
extern ObjPlttVramSubMgr *data_020f4740;
extern Unk020f1984 *data_020f1984;
extern Unk020f1984 *data_020f197c;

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
        func_02095c48((Unk02095b54 *) &mUnk_0418, b);
        func_0202ac88(&mUnk_3c38);
    }
    virtual ~ObjMgrBase() {}
    virtual void func_v2(s32 a, s32 b) = 0;
    virtual void func_v3(s32 a, s32 b) = 0;

    /* 0004 */ s32 mUnk_0004;
    /* 0008 */ u8 pad_0008[0x400];
    /* 0408 */ s32 mUnk_0408;
    /* 040c */ s32 mUnk_040c;
    /* 0410 */ s32 mUnk_0410;
    /* 0414 */ s32 mUnk_0414;
    /* 0418 */ u8 mUnk_0418;
    /* 0419 */ u8 pad_0419[0x381f];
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
    /* 0c850 */ u8 pad_0c850[0x4];
    /* 0c854 */ s32 mUnk_0c854;
    /* 0c858 */ void *mUnk_0c858;
    /* 0c85c */ u8 pad_0c85c[0x140];
    /* 0c99c */ s32 mUnk_0c99c;
    /* 0c9a0 */ u8 mUnk_0c9a0;
    /* 0c9a1 */ u8 pad_0c9a1[0x4fb];
    /* 0ce9c */ s32 mUnk_0ce9c;
    /* 0cea0 */ void *mUnk_0cea0;
    /* 0cea4 */ void *mUnk_0cea4;
    /* 0cea8 */ void *mUnk_0cea8;
    /* 0ceac */ Unk020f4734 mUnk_0ceac;
    /* 0cec0 */ s32 mUnk_0cec0;
    /* 0cec4 */ s32 mUnk_0cec4;
    /* 0cec8 */ void *mUnk_0cec8;
    /* 0cecc */ s32 mUnk_0cecc;
    /* 0ced0 */ s32 mUnk_0ced0;
    /* 0ced4 */ s32 mUnk_0ced4;
    /* 0ced8 */ void *mUnk_0ced8;
    /* 0cedc */ void *mUnk_0cedc;
    /* 0cee0 */ s32 mUnk_0cee0;
    /* 0cee4 */ void *mUnk_0cee4;
    /* 0cee8 */ void *mUnk_0cee8;
    /* 0ceec */ u8 pad_0ceec[0x64];
    /* 0cf50 */ s32 mUnk_0cf50;
    /* 0cf54 */ s32 mUnk_0cf54;
    /* 0cf58 */ s32 mUnk_0cf58;
    /* 0cf5c */ s32 mUnk_0cf5c;
    /* 0cf60 */ u8 mUnk_0cf60;
    /* 0cf61 */ u8 mUnk_0cf61;
    /* 0cf62 */ u8 pad_0cf62[0x2];
    /* 0cf64 */ u8 mUnk_0cf64;
    /* 0cf65 */ u8 mUnk_0cf65;
    /* 0cf66 */ u8 mUnk_0cf66;
    /* 0cf67 */ u8 mUnk_0cf67;
    /* 0cf68 */ u8 pad_0cf68[0x4];
    /* 0cf6c */ u8 mUnk_0cf6c;
    /* 0cf6d */ u8 pad_0cf6d[0x1];
    /* 0cf6e */ u16 mUnk_0cf6e;
    /* 0cf70 */ u8 pad_0cf70[0x4];
    /* 0cf74 */ s32 mUnk_0cf74;
    /* 0cf78 */ u8 pad_0cf78[0x56cc];
    /* 12644 */ u8 mUnk_12644;
    /* 12645 */ u8 mUnk_12645;
    /* 12646 */ u8 pad_12646[0xa];
    /* 12650 */ u8 mUnk_12650;
    /* 12651 */ u8 pad_12651[0x1];
    /* 12652 */ u16 mUnk_12652;
    /* 12654 */ u8 pad_12654[0x9d0];
    /* 13024 */ s32 mUnk_13024;
    /* 13028 */ u16 mUnk_13028;
    /* 1302a */ u16 mUnk_1302a;
    /* 1302c */ u8 pad_1302c[0x6];
    /* 13032 */ u16 mUnk_13032;
    /* 13034 */ u16 mUnk_13034;
    /* 13036 */ u16 mUnk_13036;
    /* 13038 */ u16 mUnk_13038;
    /* 1303a */ u16 mUnk_1303a;
    /* 1303c */ u16 mUnk_1303c;
    /* 1303e */ u16 mUnk_1303e;
    /* 13040 */ u8 pad_13040[0x1350];
    /* 14390 */ void *mUnk_14390;
    /* 14394 */ s32 mUnk_14394;
    /* 14398 */ s32 mUnk_14398;
    /* 1439c */ s32 mUnk_1439c;
    /* 143a0 */ s32 mUnk_143a0;
    /* 143a4 */ u8 mUnk_143a4;
    /* 143a5 */ u8 pad_143a5[0xf];
    /* 143b4 */ s32 mUnk_143b4;
    /* 143b8 */ s32 mUnk_143b8;
    /* 143bc */ s32 mUnk_143bc;
    /* 143c0 */ s32 mUnk_143c0;
    /* 143c4 */ s32 mUnk_143c4;
    /* 143c8 */ s32 mUnk_143c8;
    /* 143cc */ u8 mUnk_143cc;
    /* 143cd */ u8 pad_143cd[0x3];
    /* 143d0 */ s32 mUnk_143d0;
    /* 143d4 */ s32 mUnk_143d4;
    /* 143d8 */ s32 mUnk_143d8;
    /* 143dc */ s32 mUnk_143dc;
    /* 143e0 */ u16 mUnk_143e0;
    /* 143e2 */ u8 pad_143e2[0x136];
    /* 14518 */ void *mUnk_14518;
    /* 1451c */ void *mUnk_1451c;
    /* 14520 */ void *mUnk_14520;
    /* 14524 */ s32 mUnk_14524;
    /* 14528 */ s32 mUnk_14528;
    /* 1452c */ s32 mUnk_1452c;
    /* 14530 */ s32 mUnk_14530;
    /* 14534 */ s32 mUnk_14534;
    /* 14538 */ s32 mUnk_14538;
    /* 1453c */ s32 mUnk_1453c;
    /* 14540 */ s32 mUnk_14540;
    /* 14544 */ u8 pad_14544[0xc0];
    /* 14604 */ u8 mUnk_14604;
    /* 14605 */ u8 mUnk_14605;
    /* 14606 */ u8 mUnk_14606;
    /* 14607 */ u8 mUnk_14607;
    /* 14608 */ u8 mUnk_14608;
};

typedef struct Unk020f458c {
    /* 00 */ u32 mUnk_00[8];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u8 mUnk_24;
} Unk020f458c;

extern Unk020f458c *data_020f458c;

typedef struct Unk020f1984 {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c(void *a, u32 b);
    /* 0x0004 */ u32 mUnk_04;
    /* 0x0008 */ Unk020f1984C mUnk_08[32];
    /* 0x0408 */ Obj *mUnk_408;
    /* 0x040c */ Obj *mUnk_40c;
    /* 0x0410 */ Obj *mUnk_410;
    /* 0x0414 */ Obj *mUnk_414;
    /* 0x0418 */ u8 pad_0418[0x4];
    /* 0x041c */ s32 mUnk_041c;
    /* 0x0420 */ void *mUnk_0420;
    /* 0x0424 */ u8 pad_0424[0x3814];
    /* 0x3c38 */ u32 mUnk_3c38;
} Unk020f1984;

void func_0201f008(void *a, u32 b);
void func_0201efe8(void *a, u32 b, u32 c);
