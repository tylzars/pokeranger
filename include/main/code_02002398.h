#pragma once

#include "types.h"
#include "main/code_02006fb8.h"
#include "main/code_02005c60.h"
#include "main/code_02007048.h"
#include "main/code_020075cc.h"
#include "main/code_0200568c.h"
#include "main/code_020585a8.h"

struct Unk020065d0A;
struct Unk02003260A;
struct Unk02002e6cA;
struct Unk0209b244B;
class Unk02040018E;
struct UnkStruct_02003b30;

struct Unk02002528 {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s32 mUnk_28;
};

void func_020026c0(UnkStruct_02003b30 *a, s32 b);
void func_0200267c(UnkStruct_02003b30 *a);
void func_020025a0(UnkStruct_02003b30 *a);
s32 func_0200253c();
s32 func_02002538();
void func_02002534();
s32 func_02002530();
s32 func_0200252c(Unk02002528 *a);
void func_02002528(Unk02002528 *a, s32 b);

class UnkStruct_020e421c {
public:
    UnkStruct_020e421c(Unk02040018E *a) {
        mUnk_00 = a;
    }

    /* 00 */ Unk02040018E *mUnk_00;
};

class UnkStruct_020e423c {
public:
    UnkStruct_020e423c() {
        mUnk_00 = 0;
        mUnk_44 = 0;
        mUnk_04 = 0x1000;
        mUnk_08 = func_02058668((s32) this, 0x1000);
        mUnk_0c = 6;
        mUnk_10 = 0;
        mUnk_14 = 0;
        mUnk_15 = 0;
        mUnk_3c = 0;
        mUnk_40 = 0;
    }

    /* 00 */ u8 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 pad_16[0x26];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
};

class UnkStruct_0200568c : public UnkStruct_02005d5c,
                           public Unk02007048,
                           public UnkStruct_02064f60,
                           public UnkStruct_020e421c,
                           public UnkStruct_020e423c,
                           public UnkStruct_02005c68 {
public:
    static void operator delete(void *a) {}
    UnkStruct_0200568c(Unk02040018E *b);
    virtual ~UnkStruct_0200568c();
    virtual s32 func_02002290();
    virtual s32 func_02002294();
    virtual s32 func_020022a4();
    virtual void func_020022ac();
    virtual void func_020022bc();
    virtual s32 func_020022cc();
    virtual void func_020022d0();
    virtual s32 func_020022e0();
    virtual s32 func_020022e4(s32 a, s32 b, s32 c);
    virtual s32 func_020022ec();
    virtual s32 func_020022f0(s32 a, s32 b);
    virtual s32 func_020022f4();
    virtual void func_020022f8(s32 a);
    virtual s32 func_020022fc(s32 a);
    virtual s32 func_02003e88(s32 a);
    virtual s32 func_02002300(s32 a);
    virtual s32 func_02002304();
    virtual s32 func_02002308();
    virtual s32 func_0200230c(s32 a, s32 b);
    virtual s32 func_02002310();
    virtual s32 func_02002314();
    virtual s32 func_02002318();
    virtual s32 func_0200231c();
    virtual s32 func_02002320();
    virtual s32 func_02002324();
    virtual s32 func_02002328(s32 a, s32 b, s32 c);
    virtual s32 func_0200232c(s32 a, s32 b, s32 c);
    virtual s32 func_02002330();
    virtual s32 func_02002334();
    virtual s32 func_02002338(s32 a, s32 b);
    virtual s32 func_0200233c();
    virtual s32 func_02002340(s32 a);
    virtual s32 func_02002344();
    virtual s32 func_02002348();
    virtual s32 func_0200234c();
    virtual s32 func_020043f4(Vec3 *a, s32 b);
    virtual void func_02002350();
    virtual Vec3 func_02002354();
    virtual Vec3 func_02002374();
    virtual s32 func_02002394(s32 a, s32 b);
    virtual Vec3 func_02002398();
    virtual void func_020023b8();
    virtual s32 func_02005668();
    virtual s32 func_020023c0();
    virtual s32 func_020023c4();
    virtual void func_020023c8(s32 a);
    virtual void func_020023f4();
    virtual s32 func_020023f8(s32 a, s32 b, s32 c);
    virtual s32 func_020023fc();
    virtual void func_02002400();
    virtual void func_02002404();
    virtual s32 func_02002408();
    virtual s32 func_02003d78();
    virtual s32 func_0200240c();
    virtual s32 func_02002410();
    virtual void func_02002414(s32 a, s32 b, s32 c);
    virtual s32 func_02002418(s32 a, s32 b, s32 c);
    virtual void func_0200241c(s32 a, s32 b);
    virtual void func_02002420(s32 a, s32 b, s32 c);
    virtual void func_02002424();
    virtual void func_02002428();
    virtual void func_0200242c();
    virtual void func_02002430();
    virtual void func_v63(s32 a, s32 b);
    virtual void func_02004718();
    virtual void func_0200465c();
    virtual void func_020045c0();
    virtual void func_020045d4();
    virtual void func_0200455c();
    virtual void func_0200426c();
    virtual void func_v70();
    virtual Vec3 func_02002434();
    virtual void func_02002474(Vec3 *a);
    virtual void func_02002458(s32 a, s32 b, s32 c);
    virtual Vec3 *func_02002544();
    virtual void func_02002494(s32 a);
    virtual s32 func_020024a0();
    virtual s32 func_02002550();
    virtual s32 *func_02002590();
    virtual s32 *func_02002584();
    virtual void func_0200259c();
    virtual void func_020024ac();
    virtual void func_020024b0();
    virtual s32 func_020024b4(s32 a);
    virtual s32 func_020024b8(s32 a, s32 b);
    virtual s32 func_020024bc();
    virtual s32 func_020024c0();
    virtual s32 func_020024c4(s32 a);
    virtual s32 func_020024c8();
    virtual s32 func_020024cc();
    virtual s32 func_020024d0(s32 a);
    virtual s32 func_020024d4();
    virtual s32 func_020024d8();
    virtual s32 func_020024dc();
    virtual void func_020024e0(s32 a);
    virtual void func_020024e4();
    virtual void func_020024e8();
    virtual s32 func_020024ec();
    virtual void func_020024f8(s32 a);
    virtual Vec3 func_02002504();
    virtual s32 func_02002524();

    /* 370 */ s32 mUnk_370;
    /* 374 */ s32 mUnk_374;
    /* 378 */ s32 mUnk_378;
    /* 37c */ Unk02003260A *mUnk_37c;
    /* 380 */ Unk02003260A *mUnk_380;
    /* 384 */ Vec3 mUnk_384;
    /* 390 */ s32 mUnk_390;
    /* 394 */ s32 mUnk_394;
    /* 398 */ s32 mUnk_398;
    /* 39c */ s32 mUnk_39c;
    /* 3a0 */ s32 mUnk_3a0;
    /* 3a4 */ s32 mUnk_3a4;
    /* 3a8 */ s32 mUnk_3a8;
    /* 3ac */ s32 mUnk_3ac;
    /* 3b0 */ s32 mUnk_3b0;
    /* 3b4 */ s32 mUnk_3b4;
    /* 3b8 */ s32 mUnk_3b8;
    /* 3bc */ s32 mUnk_3bc;
    /* 3c0 */ s32 mUnk_3c0;
    /* 3c4 */ s32 mUnk_3c4;
    /* 3c8 */ s32 mUnk_3c8;
    /* 3cc */ s32 mUnk_3cc;
    /* 3d0 */ s32 mUnk_3d0;
    /* 3d4 */ s32 mUnk_3d4;
    /* 3d8 */ s32 mUnk_3d8;
    /* 3dc */ s32 mUnk_3dc;
    /* 3e0 */ s32 mUnk_3e0;
    /* 3e4 */ s32 mUnk_3e4;
    /* 3e8 */ s32 mUnk_3e8;
    /* 3ec */ s32 mUnk_3ec;
    /* 3f0 */ u8 mUnk_3f0;
    /* 3f1 */ u8 mUnk_3f1[3];
    /* 3f4 */ u32 mUnk_3f4;
    /* 3f8 */ s32 mUnk_3f8;
    /* 3fc */ s32 mUnk_3fc;
    /* 400 */ s32 mUnk_400;
    /* 404 */ s32 mUnk_404;
    /* 408 */ s32 mUnk_408;
    /* 40c */ u16 mUnk_40c;
    /* 40e */ u16 mUnk_40e;
    /* 410 */ u16 mUnk_410;
    /* 412 */ u8 mUnk_412;
    /* 413 */ u8 pad_413;
    /* 414 */ s32 mUnk_414;
    /* 418 */ u32 mUnk_418;
    /* 41c */ u16 mUnk_41c;
    /* 41e */ u8 mUnk_41e;
    /* 41f */ u8 mUnk_41f;
    /* 420 */ Unk020075cc mUnk_420;
    /* 434 */ Unk020075cc mUnk_434;
    /* 448 */ u8 mUnk_448;
    /* 449 */ u8 mUnk_449;
    /* 44a */ u8 mUnk_44a;
    /* 44b */ u8 mUnk_44b;
    /* 44c */ s32 mUnk_44c;
    /* 450 */ s32 mUnk_450;
    /* 454 */ s32 mUnk_454;
    /* 458 */ s32 mUnk_458;
    /* 45c */ s32 mUnk_45c;
    /* 460 */ u8 mUnk_460[0x4];
    /* 464 */ Unk02002e6cA *mUnk_464;
    /* 468 */ Unk02003260A *mUnk_468;
    /* 46c */ s32 mUnk_46c;
    /* 470 */ s32 mUnk_470;
    /* 474 */ Unk0209b244B *mUnk_474;
    /* 478 */ u16 mUnk_478;
    /* 47a */ u8 pad_47a[0x2];
    /* 47c */ Unk020065d0A *mUnk_47c;
};
