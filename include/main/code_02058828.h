#pragma once

#include "types.h"
#include "main/code_020027b8.h"
#include "main/code_02003260G.h"
#include "main/code_02002398.h"

class Unk020519ccU;

int func_02058848(Unk020519ccU *a, MapFgmHandle *b);
void func_02058870(Unk020519ccU *a, MapFgmHandle *b);
void func_02058888(Unk020519ccU *a, s32 b);
void func_020588cc(MapFgmHandle *a);
s32 func_020588e0(MapFgmHandle *a);
Unk020519ccU *func_02058908();
s32 func_02058914(MapFgmHandle *a);
void func_0205893c(MapFgmHandle *a);

struct Unk02003260A;
struct Unk02040018R;
struct Unk02007048B;
class Map;
struct Unk020519ccB;
class Unk020519ccG;
struct MapSpawnSlot;
struct MapObjectSpawn;
struct MapSpawnMgr;
struct MapObjectSpawnList;
struct Unk020f4fc8B;
struct Unk020f4fc8D;
s32 func_020589b0(MapFgmHandle *a);
u8 func_020589d4(MapSpawnMgr *a, s32 b);
void func_02058a00(MapSpawnMgr *a, Unk02003260A *b, s32 c);
s32 func_02058a80(MapSpawnMgr *a, Unk02003260A *b);
s32 func_02058a94(MapSpawnMgr *a, s32 b);
s32 func_02058ae0(MapSpawnMgr *a, Unk02003260A *b);
s32 func_02058af4(MapSpawnMgr *a, s32 b);
s32 func_02058b8c(MapSpawnMgr *a, u32 b);
void func_02058c0c(MapSpawnMgr *a, Unk02003260A *b, s32 c);
Unk02003260A *func_02058c70(MapSpawnMgr *a, s32 b);
s32 func_02058cf0(MapSpawnMgr *a, Unk02003260A *b);
s32 func_02058dcc(MapSpawnMgr *a, u32 b);
s32 func_02058e0c(MapSpawnMgr *a);
s32 func_02058e4c(MapSpawnMgr *a, s32 b);
MapObjectSpawn *func_02058e9c(MapSpawnMgr *a, s32 b);
void func_02058ebc(MapSpawnMgr *a, Map *b, s32 c);
void func_02058f48(MapSpawnMgr *a, Map *b);
void func_02058f54(MapSpawnMgr *a, Unk020519ccB *b, Map *c);
Unk02003260A *func_020590e0(MapSpawnMgr *a, Unk020519ccB *b, u32 c, Map *d, s32 e);
void func_020592d4(MapSpawnSlot *a, Unk020519ccB *b, u32 c, Map *d);
void func_020592fc(Unk020519ccB *a, u32 b, Unk02003260A *c);
void func_020594d8(MapSpawnMgr *a, Unk020519ccB *b, Map *c);
s32 func_0205978c(MapSpawnMgr *a, Unk020519ccB *b, u32 c, MapSpawnSlot *d, Unk02003260A *e);
MapSpawnMgr *func_020599e4(MapSpawnMgr *a);
MapSpawnMgr *func_02059a24(MapSpawnMgr *a, Map *b, MapObjectSpawnList *c, Unk020519ccB *d);
void func_02059d7c(MapSpawnMgr *a);

class Item : public Character {
public:
    Item(Unk02040018R *b, Map *c, Unk02003260A *d);
    virtual ~Item();
    virtual s32 func_02002290();
    virtual s32 func_020022a4();
    virtual s32 func_020022cc();
    virtual s32 func_020022e4();
    virtual s32 func_020022f0();
    virtual s32 func_02003e88(s32 a);
    virtual void func_020023b8();
    virtual Unk02007048B **func_020023fc();
    virtual void func_02002430();
    virtual void func_020045d4();
    virtual void func_0200455c();
    virtual void vfunc_14();
    virtual s32 func_v70(s32 a, s32 b);
    virtual void func_v2(CollCommon *b);

    /* 480 */ Unk020519ccG *mUnk_480;
    /* 484 */ Unk02003260A *mUnk_484;
    /* 488 */ Unk02003260A *mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ s32 mUnk_490;
    /* 494 */ Unk020f4fc8B *mUnk_494;
    /* 498 */ Unk020f4fc8D *mUnk_498;
    /* 49c */ u16 mUnk_49c;
    /* 49e */ s16 mUnk_49e;
    /* 4a0 */ s16 mUnk_4a0;
    /* 4a2 */ u8 mUnk_4a2;
    /* 4a3 */ u8 mUnk_4a3;
    /* 4a4 */ Unk02003260G mUnk_4a4;
    /* 4ac */ s32 mUnk_4ac;
    /* 4b0 */ s32 mUnk_4b0;
    /* 4b4 */ Unk02007048B *mUnk_4b4[2];
};
