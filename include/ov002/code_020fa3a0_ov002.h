#pragma once

class Map;
class UnkStruct_0204774c;
struct MapRecord;

#include "types.h"

class ModeField;

struct Unk02003260A;
struct Unk020fb90c;
struct MapRecord;
struct MissionState;
class UnkStruct_02007bc4;
class Pokemon;

s32 RemapMapId(s32 mapId);
s32 GetPokemonCountOverLimit(s32 playerIndex);
void func_ov002_021088dc(s32 playerIndex);
UnkStruct_02007bc4 *func_ov002_0210893c(Map *map);
void func_ov002_02108994(s32 playerIndex, Vec3 pos, u8 c, u8 d);
void func_ov002_021089dc(s32 playerIndex, Unk02003260A *character);
s32 IsPlayerControlDone(s32 playerIndex);
void RunPlayerInCurve(s32 playerIndex, Vec3 *b);
void RunPlayerToOffsetZ(s32 playerIndex, Vec3 *pos);
void RunPlayerToOffsetX(s32 playerIndex, Vec3 *pos);
void WalkPlayerForward(s32 playerIndex);
void SetPlayerProbeDisabled(s32 playerIndex, u8 disabled);
void RunPlayerTo(s32 playerIndex, Vec3 *pos);
void TurnPlayerTo(s32 playerIndex, Unk02003260A *character);

class Unk02108820B {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual class UnkStruct_02007bc4 *vfunc_0c();
};

class Unk02108820B;

class Unk021098f0A {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(s32 a);
};

struct Unk0210a8c0B {
    /* 00 */ s32 mUnk_00[4];
};

struct Unk0210b130C {
    /* 00 */ s32 mUnk_00[13];
};

struct Unk0210b130B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mRecalled;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ Unk0210b130C mUnk_04;
    /* 38 */ s16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ s32 mUnk_3c;
};

struct SaveDataView {
    void func_ov002_0210b130(s32 b);
    /* 0000 */ u8 pad_0000[0xec4];
    /* 0ec4 */ u8 mUnk_0ec4;
    /* 0ec5 */ u8 pad_0ec5[0x1];
    /* 0ec6 */ u16 mMemberCount;
    /* 0ec8 */ u8 pad_0ec8[0x18];
    /* 0ee0 */ Unk0210b130B mMembers[24];
    /* 14e0 */ u8 mUnk_14e0;
    /* 14e1 */ u8 pad_14e1[0x2b];
    /* 150c */ u8 mUnk_150c;
    /* 150d */ u8 pad_150d[0xf];
    /* 151c */ u8 mUnk_151c;
    /* 151d */ u8 pad_151d[0x3];
    /* 1520 */ s32 mUnk_1520;
    /* 1524 */ s32 mUnk_1524;
    /* 1528 */ s32 mUnk_1528;
    /* 152c */ u8 mUnk_152c;
    /* 152d */ u8 mUnk_152d;
    /* 152e */ u8 pad_152e[0x2];
    /* 1530 */ s32 mUnk_1530;
    /* 1534 */ s32 mUnk_1534;
    /* 1538 */ s32 mUnk_1538;
    /* 153c */ s32 mUnk_153c;
    /* 1540 */ s32 mUnk_1540;
    /* 1544 */ s32 mVariables[32];
    /* 15c4 */ s32 mUnk_15c4[32];
    /* 1644 */ u8 mUnk_1644;
    /* 1645 */ u8 pad_1645[0x803];
    /* 1e48 */ u8 mUnk_1e48;
};

#include "main/code_02003260G.h"
#include "main/code_02045bc0.h"
#include "main/code_02053f40.h"
#include "main/code_02096248.h"
#include "main/code_020b7ac8.h"
#include "main/code_020d59ac.h"

struct Billboard;
class Item;
class HeapView;

struct Unk020519ccB;

struct EncountWipeNames {
    /* 00 */ const char *mUnk_00[3];
};

struct Unk0210b9d8D {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ HeapView *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020fb90cF : CharacterHandle {
    Unk020fb90cF() {
        mCharacter = 0;
    }
};

class CharacterJump : public Unk020fb90cF {
public:
    CharacterJump();
    ~CharacterJump();
    void Update();
    void Start(Unk02003260A *a, Vec3 *b, s16 c);

    /* 08 */ u8 mDone;
    /* 09 */ u8 pad_09;
    /* 0a */ s16 mJumpIndex;
    /* 0c */ s16 mJumpFrames;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ Vec3 mStartPos;
    /* 1c */ Vec3 mEndPos;
    /* 28 */ s32 mHeightPerFrame;
    /* 2c */ s32 mHeight;
    /* 30 */ HSN::FgmHandle mUnk_30;
};

struct EncountWipeParams {
    /* 00 */ s32 mKind;
    /* 04 */ Map *mMap;
    /* 08 */ UnkStruct_0204774c *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mPokemonId;
    /* 20 */ s32 mTextId;
};

class EncountWipe : public EncountWipeParams {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    EncountWipe(EncountWipeParams *a);
    void Draw();
    void Update();
    BOOL IsDone();
    ~EncountWipe();

    /* 24 */ Billboard *mCharBillboard;
    /* 28 */ Billboard *mBgBillboard;
    /* 2c */ Billboard *mUnk_2c;
    /* 30 */ Billboard *mStandBillboard;
    /* 34 */ u8 *mEncountFile;
    /* 38 */ u8 *mCaptureonFile;
    /* 3c */ ZSortCamera mCamera;
    /* 9c */ s32 mWipeFrames;
    /* a0 */ u8 mConfirmPressed;
};

#include "main/code_0209b0fc.h"
#include "main/code_020a7828.h"
#include "main/code_0201f150.h"
#include "main/code_02092d04.h"

struct SaveData;
struct SaveDataView;
struct GameData;
class MapSnatch;

struct Unk020af558A;
class UnkStruct_02053f40;
class EncountWipe;

struct Unk020fb90cB {
    Unk020fb90cB() {
        mUnk_00.mCharacter = 0;
    }

    /* 00 */ CharacterHandle mUnk_00;
    /* 08 */ s32 mUnk_08;
};

struct Unk020fb90cE {
    Unk020fb90cE() {
        mUnk_08 = 0;
    }

    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 pad_05[0x3];
    union {
        /* 08 */ s32 mUnk_08;
        /* 08 */ CharacterHandle mUnk_08B;
    };
};

struct Unk020fb90cK {
    /* 00 */ s16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

struct Unk020fb90cL {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

class Unk020fdeb4B;

class Unk0210b9d8C {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17(s32 a, s32 b);
};

struct QueuedScript {
    /* 00 */ u8 mLowPriority;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mScript;
    /* 08 */ Unk02003260A *mOwner;
};

struct Unk020fb90c {
    Unk020fb90c(s32 b, ModeField *c);
    ~Unk020fb90c();

    void func_ov002_020fe8b8_inline() {
        func_020d59ac(mUnk_6c, "");
    }
    void func_ov002_020fb8f4();
    void func_ov002_020fb908(s32 b);
    s32 func_ov002_020fb128();
    void func_ov002_020fb14c();
    void func_ov002_020fb350();
    void func_ov002_020fb74c();
    void func_ov002_020fb778();
    BOOL StartQueuedScripts();
    BOOL HasQueuedScript();
    void ClearQueuedScripts(BOOL a);
    void QueueScript(s32 a, Unk02003260A *b, u8 c);
    s32 func_ov002_020fdeb4();
    s32 func_ov002_020fe284(MapRecord *a, MapSnatch *b);
    s32 func_ov002_020fe4a4(s32 a);
    s32 func_ov002_020fe4c8(s32 a);
    s32 func_ov002_020fe4ec(s32 a);
    s32 func_ov002_020fe510(s32 a);
    s32 func_ov002_020fe534(s32 a);
    s32 func_ov002_020fe558(s32 a);
    void func_ov002_020fe57c();
    void func_ov002_020fe580(s32 a);
    s32 func_ov002_020fe5a0();
    void func_ov002_020fe5c0(s32 a);
    s32 func_ov002_020fe5d4();
    s32 func_ov002_020fe5dc();
    void func_ov002_020fe610(u8 a);
    s32 func_ov002_020fe614(s32 a);
    s32 func_ov002_020fe65c(s32 a);
    s32 func_ov002_020fe668(s32 a, Pokemon *b, Pokemon *c, Pokemon *d);
    s32 func_ov002_020fe6c8(Pokemon *a, Pokemon *b);
    s32 func_ov002_020fe710(s32 a, Unk02003260A *b);
    s32 func_ov002_020fe738();
    s32 func_ov002_020fe764();
    s32 func_ov002_020fe7c8(s32 a);
    s32 func_ov002_020fe7e8(s32 a, u8 b);
    s32 func_ov002_020fe81c(s32 a, const char *b, s32 c);
    s32 func_ov002_020fe880(s32 a, u8 b, u8 c);
    s32 func_ov002_020fe8b8(s32 a, Pokemon *b, u8 c, u8 d);
    s32 func_ov002_020fe9e4(s32 a, const char *b, s32 c);
    s32 func_ov002_020feac0(s32 a, s32 b);
    s32 func_ov002_020febf0(u32 a);
    s32 func_ov002_020feca0(u32 a, s32 b);
    Map *func_ov002_020fed34();
    s32 func_ov002_020ff694();
    void func_ov002_020ff7ec();
    void func_ov002_020ff938();
    BOOL func_ov002_020ff9ac();
    s32 func_ov002_020fb90c();
    s32 func_ov002_020fb948();
    void func_ov002_020fb980(s32 b);
    s32 func_ov002_020fb99c();
    u8 func_ov002_020fb9d4();
    s32 func_ov002_020fb9f0();
    void AddCompeScore(s32 b);
    void InitCompe(s32 b);
    s32 func_ov002_020fbbac();
    s32 func_ov002_020fbbbc(s32 b, s32 c);
    void func_ov002_020fbbd4(Unk020fb90cC *b);
    s32 func_ov002_020fbc38();
    s32 func_ov002_020fbca0();
    s32 func_ov002_020fbdac();
    Unk02003260A *func_ov002_020fbf24(s32 b, s32 c);
    void func_ov002_020fc014(s32 b, Unk02003260A *c, Unk02003260A *d, s32 f, s32 e);
    s32 func_ov002_020fc164(s32 b);
    s32 func_ov002_020fc1e4(s32 b);
    s32 func_ov002_020fc264(s32 *b, s32 c);
    void func_ov002_020fc460(u32 b);
    s32 func_ov002_020fc544(u32 b, s32 c);
    s32 func_ov002_020fc5dc(u32 b);
    void func_ov002_020fc654(s32 b);
    s32 func_ov002_020fc6e4(Unk02003260A *b);
    s32 func_ov002_020fc6e8(Unk02003260A *b);
    void func_ov002_020fc738(Unk02003260A *b);
    s32 func_ov002_020fc784(Unk02003260A *b);
    s32 func_ov002_020fd920();
    s32 func_ov002_020fd924();
    s32 func_ov002_020fd938();
    void func_ov002_020ff090();
    void func_ov002_020ff9c8();
    void func_ov002_020ffb50(s32 b);
    s32 func_ov002_020ffbe8();
    void func_ov002_020ffd24(CaptureRequest *b, u8 c);
    void func_ov002_020ffe4c(Vec3 *b, void *c, u8 d);
    s32 func_ov002_020fff98();
    s32 func_ov002_020fffac();
    s32 func_ov002_0210004c();
    s32 func_ov002_02100084();
    s32 func_ov002_0210009c();
    void func_ov002_021000ac();
    void func_ov002_021000f0();
    void func_ov002_02100110();
    ModeField *func_ov002_02106034();
    ModeField *func_ov002_021061b4();
    s32 func_ov002_0210623c();
    void func_ov002_02106240();
    void func_ov002_021063cc();
    s32 func_ov002_02106558();
    void func_ov002_0210655c();
    void func_ov002_02106564();
    void func_ov002_02106748(Unk020519ccB *b);
    void func_ov002_021067f8(Unk020519ccB *b);
    s32 func_ov002_02106d04(s32 b);
    void func_ov002_02108e14(s32 b);
    void func_ov002_02108e3c(u32 b);
    s32 func_ov002_020fc3a8();
    void func_ov002_020fc814();

    /* 000 */ ModeField *mModeField;
    /* 004 */ s32 mState;
    /* 008 */ s32 mUnk_08;
    /* 00c */ u8 mPlayerIndex;
    /* 00d */ u8 mDisabledFlags;
    /* 00e */ u8 mUnk_0e;
    /* 00f */ u8 mUnk_0f;
    /* 010 */ u8 mUnk_10;
    /* 011 */ u8 mUnk_11;
    /* 012 */ u8 mUnk_12;
    /* 013 */ u8 mUnk_13;
    /* 014 */ u8 mUnk_14;
    /* 015 */ u8 mUnk_15;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_18;
    union {
        /* 01c */ Map *mUnk_1c;
        /* 01c */ MapSnatch *mUnk_1cC;
    };
    union {
        /* 020 */ s32 mUnk_20;
        /* 020 */ UnkStruct_02053f40 *mUnk_20B;
        /* 020 */ UnkStruct_02053f40 *mUnk_20C;
    };
    /* 024 */ HSN::FgmHandle mUnk_24[4];
    /* 064 */ s32 mUnk_64;
    /* 068 */ s32 mUnk_68;
    /* 06c */ char mUnk_6c[0x10];
    /* 07c */ u8 mUnk_7c;
    /* 07d */ u8 mUnk_7d;
    /* 07e */ u8 mUnk_7e;
    /* 07f */ u8 mUnk_7f;
    /* 080 */ BgAnimCommand *mUnk_80;
    /* 084 */ s16 mUnk_84;
    /* 086 */ s16 mUnk_86;
    union {
        /* 088 */ s32 mUnk_88;
        /* 088 */ CharacterHandle mUnk_88B;
    };
    union {
        struct {
            /* 090 */ s32 mUnk_90;
            /* 094 */ s32 mUnk_94;
            /* 098 */ s32 mUnk_98;
        };
        /* 090 */ Vec3 mUnk_90B;
    };
    union {
        /* 09c */ Unk0210b9d8C *mUnk_9c;
        /* 09c */ s32 mUnk_9cB;
    };
    /* 0a0 */ s8 mUnk_a0;
    /* 0a1 */ u8 mUnk_a1;
    /* 0a2 */ s16 mUnk_a2;
    union {
        /* 0a4 */ s32 mUnk_a4;
        /* 0a4 */ Unk02003260A *mUnk_a4B;
    };
    /* 0a8 */ u8 mUnk_a8;
    /* 0a9 */ u8 mUnk_a9;
    /* 0aa */ u8 mUnk_aa;
    /* 0ab */ u8 mUnk_ab;
    /* 0ac */ s32 mUnk_ac;
    union {
        /* 0b0 */ s32 mUnk_b0;
        /* 0b0 */ CharacterHandle mUnk_b0B;
    };
    union {
        /* 0b8 */ s32 mUnk_b8;
        /* 0b8 */ CharacterHandle mUnk_b8B;
    };
    /* 0c0 */ s32 mUnk_c0;
    /* 0c4 */ Unk020fb90cL mUnk_c4[0x18];
    /* 184 */ u8 mUnk_184;
    /* 185 */ u8 pad_185[0x3];
    /* 188 */ s32 mUnk_188;
    /* 18c */ s32 mUnk_18c;
    /* 190 */ s32 mUnk_190;
    /* 194 */ s32 mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19c */ QueuedScript mQueuedScripts[4];
    /* 1cc */ u8 mUnk_1cc;
    /* 1cd */ u8 pad_1cd[0x3];
    /* 1d0 */ s32 mUnk_1d0;
    /* 1d4 */ u8 mUnk_1d4;
    /* 1d5 */ u8 pad_1d5[0x3];
    union {
        /* 1d8 */ Map *mUnk_1d8;
        /* 1d8 */ UnkStruct_0204774c *mUnk_1d8B;
    };
    /* 1dc */ u8 pad_1dc[0xc];
    /* 1e8 */ EncountWipe *mEncountWipe;
    /* 1ec */ CaptureRequest mUnk_1ec;
    union {
        /* 2bc */ u8 mUnk_2bc;
        /* 2bc */ s32 mUnk_2bcB;
    };
    /* 2c0 */ u16 mUnk_2c0;
    /* 2c2 */ u16 mUnk_2c2;
    /* 2c4 */ u16 mUnk_2c4;
    /* 2c6 */ u16 mUnk_2c6;
    /* 2c8 */ u16 mUnk_2c8;
    /* 2ca */ u8 pad_2ca[0x2];
    /* 2cc */ Unk020fb90cE mUnk_2cc[8];
    /* 34c */ s16 mUnk_34c;
    /* 34e */ u16 mUnk_34e;
    /* 350 */ s32 mUnk_350[8];
    /* 370 */ Unk020fb90cK mUnk_370[32];
    /* 3f0 */ u8 mUnk_3f0;
    /* 3f1 */ u8 pad_3f1[0x3];
    /* 3f4 */ Unk020fb90cC mUnk_3f4;
    /* 414 */ u8 mUnk_414;
    /* 415 */ u8 mUnk_415;
    /* 416 */ u8 mUnk_416;
    /* 417 */ u8 mUnk_417;
    /* 418 */ s32 mUnk_418;
    /* 41c */ s32 mUnk_41c;
    /* 420 */ u32 mUnk_420;
    /* 424 */ s32 mUnk_424;
    /* 428 */ Trial *mUnk_428;
    /* 42c */ s32 mUnk_42c;
    /* 430 */ s32 mUnk_430;
    /* 434 */ Unk020fb90cF mUnk_434;
    /* 43c */ Unk020fb90cF mUnk_43c;
    /* 444 */ Unk020fb90cF mUnk_444;
    /* 44c */ Unk020fb90cF mUnk_44c;
    /* 454 */ Unk020fb90cF mUnk_454;
    /* 45c */ u8 pad_45c[0xc];
    /* 468 */ MapFgmHandle mUnk_468;
    /* 488 */ u16 mUnk_488;
    /* 48a */ u16 mUnk_48a;
    /* 48c */ Unk020fb90cB mUnk_48c[6];
    /* 4d4 */ s32 mUnk_4d4;
    /* 4d8 */ Yakumono *mUnk_4d8;
    /* 4dc */ u8 mUnk_4dc;
    /* 4dd */ u8 mUnk_4dd;
    /* 4de */ u8 mUnk_4de;
    /* 4df */ u8 mUnk_4df;
    /* 4e0 */ s32 mUnk_4e0;
    /* 4e4 */ s32 mUnk_4e4;
    /* 4e8 */ s32 mUnk_4e8;
    /* 4ec */ s32 mUnk_4ec;
    /* 4f0 */ s32 mUnk_4f0;
    /* 4f4 */ CharacterJump mJumps[2];
    /* 574 */ Vec3 mUnk_574;
    /* 580 */ s32 mUnk_580;
    /* 584 */ s32 mUnk_584;
    /* 588 */ s32 mUnk_588;
    /* 58c */ Unk020fb90cF mUnk_58c[8];
    /* 5cc */ s16 mUnk_5cc[8];
    /* 5dc */ Map *mUnk_5dc;
    /* 5e0 */ u8 mUnk_5e0;
    /* 5e1 */ u8 pad_5e1;
    /* 5e2 */ s16 mUnk_5e2;
    /* 5e4 */ s32 mUnk_5e4;
    union {
        /* 5e8 */ void *mUnk_5e8;
        /* 5e8 */ GameData *mUnk_5e8B;
    };
    /* 5ec */ s32 mUnk_5ec;
    /* 5f0 */ u8 mUnk_5f0;
    /* 5f1 */ u8 mUnk_5f1;
    /* 5f2 */ u8 mUnk_5f2;
    /* 5f3 */ u8 pad_5f3;
    /* 5f4 */ s16 mUnk_5f4;
    /* 5f6 */ u8 pad_5f6[0x2];
    union {
        /* 5f8 */ s32 mUnk_5f8;
        /* 5f8 */ CharacterHandle mUnk_5f8B;
    };
    /* 600 */ HSN::FgmHandle *mUnk_600;
    /* 604 */ s32 mCompeTimer;
    /* 608 */ s32 mUnk_608;
    /* 60c */ u8 mUnk_60c;
    /* 60d */ u8 mUnk_60d;
    /* 60e */ u8 mUnk_60e;
    /* 60f */ u8 pad_60f;
    /* 610 */ s32 mCompeScore;
    /* 614 */ s32 mUnk_614;
    /* 618 */ u8 mUnk_618;
    /* 619 */ u8 mUnk_619;
    /* 61a */ u8 mUnk_61a;
    /* 61b */ u8 mUnk_61b;
    /* 61c */ u8 mUnk_61c;
    /* 61d */ u8 pad_61d;
    /* 61e */ u16 mUnk_61e;
    /* 620 */ Unk020af558A *mUnk_620;
    /* 624 */ s32 mUnk_624;
    /* 628 */ u16 mUnk_628;
    /* 62a */ u16 mUnk_62a;
    /* 62c */ s32 mUnk_62c;
    /* 630 */ Item *mUnk_630;
    /* 634 */ s32 mUnk_634;
    /* 638 */ s32 mUnk_638;
    /* 63c */ s32 mUnk_63c;
    /* 640 */ s16 mUnk_640;
    /* 642 */ u8 mUnk_642;
    /* 643 */ u8 pad_643;
    /* 644 */ s32 mUnk_644;
    /* 648 */ u32 mUnk_648;
    /* 64c */ s32 mUnk_64c;
    /* 650 */ GameData *mUnk_650;
    union {
        /* 654 */ SaveData *mUnk_654;
        /* 654 */ SaveDataView *mUnk_654B;
    };
    /* 658 */ u8 pad_658[0x4];
};

void func_ov002_020ff76c(s32 a);
Vec3 RoundDownVec(Vec3 *a);

#include "main/code_02090d04.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

Vec3 func_ov002_020fd94c(Map *a, Vec3 *b, Vec3 *c);
void func_ov002_020fdb80(Yakumono *yakumono, Character *b);
s32 func_ov002_020fdb88(Yakumono *yakumono);
void func_ov002_020fdb90(Yakumono *yakumono, Character *b);
void func_ov002_020fdc80(void *a, Unk02003260A *b, Unk02003260A *c);
void func_ov002_020fdcb4(void *a, Unk02003260A *b, Unk02003260A *c);

class Unk020fdeb4B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual s32 vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual s32 vfunc_21(s32 a);
    virtual void vfunc_22();
    virtual s32 vfunc_23();
    virtual s32 vfunc_24();
    virtual s32 vfunc_25();
    virtual void vfunc_26(s32 a);
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual s32 vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual s32 vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual s32 vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual s32 vfunc_80(Vec3 **a);
};

void func_ov002_020ff76c(s32 a);

#include "main/code_0201a654.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_020148d4.h"
#include "main/code_020b20b0.h"

struct Unk020ff9c8K {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020ffd24A {
    /* 00 */ s32 mUnk_00[3];
};

class Unk0210b9d8C;

s32 func_ov002_021001a4(Unk020fb90c *a);
s32 GetPokemonCountOverLimit(s32 playerIndex);
void func_ov002_021088dc(s32 playerIndex);
void RunPlayerToOffsetZ(s32 playerIndex, Vec3 *pos);
void RunPlayerToOffsetX(s32 playerIndex, Vec3 *pos);
void WalkPlayerForward(s32 playerIndex);

class MapMgr;
struct Party;
struct PlayerRecord;
struct PlayStats;
class Unk020519ccF;
class Unk020519ccG;
class Unk020519ccH;
class Unk020519ccK;
struct InfoHpGauge;
struct Unk020f18b4;
struct MenuMgr;
struct StreamSound;
struct TrialData;
struct InputMgr;
class UnkStruct_020f18c8;

StreamSound *func_ov002_02105fa8();
UnkStruct_020f18c8 *func_ov002_02105fb4();
void func_ov002_02105ff8(Unk02003260A *a, s32 b);
void func_ov002_02106038(Map *a, u8 b);
MenuMgr *GetMenuMgr();
MapMgr *GetMapMgr();
Unk020f18b4 *func_ov002_02106114();
MissionState *func_ov002_02106120();
PlayStats *GetPlayStats();
TrialData *func_ov002_02106158();
void func_ov002_021061d0(Unk02003260A *a, u8 b);
Party *GetPartyAt(Party *parties, s32 b);
Party *GetParties(GameData *gameData);
u16 func_ov002_021061f4(GameData *gameData, s32 b);
InputMgr *GetInputMgr();
PlayerRecord *GetPlayerRecord(GameData *gameData, s32 b);
GameData *GetGameData();
void func_ov002_021065e0(Unk020fb90c *a, Unk020519ccB *b);

BOOL IsTouchPathBlocked(s32 playerIndex, Unk020346f0D *touchPos, Unk02003260A *character);
s32 func_ov002_0210a7d4(UnkStruct_02007bc4 *character);

#include "main/code_02003260.h"
#include "main/code_02014158.h"
#include "main/code_02095958.h"
#include "main/code_02046ed8.h"
#include "main/code_02063c04.h"
#include "main/code_02096af4.h"
#include "main/code_020147d4.h"
#include "main/code_02098a3c.h"
#include "main/code_02097f4c.h"
#include "main/code_020697bc.h"
#include "main/code_02064648.h"

struct MissionState;
struct Unk020fb90cC;
struct MapRecord;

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
void ModeFieldVBlank();

class ModeFieldInit : public Mode {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ModeFieldInit();
    virtual ~ModeFieldInit() {}
};

struct Unk0210b9d8F : public EffectCsvTables {
    Unk0210b9d8F() {
        LoadEffectCsvTables(this);
    }
    ~Unk0210b9d8F() {
        ReleaseEffectCsvTables(this);
    }
};

struct Unk0210b9d8I : public CharacterHandle {
    Unk0210b9d8I() {
        mCharacter = 0;
    }
};

struct Unk0210b9d8G : public PlayerData {
    Unk0210b9d8G() {
        LoadPlayerData(this);
    }
    ~Unk0210b9d8G() {
        func_020147b4((Unk020147b4A *) this);
    }
};

struct Unk0210b9d8H : public MapObjectRecordView {
    Unk0210b9d8H() {
        InitMapObjectRecords((u8 *) this);
    }
    ~Unk0210b9d8H() {
        ReleaseMapObjectRecords((u8 *) this);
    }
};

class ModeField : public ModeFieldInit, public TPTargetMgr {
public:
    class TPTargetHpgauge : public TPTarget {
    public:
        TPTargetHpgauge();
        virtual ~TPTargetHpgauge();
        virtual s32 func_v4(s32 a, s32 b);
        virtual s32 TryTouch(s32 a, s32 b);
    };

    ModeField();
    virtual ~ModeField();
    virtual s32 SetPlayerDragVisible(s32 b, u8 c);
    virtual s32 SetPlayerPriorityLimit(s32 b, s32 c);
    virtual void func_v2(s32 b, s32 c);
    virtual void FinishMission();
    virtual void FinishMissionAndChangeMap(s32 b, u8 c);
    virtual void FinishAndStartMission(s32 b, s32 c);
    virtual void FinishDeliveryMission();
    virtual void FreezeMap();
    virtual void FreezeMapUpdate();
    virtual void UnfreezeMap();
    virtual void RequestExit();
    virtual s32 RequestMemberAsk(s32 a, u32 b, s32 c);
    virtual s32 StartSoloAction(s32 a, s32 b);
    virtual s32 RequestMapChangeByEntry(s32 a, s32 b, s32 c);
    virtual s32 RequestMapChangeByName(s32 a, s32 b, const char *c, s32 d);
    virtual s32 RequestMapChangeWithCharacter(s32 a, s32 b, Pokemon *c, u8 d, u8 e);
    virtual s32 RequestIndexedMapChange(s32 a, s32 b, u8 c, u8 d);
    virtual s32 RequestMapChangeWithArrival(s32 a, s32 b, const char *c, s32 d);
    virtual s32 RequestIndexedMapChangeNoScript(s32 a, s32 b, u8 c);
    virtual s32 RequestCompe(s32 a, s32 b);
    virtual s32 CancelCompe(s32 a);
    virtual s32 IsCompeRunning(s32 a);
    virtual s32 GetCompeScore(s32 a);
    virtual s32 GetCompeTimer(s32 a);
    virtual s32 IsKeepingBestResults(s32 a);
    virtual s32 GetTrialScore(s32 a);
    virtual void AddTrialScore(s32 a, s32 b);
    virtual s32 func_v27(s32 a);
    virtual s32 GetPlayerTrialTime(s32 a);
    virtual void NopModeBase(s32 a, s32 b);
    virtual s32 StartTalk(s32 a, s32 b, Unk02003260A *c);
    virtual s32 AddMessagePair(s32 a, Pokemon *b, Pokemon *c);
    virtual s32 SetHelpMessage(s32 a, s32 b, Pokemon *c, Pokemon *d, Pokemon *e);
    virtual s32 SetHelpDoneScript(s32 a, s32 b);
    virtual s32 RequestMenuOpen(s32 a, s32 b);
    virtual s32 func_v35(s32 a);
    virtual void SetMenuBlocked(s32 a, u8 b);
    virtual s32 RequestReload(s32 a);
    virtual s32 ShowCharacterInMenu(s32 a, Pokemon *b);
    virtual s32 OpenPlayerCaptureMenu(s32 a);
    virtual s32 OpenPlayerNoteTapMenu(s32 a);
    virtual s32 CloseLocalMenu(s32 a);
    virtual s32 SetupCaptureMenuButtons(s32 a);
    virtual s32 SetMenuItem19Enabled(s32 a, s32 b);
    virtual s32 SetMenuItem18Enabled(s32 a, s32 b);
    virtual s32 SetCaptureMenuLocked(s32 a, s32 b);
    virtual s32 SetEnabledFlag1(s32 a);
    virtual s32 SetEnabledFlag2(s32 a);
    virtual s32 SetEnabledFlag4(s32 a);
    virtual s32 SetFreezeFlag4(s32 a);
    virtual CaptureRequest MakeCaptureRequest(Vec3 *a, Pokemon *b);
    virtual s32 TryRequestCaptureAt(s32 b, Vec3 *c, Unk0210b404B *d);
    virtual s32 ForceCaptureAt(s32 b, Vec3 *c, Unk0210b404B *d);
    virtual s32 RequestCapture(CaptureRequest *b);
    virtual s32 *GetCaptureResult(s32 a);
    virtual s32 RequestTrial(Unk020fb90cC *b);
    virtual u8 *GetTrialResult(s32 a);
    virtual u8 *GetCompeResult(s32 a);
    virtual void RequestTelop(s32 a, s32 b);
    virtual s32 IsTelopDone(s32 a);
    virtual void RequestMissionClearTelop(s32 a, s32 b);
    virtual void RequestItem(s32 a, s32 b);
    virtual void RequestEffects(s32 a, u8 b);
    virtual s32 IsIdle(s32 a);
    virtual u8 IsCaptureRequested(s32 a);
    virtual u8 IsTrialRequested(s32 a);
    virtual s32 IsDraggingOrHelping();
    virtual void RequestHelpDone(s32 a);
    virtual void SetCaptureEndScript(s32 a, s32 b, u8 c);
    virtual s32 GetCaptureEndScript(s32 a);
    virtual void SetIdleScript(s32 a, s32 b, s32 c, u8 d);
    virtual s32 GetIdleScript(s32 a);
    virtual void SetDelayedScript(s32 a, s32 b, s32 c);
    virtual s32 GetDelayedScript(s32 a);
    virtual void SetMenuCloseScript(s32 a, s32 b);
    virtual void SetCaptureBlockScript(s32 a, s32 b);
    virtual s32 func_v76(s32 a, Pokemon *b);
    virtual s32 func_v77(s32 a, Pokemon *b, s32 c);
    virtual s32 func_v78(s32 a, Pokemon *b);
    virtual s32 func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void RequestCaptureEnd(s32 a);
    virtual void SetOverrideSoundSeq(s32 a, s32 b);
    virtual void SetBaseSoundSeq(s32 a, s32 b);
    virtual void StartSoundSeqById(s32 a, s32 b);
    virtual void StopCurrentSoundSeq(s32 a);
    virtual s32 GetSoundSeqId();
    virtual s32 GetBaseSoundSeqId();
    virtual s32 RequestRemoveMember(s32 a, u32 b);
    virtual s32 GetCaptureTime(s32 a);
    virtual s32 IsCaptureTimed(s32 a);
    virtual s32 IsPointOnCaptureMenu(s32 a, s32 b);
    virtual void StartScreenTelop(s32 a, s32 b);
    virtual s32 IsScreenTelopDone();
    virtual s32 GetCamera(s32 a);
    virtual void ResetCameraToPlayer(s32 a, s32 b);
    virtual s32 RequestSave(s32 b, s32 c);
    virtual s32 IsSaveDone();
    virtual void FillSaveData(SaveData *b);
    virtual void RequestStaffroll(s32 a);
    virtual void SetMenuOpenMode(s32 a);
    virtual void SetTouchDragDisabled(u8 a);
    virtual void SetMessagesDisabled(u8 a);
    virtual void SetMessageCharacter(Unk02003260A *a);
    virtual void SetHpGaugeEnabled(u8 a);
    virtual void SetHpGaugeShowNowRequested(u8 a);
    virtual void func_v106(u8 a);
    virtual u8 func_v107();
    virtual void AddHealAmount(s32 a, s32 b, u8 c);
    virtual BOOL IsHealDone(s32 a);
    virtual void SetRestartScript(s32 a);
    virtual void StartScriptThread(s32 b, s32 c, Unk02003260A *d);
    virtual void func_v112(s32 b, s32 c, Unk02003260A *d, u8 e);
    virtual s32 RequestMenu(s32 b, s32 c, s32 d, s32 e);
    virtual s32 func_v114(s32 b);
    virtual void RequestRecall(s32 b);
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    virtual void StartDrag(s32 a);
    virtual void vfunc_3(s32 a, u8 b);
    virtual void StopDrag(s32 a);
    virtual void FinishDrag(s32 a);
    virtual void SetDragLocked(s32 a, u8 b);
    virtual void SetDragStartPoint(s32 a, Vec3 *b);
    virtual void SetDragEndPoint(s32 a, Vec3 *b);
    virtual void DrawDrag(s32 a);
    virtual void vfunc_10(s32 a);
    virtual void SetDragHidden(s32 a, u8 b);
    virtual s32 OnTouchPressed(s32 b, Unk020346f0D *c0, TPTarget *d0);
    virtual s32 OnTouchReleased(s32 b, TPTarget *c0);
    virtual s32 OnTouchDown(s32 b, TPTarget *c0);
    void UpdateHpGaugeSlide();
    void SetHpGaugeShowRequested(u8 b);
    void func_ov002_02106e98(u8 b);
    void SetHpGaugeHideRequested(u8 b);
    void ClearHpGaugeHidden();
    s32 func_ov002_02106fb8(u8 b);
    s32 IsPlayerMenuOpen(u8 b);
    void ClosePlayerMenu(u8 b);
    void OpenPlayerMenu(u8 b, s32 c);
    s32 OpenMenuMiniMap(s32 b, Map *c);
    s32 func_ov002_0210731c(s32 b);
    BOOL SetFreezeFlag16(s32 b);
    BOOL SetFreezeFlag2(s32 b);
    BOOL SetFreezeFlag1(s32 b);
    BOOL SetFreezeFlag8(s32 b, s32 c);
    void ClearFreezeFlags();
    s32 PlacePartyOnMap(s32 b, MapRecord *c, Map *d, s32 e, s32 f);
    void RequestPlayerMapLoads();
    void ReleasePlayerMaps();
    void ReleasePlayers();
    void ApplyPlayerSaveData(SaveData *b);
    void CreatePlayers();
    void ResetPlayerValues(s32 b);
    void func_ov002_0210b854(s32 b, s32 c);
    s32 IsMenuRequestDone();
    void UpdateMenuRequest();
    s32 StartTouchState9(s32 b, Unk02108820B *c);
    s32 UpdateTouchState71(s32 b, Unk02108820B *c);
    s32 StopTouchState71(s32 b, Unk02108820B *c);
    s32 StartTouchState71(s32 b, Unk02108820B *c);
    s32 StopTouchState16(s32 b, Unk02108820B *c);
    s32 UpdateTouchState16(s32 b, Unk02108820B *c);
    s32 StartTouchState16(s32 b, Unk02108820B *c);
    s32 func_ov002_021094b8(s32 b, Unk02108820B *c);
    s32 func_ov002_021094d4(s32 b, Unk02108820B *c);
    s32 func_ov002_0210955c(s32 b, Unk02108820B *c);
    s32 StopTouchState1(s32 b, Unk02108820B *c);
    s32 UpdateTouchState1(s32 b, Unk02108820B *c);
    s32 StartTouchState1(s32 b, Unk020346f0D *c, Unk02108820B *d);

    /* 00c8 */ DataFileCache mDataFileCache;
    /* 00d0 */ MissionState *mUnk_00d0;
    /* 00d4 */ Unk0210b9d8G mPlayerData;
    /* 00e4 */ Unk0210b9d8H mMapObjectRecords;
    /* 00f4 */ u8 pad_00f4[0x7f0];
    /* 08e4 */ Unk0210b9d8F mEffectCsvTables;
    /* 0910 */ MapMgr mMapMgr;
    /* 7ce0 */ MsgWindowMgr mMsgWindowMgr;
    /* b2c4 */ ModeMessageArgs mMessageArgs;
    /* b2f0 */ MessageTextMgr mMessages;
    /* b320 */ Unk020f4754B mWindowMgr;
    /* b38c */ Telop mTelop;
    /* b974 */ s32 mUnk_b974;
    /* b978 */ s32 mUnk_b978;
    /* b97c */ s32 mUnk_b97c;
    /* b980 */ s32 mUnk_b980;
    /* b984 */ s32 mUnk_b984;
    /* b988 */ s32 mUnk_b988;
    /* b98c */ u8 mUnk_b98c;
    /* b98d */ u8 mUnk_b98d;
    /* b98e */ u8 mUnk_b98e;
    /* b98f */ u8 mExitRequested;
    /* b990 */ Unk0210b9d8I mMessageCharacter;
    /* b998 */ u8 mMessagesDisabled;
    /* b999 */ u8 mTouchDragDisabled;
    /* b99a */ u8 mUnk_b99a;
    /* b99b */ u8 mHpGaugeHidden;
    /* b99c */ u8 mHpGaugeHideRequested;
    /* b99d */ u8 mUnk_b99d;
    /* b99e */ u8 mHpGaugeShowRequested;
    /* b99f */ u8 mHpGaugeEnabled;
    /* b9a0 */ u8 mHpGaugeShowNowRequested;
    /* b9a1 */ u8 pad_b9a1[0x1];
    /* b9a2 */ u16 mHpGaugeShowTimer;
    /* b9a4 */ u16 mHpGaugeDeleteTimer;
    /* b9a6 */ u8 mFreezeFlags;
    /* b9a7 */ u8 mSaveStep;
    /* b9a8 */ HeapBlock **mPaletteBlock;
    /* b9ac */ void *mSaveBuffer;
    /* b9b0 */ SaveData *mSaveData;
    /* b9b4 */ s32 mLoadResult;
    /* b9b8 */ TouchLine mTouchLines[1];
    /* bf90 */ s32 mState;
    /* bf94 */ u16 mMenuRequestTimer;
    /* bf96 */ u8 pad_bf96[0x2];
    /* bf98 */ s32 mMenuRequest;
    /* bf9c */ union {
        s32 mUnk_bf9c;
        u16 mUnk_bf9cB[2];
    };
    /* bfa0 */ union {
        s32 mUnk_bfa0;
        u8 mUnk_bfa0B;
    };
    /* bfa4 */ Unk020fb90c *mPlayers[1];
    /* bfa8 */ MenuMgr *mMenuMgr;
    /* bfac */ TPTargetHpgauge mTPTargetHpgauge;
};
