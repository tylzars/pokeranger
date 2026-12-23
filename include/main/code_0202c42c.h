#pragma once

#include "types.h"
#include "main/hsn.h"
#include "main/code_02002398.h"
#include "main/code_0202cb30.h"
#include "main/code_020027b8.h"

struct Unk0203f27cB;
struct Unk02040018S;
struct PokemonDataTable;
struct Unk020f398cC;
class UnkStruct_020346f0;

PokemonDataTable *LoadPokemonDataTable(PokemonDataTable *table);
PokemonDataTable *ReleasePokemonDataTable(PokemonDataTable *table);
BOOL IsAllowedSpecies(PokemonDataTable *table, s32 species);
BOOL IsExcludedSpecies(void *table, s32 species);

typedef struct PokemonDataEntry {
    /* 00 */ Unk020f398cC *mRecord;
    /* 04 */ const void *mDataFilePath;
} PokemonDataEntry;

class Pokemon : public Character, public HSN::ObjLink<Pokemon> {
public:
    static void operator delete(void *a) {}
    Pokemon(Unk02040018S *b, Unk02040018E *c);
    virtual ~Pokemon();
    virtual void func_v2(CollCommon *a);
    virtual s32 func_02002290();
    virtual s32 func_020022a4();
    virtual s32 func_0200231c();
    virtual s32 func_0200232c(s32 a, s32 b, s32 c);
    virtual s32 func_02002340(s32 a);
    virtual void func_020023b8();
    virtual void func_02002400();
    virtual s32 func_02002410();
    virtual void func_0200455c();
    virtual Vec3 func_02002434();
    virtual void func_020024ac(HitArea *a);
    virtual s32 func_020024d0(s32 a);
    virtual void func_020024e4();
    virtual void func_020024e8(s32 a);
    virtual void func_020022ac();
    virtual s32 func_020022cc();
    virtual s32 func_020022e4();
    virtual s32 func_020022ec();
    virtual s32 func_020022f0();
    virtual s32 func_020022f4();
    virtual s32 func_02002300(s32 a);
    virtual s32 func_02002304();
    virtual s32 func_02002308();
    virtual s32 func_0200230c(s32 a, s32 b);
    virtual s32 func_02002310();
    virtual s32 func_02002314();
    virtual s32 func_02002320();
    virtual s32 func_02002330();
    virtual s32 func_02002334();
    virtual s32 func_02002338(s32 a, s32 b);
    virtual s32 func_02002344();
    virtual s32 func_02002348();
    virtual s32 func_0200234c();
    virtual void func_02002350();
    virtual void func_02002404();
    virtual s32 func_02002408();
    virtual s32 func_0200240c();
    virtual void func_02002414(s32 a, s32 b, s32 c);
    virtual s32 func_02002418(s32 a, s32 b, s32 c);
    virtual void func_0200241c(s32 a, s32 b);
    virtual void func_02002420(s32 a, s32 b, s32 c);
    virtual void func_02002424();
    virtual void func_02002428();
    virtual void func_0200242c();
    virtual void func_v63(s32 a, s32 b);
    virtual s32 func_v70(s32 a, s32 b);
    virtual void func_020024b0();
    virtual s32 func_020024b4(s32 a);
    virtual s32 func_02003e88(s32 a);
    virtual Unk02007048B **func_020023fc();
    virtual void func_02002494(s32 a);
    virtual s32 func_020024a0();
    virtual void func_0200465c();
    virtual s32 vfunc_3();
    virtual s32 vfunc_7();
    virtual void vfunc_14();

    /* 48c */ struct PokemonList *mUnk_48c;
    /* 490 */ Pokemon *mUnk_490;
    /* 494 */ Pokemon *mUnk_494;
    /* 498 */ struct SegmentChain *mUnk_498;
    /* 49c */ s32 mUnk_49c;
    /* 4a0 */ s32 mUnk_4a0;
    /* 4a4 */ u8 pad_4a4[0x4];
    /* 4a8 */ s32 mUnk_4a8;
    /* 4ac */ s16 mSpawnId;
    /* 4ae */ s16 mSpawnMapId;
    /* 4b0 */ u8 mUnk_4b0;
    /* 4b1 */ u8 pad_4b1[0x3];
    /* 4b4 */ void *mUnk_4b4;
    /* 4b8 */ struct Unk0203f27cB *mUnk_4b8;
    /* 4bc */ u8 mUnk_4bc[0x28];
    /* 4e4 */ s32 mUnk_4e4;
    /* 4e8 */ u8 pad_4e8[0x14];
    /* 4fc */ MapFgmHandle mUnk_4fc[1];
    /* 51c */ u8 pad_51c[0x37];
    /* 553 */ u8 mUnk_553;
    /* 554 */ s32 mUnk_554;
    /* 558 */ s32 mUnk_558;
    /* 55c */ s32 mUnk_55c;
    /* 560 */ s32 mUnk_560;
    /* 564 */ s32 mUnk_564;
    /* 568 */ s32 mUnk_568;
    /* 56c */ s32 mUnk_56c;
    /* 570 */ s32 mUnk_570;
    /* 574 */ u8 pad_574[0xa4];
    /* 618 */ u16 mUnk_618;
    /* 61a */ u16 mUnk_61a;
    /* 61c */ u8 pad_61c[0x6];
    /* 622 */ u8 mUnk_622;
    /* 623 */ u8 mUnk_623;
    /* 624 */ u8 mUnk_624;
    /* 625 */ u8 pad_625[0x1];
    /* 626 */ u8 mUnk_626;
    /* 627 */ u8 mUnk_627;
    /* 628 */ u8 pad_628[0x3];
    /* 62b */ u8 mUnk_62b;
    /* 62c */ u8 mUnk_62c;
    /* 62d */ u8 pad_62d[0x8];
    /* 635 */ u8 mUnk_635;
    /* 636 */ u8 pad_636[0xb];
    /* 641 */ u8 mUnk_641;
    /* 642 */ u8 mUnk_642;
    /* 643 */ u8 mUnk_643;
    /* 644 */ u8 mUnk_644;
    /* 645 */ u8 mUnk_645;
    /* 646 */ u8 pad_646[0xa];
    /* 650 */ u8 mUnk_650;
    /* 651 */ u8 pad_651[0x1];
    /* 652 */ u8 mUnk_652;
    /* 653 */ u8 mUnk_653;
    /* 654 */ u8 pad_654[0x9];
    /* 65d */ u8 mUnk_65d;
    /* 65e */ u8 pad_65e[0x24];
    /* 682 */ u16 mUnk_682;
    /* 684 */ u8 pad_684[0x4];
    /* 688 */ s32 mUnk_688;
    /* 68c */ s32 mUnk_68c;
    /* 690 */ s32 mUnk_690;
    /* 694 */ u8 pad_694[0xc];
    /* 6a0 */ s32 mUnk_6a0;
    /* 6a4 */ s32 mUnk_6a4;
    /* 6a8 */ s32 mUnk_6a8;
    /* 6ac */ s32 mUnk_6ac;
    /* 6b0 */ u8 pad_6b0[0xc];
    /* 6bc */ s32 mUnk_6bc;
    /* 6c0 */ u8 pad_6c0[0x4];
    /* 6c4 */ s32 mUnk_6c4;
    /* 6c8 */ u8 pad_6c8[0x30];
    /* 6f8 */ s32 mUnk_6f8;
};

template <> void HSN::ObjLink<Pokemon>::func_v5();
