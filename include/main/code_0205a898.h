#pragma once

#include "types.h"
#include "main/code_020519cc.h"
#include "main/code_0201c184.h"
#include "main/code_02002970.h"

class Unk02040018E;
struct Unk0205d34cA;
class MapSpecialFgmPoint;

struct Unk0205e2d0A {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ Unk0201c184 mUnk_18;
    /* 24 */ Unk0201c184 mUnk_24;
};

struct Unk0205dbd4E {
    Unk0205dbd4E();
    ~Unk0205dbd4E();
    /* 00 */ s32 mUnk_00;
    /* 04 */ MapFgmHandle mUnk_04;
};

class MapSpecial {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MapSpecial();
    MapSpecial(Unk02040018E *a);
    virtual ~MapSpecial();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6(s32 a);
    virtual void func_v7(s32 a);
    virtual void func_v8(s32 a);
    virtual s32 func_v9(ZSortCamera *a, s32 b);
    virtual Vec3 func_v10(Vec3 *a);
    virtual void func_v11(Vec3 *a);
    virtual void func_v12(s32 a);
    virtual Vec3 *func_v13();
    virtual s32 func_v14();
    virtual s32 func_v15();
    virtual s32 func_v16(s32 a);
    virtual void func_v17(s32 a, s32 b);
    virtual void func_v18(s32 a);
    virtual s32 func_v19(s32 a);
    virtual s32 func_v20(s32 a);
    virtual s32 func_v21(s32 a);
    virtual Vec3 func_v22(Vec3 *a);
    virtual s32 func_v23();
    virtual s32 func_v24();
    virtual s32 func_v25();
    virtual Unk02003260A *func_v26();
    virtual void func_v27(s32 a);
    virtual void func_v28(s32 a);
    virtual void func_v29(s32 a);
    virtual void func_v30(s32 a);
    virtual void func_v31(s32 a);
    virtual void func_v32(s32 a);
    void func_0205d9e0();
    void func_0205da40(s32 a, s32 b);
    void func_0205da78(s32 a);

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 pad_07[0x1];
    /* 08 */ Unk02040018E *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ MapSpecialFgmPoint *mUnk_14;
    /* 18 */ Unk0205dbd4E mUnk_18[1];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ Unk0205dbd4C mUnk_50[4];
};

MapSpecial *func_0205e488(Unk02040018E *a, Unk020519ccB *b);

class MapSpecialLaplace {
public:
    MapSpecialLaplace(Unk02040018E *a, s32 b);
    virtual ~MapSpecialLaplace();
};

struct Unk0205e2d0B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ Unk02048accO mUnk_10;
};

class MapSpecialFgmPoint {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MapSpecialFgmPoint(Unk02040018E *a, Unk0205e2d0B *b, s32 c);
    virtual ~MapSpecialFgmPoint();
    void func_0205e140();
    void func_0205e2bc(s32 a);

    /* 04 */ Unk02040018E *mUnk_04;
    /* 08 */ MapFgmHandle *mUnk_08;
    /* 0c */ Unk0205e2d0A *mUnk_0c;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
};

class MapSpecialZero1 : public MapSpecial {
public:
    MapSpecialZero1(Unk02040018E *a);
    virtual ~MapSpecialZero1();
    virtual Unk02003260A *func_v26();

    /* 80 */ Unk02003260G mUnk_80;
};

class MapSpecialDragonFire : public MapSpecial {
public:
    MapSpecialDragonFire(Unk02040018E *a, Unk0205d34cA *b, s32 c);
    virtual ~MapSpecialDragonFire();
    void func_0205d254(s32 a);
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ s32 mUnk_80;
    /* 84 */ Unk0205d34cA *mUnk_84;
    /* 88 */ Unk02003260G *mUnk_88;
    /* 8c */ Unk0205dbd4B mUnk_8c[9];
};

class MapSpecialDragonWind : public MapSpecial {
public:
    MapSpecialDragonWind(Unk02040018E *a);
    virtual ~MapSpecialDragonWind();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual Vec3 func_v10(Vec3 *a);
    void func_0205d9c4();

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
    /* 88 */ s32 mUnk_88;
};

class MapSpecialSouth : public MapSpecialZero1, public MapSpecialLaplace {
public:
    MapSpecialSouth(Unk02040018E *a);
    virtual ~MapSpecialSouth();
};

class Unk02040018E;
struct Unk02059db8;
struct Unk02059db8B;
struct Unk02059db8D;
struct Unk02059db8E;
struct Unk02059db8H;
struct Unk0205ed84;
struct Unk020f4738;
class UnkStruct_020346f0;

extern s32 data_020ddb08[];

Vec3 func_0205b12c(s32 a);
Unk02003260A *func_0205a898(Unk02059db8 *a, Unk02040018E *b, s32 c);
Unk02003260A *func_0205abc8(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f);
Unk02003260A *func_0205ac88(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g);
Unk02003260A *func_0205ad54(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g, s32 h);
Unk02003260A *func_0205ae30(Unk02059db8 *a, s32 b, s32 c, s32 d, s32 e, Unk02040018E *f, s32 g, s32 h, s32 i);
Unk02003260A *func_0205af0c(Unk02059db8 *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, Unk02059db8E *g);
Unk02003260A *func_0205afc8(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Unk02040018E *d, s32 e);
void func_0205b10c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Map *d, s32 e);
void *func_0205b154(void *a);
Unk02059db8 *func_0205b184(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8B *c, Map *d, s32 e);
Unk02059db8 *func_0205b38c(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8H *c, Map *d, s32 e);
Unk02059db8 *func_0205b3ec(Unk02059db8 *a, Unk02059db8E *b, Unk02059db8D *c, Map *d, s32 e);
void func_0205b5cc(Unk02059db8 *a, Unk02059db8E *b, Map *c, s32 d);
void func_0205b5e4(Unk02059db8 *a);
s32 func_0205b5fc(Unk02059db8 *a, Map *b, s32 c, s32 d);
s32 func_0205b654(s32 a);
s32 func_0205b688(s32 a);

class MapSpecialEnemybaseSensor : public MapSpecial {
public:
    MapSpecialEnemybaseSensor(Unk02040018E *a);
    virtual ~MapSpecialEnemybaseSensor();
    void func_0205c70c(s32 a, s32 b);
    UnkStruct_020346f0 *func_0205c7c8(UnkStruct_020346f0 *a, s32 b);
    s32 func_0205b6d4();
    s32 func_0205b6e4();
    s32 func_0205b6f4();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ s32 mUnk_80;
    /* 84 */ u8 mUnk_84;
    /* 85 */ u8 pad_85[0x3];
    /* 88 */ Unk0205dbd4B mUnk_88[4];
};

class MapSpecialHarbor : public MapSpecial, public MapSpecialLaplace {
public:
    MapSpecialHarbor(Unk02040018E *a);
    virtual ~MapSpecialHarbor();
    virtual void func_v4();
};

class MapSpecialScroll : public MapSpecial {
public:
    MapSpecialScroll(Unk02040018E *a, s32 b, s32 c);
    virtual ~MapSpecialScroll();
    void func_0205ba44();
    void func_0205bafc(s32 a);
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual s32 func_v9(ZSortCamera *a, s32 b);
    virtual void func_v27(s32 a);
    virtual void func_v28(s32 a);

    /* 80 */ u8 mUnk_80;
    /* 81 */ u8 pad_81[0x3];
    /* 84 */ s32 mUnk_84;
    /* 88 */ s32 mUnk_88;
    /* 8c */ s32 mUnk_8c;
    /* 90 */ s32 mUnk_90;
    /* 94 */ s32 mUnk_94;
    /* 98 */ Unk0205ed84 *mUnk_98;
};

class MapSpecialSubmarine : public MapSpecialScroll {
public:
    MapSpecialSubmarine(Unk02040018E *a, s32 b, s32 c, u8 d);
    virtual ~MapSpecialSubmarine();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 9c */ u8 mUnk_9c;
    /* 9d */ u8 pad_9d[0x3];
    /* a0 */ s32 mUnk_a0;
    /* a4 */ s32 mUnk_a4;
};

extern Unk020f4738 *data_020f4738;

class Unk02040018E;
class UnkStruct_020346f0;

struct Unk0205b6a0A {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 pad_03;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
};

struct Unk0205c1fcB {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 pad_0d[0x3];
};

struct Unk0205c1fcC {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
};

struct Unk0205ceb0A {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

struct Unk0205d34cC {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
};

extern Vec3 data_020ddb40;
extern Unk0205c1fcB data_020ddb4c[];
extern Unk0205c1fcC data_020ddb54[];
extern Unk0205b6a0A data_020ddb5c[];
extern Unk0205d34cC data_020ddb98[];
extern Unk0205ceb0A data_020ddb28[];
extern Unk0205ceb0A data_020ddb30[];
extern Unk0205ceb0A data_020ddb38[];

UnkStruct_020346f0 *func_0205bea8(Unk02040018E *a, Vec3 *b);
UnkStruct_020346f0 *func_0205bfa4(Unk02040018E *a, Vec3 *b);

struct Unk0205d0d4A {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

s32 func_0205d0d4(Vec3 *a, Unk0205d0d4A *b, s32 c, Vec3 *d);

struct Unk0205c1fcA {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

class MapSpecialSeaTide : public MapSpecial {
public:
    MapSpecialSeaTide(Unk02040018E *a);
    virtual ~MapSpecialSeaTide();
    s32 func_0205c3f4(Vec3 *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual Vec3 func_v22(Vec3 *a);
    virtual s32 func_v23();
    virtual s32 func_v24();
    virtual s32 func_v25();

    /* 80 */ Unk0205c1fcA *mUnk_80;
    /* 84 */ s32 mUnk_84;
    /* 88 */ s32 mUnk_88;
};

class MapSpecialForest2 : public MapSpecial {
public:
    MapSpecialForest2(Unk02040018E *a);
    virtual ~MapSpecialForest2();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v31(s32 a);
    virtual void func_v32(s32 a);

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
};

class MapSpecialMountain : public MapSpecial {
public:
    MapSpecialMountain(Unk02040018E *a);
    virtual ~MapSpecialMountain();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v29(s32 a);
    virtual void func_v30(s32 a);

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
};

class MapSpecialForestSunlight : public MapSpecial {
public:
    MapSpecialForestSunlight(Unk02040018E *a);
    virtual ~MapSpecialForestSunlight();
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ Unk0205d0d4A *mUnk_80;
    /* 84 */ s32 mUnk_84;
};
