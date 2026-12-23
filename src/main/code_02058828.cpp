#include "main/code_02058828.h"
#include "main/code_02006e80.h"
#include "main/code_0200f410.h"
#include "main/code_020d93b4.h"
#include "main/code_020dac8c.h"
#include "main/code_02002770.h"
#include "main/code_0200405c.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_02002e90.h"
#include "main/code_0204307c.h"
#include "main/code_020148d4.h"
#include "main/code_0205a33c.h"
#include "main/code_02048acc.h"
#include "main/code_02092d04.h"
#include "main/code_02020478.h"
#include "main/code_02007818.h"
#include "main/code_02047210.h"
#include "main/code_0201a654.h"
#include "main/code_0201c424.h"
#include "main/code_0205611c.h"
#include "main/code_0206fd84.h"
#include "main/code_020027b8.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_020af688.h"
#include "main/code_020da9a4.h"

void func_02059d7c(MapSpawnMgr *a) {
    GameData *d = gGameData;
    a->mMissionProgress = GetMissionProgress(&d->mPlayerRecords[d->mUnk_56e6[d->mLocalPlayerIndex]]);
}

MapSpawnMgr *func_02059a24(MapSpawnMgr *a, Map *b, MapObjectSpawnList *c, Unk020519ccB *d) {
    u32 i;
    u32 n;
    s32 j;
    s32 m;
    s32 f;
    a->mMissionProgress = 0;
    InitGeneConditions(&a->mUnk_08);
    a->mObjectSpawns = 0;
    a->mObjectSlots = 0;
    a->mObjectSpawnCount = 0;
    a->mCharacterSlots = 0;
    a->mCharacterSlotCount = 0;
    a->mPlayerSpawns = 0;
    a->mPlayerSpawnCount = 0;
    a->mCharacterSpawns = 0;
    a->mCharacterSpawnCount = 0;
    func_02059d7c(a);
    if (c != 0) {
        a->mObjectSpawns = c->mEntries;
        a->mObjectSpawnCount = c->mCount;
    }
    a->mUnk_25c = a->mObjectSpawnCount;
    a->mObjectSlotCount = a->mObjectSpawnCount + 32;
    if (b != 0 && b->mUnk_04 == 29) {
        Unk020f18b4 *e = gMissionData;
        if (e != 0) {
            s32 x = e->mUnk_000;
            if (x >= 0x1000) {
                s32 y = x - 0x1000;
                if (y < 0) {
                    y = 0;
                }
                x = e->mUnk_144[y].mUnk_2a;
            }
            if (x == 100) {
                for (i = 0; i < c->mCount - 46; i++) {
                    a->mObjectSpawns[i].mKind = 99;
                }
            }
        }
    }
    if (d != 0 && d->mUnk_1e48 != 0) {
        a->mUnk_00 = d->mUnk_1e58;
    } else {
        a->mUnk_00 = data_020f44bc->mUnk_04.mValue;
    }
    {
        GeneList *g = gGeneList;
        g->mUnk_00.mValue = a->mUnk_00;
        g->mUnk_00.mSeed = g->mUnk_00.mValue;
    }
    if (a->mObjectSlotCount != 0) {
        a->mObjectSlots = (MapSpawnSlot *) __cxa_vec_new(
            a->mObjectSlotCount, 36, 8, (void (*)(void *)) ConstructSpawnSlot, (void (*)(void *)) DestructSpawnSlot);
        for (i = 0; i < a->mObjectSpawnCount; i++) {
            if (&a->mObjectSlots[i] != 0) {
                InitObjectSpawnSlot(&a->mObjectSlots[i], a, &a->mObjectSpawns[i], b, i);
            }
        }
        n = a->mObjectSpawnCount;
        for (; n < a->mObjectSlotCount; n++) {
            if (&a->mObjectSlots[n] != 0) {
                InitEmptySpawnSlot(&a->mObjectSlots[n], a, b, n);
            }
        }
    }
    {
        Unk020f18b4B *t = gMissionData->mUnk_134;
        a->mCharacterSpawns = t != 0 ? t->mUnk_1c : 0;
    }
    {
        Unk020f18b4B *t = gMissionData->mUnk_134;
        a->mCharacterSpawnCount = t != 0 ? t->mUnk_2e : 0;
    }
    if (a->mCharacterSpawns != 0 && a->mCharacterSpawns->mX != 0 && a->mCharacterSpawns->mZ != 0) {
        f = 0;
        a->mPlayerSpawns = 0;
        a->mPlayerSpawnCount = 0;
    } else {
        f = 1;
        a->mPlayerSpawns = (PlayerSpawn *) a->mCharacterSpawns;
        a->mPlayerSpawnCount = a->mCharacterSpawnCount;
        a->mCharacterSpawns = 0;
        a->mCharacterSpawnCount = 0;
    }
    a->mCharacterSlotCount = 0;
    for (j = 0; j < a->mPlayerSpawnCount; j++) {
        s32 t = a->mPlayerSpawns[j].mMapId;
        if (t == b->mUnk_04) {
            a->mCharacterSlotCount++;
        }
    }
    for (j = 0; j < a->mCharacterSpawnCount; j++) {
        s32 t = a->mCharacterSpawns[j].mMapId;
        if (t == b->mUnk_04) {
            a->mCharacterSlotCount++;
        }
    }
    if (a->mCharacterSlotCount != 0) {
        a->mCharacterSlots = (MapSpawnSlot *) __cxa_vec_new(
            a->mCharacterSlotCount, 36, 8, (void (*)(void *)) ConstructSpawnSlot, (void (*)(void *)) DestructSpawnSlot);
        if (f != 0) {
            m = 0;
            for (j = 0; j < a->mPlayerSpawnCount; j++) {
                s32 t = a->mPlayerSpawns[j].mMapId;
                if (t == b->mUnk_04) {
                    if (&a->mCharacterSlots[m] != 0) {
                        InitPlayerSpawnSlot(&a->mCharacterSlots[m], a, &a->mPlayerSpawns[j], b, j + 0x1000);
                    }
                    m++;
                }
            }
        } else {
            m = 0;
            for (j = 0; j < a->mCharacterSpawnCount; j++) {
                s32 t = a->mCharacterSpawns[j].mMapId;
                if (t == b->mUnk_04) {
                    if (&a->mCharacterSlots[m] != 0) {
                        InitCharacterSpawnSlot(&a->mCharacterSlots[m], a, &a->mCharacterSpawns[j], b, j + 0x1000);
                    }
                    m++;
                }
            }
        }
    }
    if (d != 0 && d->mUnk_1e48 != 0 && d->mUnk_1e4c == b->mUnk_04) {
        func_02058f54(a, d, b);
    }
    return a;
}

MapSpawnMgr *func_020599e4(MapSpawnMgr *a) {
    if (a->mObjectSlots != 0) {
        __cxa_vec_delete(a->mObjectSlots, 36, 8, (void (*)(void *)) DestructSpawnSlot);
    }
    if (a->mCharacterSlots != 0) {
        __cxa_vec_delete(a->mCharacterSlots, 36, 8, (void (*)(void *)) DestructSpawnSlot);
    }
    NopGeneConditions(&a->mUnk_08);
    return a;
}

static inline Unk02003260E func_0205978c_inline(Unk02003260A *e) {
    return *(Unk02003260E *) &e->mUnk_5f4;
}

s32 func_0205978c(MapSpawnMgr *a, Unk020519ccB *b, u32 c, MapSpawnSlot *d, Unk02003260A *e) {
    s32 f;
    s32 g;
    s32 k;
    Vec3 *v;
    if (e == 0) {
        return 0;
    }
    if (((UnkStruct_02007bc4 *) e)->vfunc_18c() != 255) {
        return 0;
    }
    f = 0;
    if (d == 0) {
        f = 1;
        g = -1;
    } else {
        if (d->mUnk_16 != e->mUnk_478) {
            f = 1;
        }
        if (d->mScriptId != func_02003ce0(e)) {
            f = 1;
        }
        g = d->mSpawnId;
        if (g >= a->mObjectSpawnCount) {
            f = 1;
        }
    }
    k = e->vfunc_08();
    if (k == 2) {
        f = 1;
        b->mUnk_1e60[c].mUnk_3c = func_0205978c_inline(e);
    } else if (k == 3) {
        if ((*(u32 *) &e->mUnk_4a8 & 0x20) == 0) {
            f = 1;
            *(u32 *) &b->mUnk_1e60[c].mUnk_3c = *(u32 *) &e->mUnk_4a8;
        }
    } else if (k == 4) {
        f = 1;
        *(u32 *) &b->mUnk_1e60[c].mUnk_3c = *(u32 *) &e->mUnk_4a8;
    } else if (k == 5) {
        if (e->vfunc_c4() != 0) {
            f = 1;
        }
        *(u32 *) &b->mUnk_1e60[c].mUnk_3c = e->vfunc_c4();
    }
    if (e->mUnk_46c > 0) {
        f = 1;
    }
    if (e->mUnk_470 > 0) {
        f = 1;
    }
    if (f != 0) {
        b->mUnk_1e60[c].mUnk_00 = g;
        b->mUnk_1e60[c].mUnk_04 = e->vfunc_10();
        v = e->vfunc_130();
        b->mUnk_1e60[c].mUnk_08.x = v->x;
        b->mUnk_1e60[c].mUnk_08.y = v->y;
        b->mUnk_1e60[c].mUnk_08.z = v->z;
        b->mUnk_1e60[c].mUnk_14 = e->vfunc_138();
        b->mUnk_1e60[c].mUnk_18 = k;
        b->mUnk_1e60[c].mUnk_1a = e->mUnk_478;
        b->mUnk_1e60[c].mUnk_1c = e->mUnk_418 & 0x1de9e01f;
        b->mUnk_1e60[c].mUnk_24 = e->mUnk_46c;
        b->mUnk_1e60[c].mUnk_28 = func_02003ce0(e);
        b->mUnk_1e60[c].mUnk_20 = e->mUnk_470;
        if (e->mUnk_468 != 0) {
            e->mUnk_468->func_v8(&b->mUnk_1e60[c].mUnk_2c);
        }
        return 1;
    }
    return 0;
}

s32 Yakumono::func_020022e4() {
    return mUnk_516;
}

s32 Yakumono::func_02002290() {
    return 5;
}

s32 Item::func_020022e4() {
    return mUnk_49e;
}

s32 Item::func_02002290() {
    return 6;
}

void func_020594d8(MapSpawnMgr *a, Unk020519ccB *b, Map *c) {
    u32 i = 0;
    u32 j;
    u32 k;
    s32 n;
    Unk02003260A *o;
    Unk02003260A *z = 0;
    Unk02003260A *y = 0;
    b->mUnk_1e58 = a->mUnk_00;
    for (j = 0; j < a->mObjectSpawnCount; j++) {
        MapSpawnSlot *p = &a->mObjectSlots[j];
        if (p->mEnabled != 0) {
            Unk02003260G *g = &p->mCharacter;
            o = IsCharacterHandleValid(g) != 0 ? g->mUnk_00 : z;
            if (func_0205978c(a, b, i, &a->mObjectSlots[j], o) != 0) {
                i++;
            }
        }
    }
    for (k = a->mObjectSpawnCount; k < a->mUnk_25c; k++) {
        MapSpawnSlot *p = &a->mObjectSlots[k];
        if (p->mEnabled != 0) {
            Unk02003260G *g = &p->mCharacter;
            o = IsCharacterHandleValid(g) != 0 ? g->mUnk_00 : 0;
            if (func_0205978c(a, b, i, &a->mObjectSlots[k], o) != 0) {
                i++;
            }
        }
    }
    for (n = 0; n < a->mCharacterSlotCount; n++) {
        MapSpawnSlot *p = &a->mCharacterSlots[n];
        if (p->mEnabled != 0) {
            Unk02003260G *g = &p->mCharacter;
            o = IsCharacterHandleValid(g) != 0 ? g->mUnk_00 : y;
            if (func_0205978c(a, b, i, &a->mCharacterSlots[n], o) != 0) {
                i++;
            }
        }
    }
    for (o = (Unk02003260A *) c->mUnk_1920.mUnk_00; o != 0; o = o->mUnk_484) {
        if (o->vfunc_28() == -1 && o->vfunc_08() == 2) {
            if (func_0205978c(a, b, i, 0, o) != 0) {
                i++;
            }
        }
    }
    for (o = (Unk02003260A *) c->mUnk_1924.mUnk_00; o != 0; o = (Unk02003260A *) o->mUnk_490) {
        if (o->vfunc_28() == -1) {
            if (o->vfunc_08() == 3) {
                if (func_0205978c(a, b, i, 0, o) != 0) {
                    i++;
                }
            } else if (o->vfunc_08() == 4) {
                if (((UnkStruct_02007bc4 *) o)->vfunc_18c() == 255) {
                    if (func_0205978c(a, b, i, 0, o) != 0) {
                        i++;
                    }
                }
            }
        }
    }
    for (o = *(Unk02003260A **) &c->mUnk_19a0; o != 0; o = o->mUnk_488) {
        if (o->vfunc_28() == -1 && o->vfunc_08() == 5) {
            if (func_0205978c(a, b, i, 0, o) != 0) {
                i++;
            }
        }
    }
    for (o = c->mUnk_19a4.mUnk_0000; o != 0; o = o->mUnk_484) {
        if (o->vfunc_28() == -1 && o->vfunc_08() == 6) {
            if (func_0205978c(a, b, i, 0, o) != 0) {
                i++;
            }
        }
    }
    b->mUnk_1e5c = i;
}

void func_020592fc(Unk020519ccB *a, u32 b, Unk02003260A *c) {
    u32 k = a->mUnk_1e60[b].mUnk_18;
    s32 f;
    if (k != c->vfunc_08()) {
        return;
    }
    f = 0;
    if (k == 2) {
        ((UnkStruct_02007bc4 *) c)->SetStatusValues(a->mUnk_1e60[b].mUnk_3c);
    } else if (k == 3) {
        u32 g = *(u32 *) &a->mUnk_1e60[b].mUnk_3c;
        if ((g & 0x200) != 0) {
            g &= ~0x200;
            f = 1;
        }
        *(u32 *) &c->mUnk_4a8 = g;
        ((UnkStruct_020346f0 *) c)->ApplyPokemonFlags(*(u32 *) &c->mUnk_4a8);
    } else if (k == 4) {
        u32 g = *(u32 *) &a->mUnk_1e60[b].mUnk_3c;
        if ((g & 0x200) != 0) {
            g &= ~0x200;
            f = 1;
        }
        *(u32 *) &c->mUnk_4a8 = g;
        ((UnkStruct_020346f0 *) c)->ApplyPokemonFlags(*(u32 *) &c->mUnk_4a8);
    } else if (k == 5) {
        c->vfunc_c0(*(u32 *) &a->mUnk_1e60[b].mUnk_3c);
    }
    c->vfunc_128(&a->mUnk_1e60[b].mUnk_08);
    c->vfunc_134(a->mUnk_1e60[b].mUnk_14);
    c->mUnk_478 = a->mUnk_1e60[b].mUnk_1a;
    if ((a->mUnk_1e60[b].mUnk_1c & 0x4000) != 0 || f != 0) {
        func_02004150((Character *) c, 1);
    }
    c->mUnk_418 = (c->mUnk_418 & 0xe2161fe0) | a->mUnk_1e60[b].mUnk_1c;
    c->mUnk_46c = a->mUnk_1e60[b].mUnk_24;
    if (a->mUnk_1e60[b].mUnk_28 != 0) {
        SetCharacterScript(data_020f1884, c, a->mUnk_1e60[b].mUnk_28);
        c->mUnk_468->func_v9(&a->mUnk_1e60[b].mUnk_2c);
    }
    c->mUnk_470 = a->mUnk_1e60[b].mUnk_20;
}

void func_020592d4(MapSpawnSlot *a, Unk020519ccB *b, u32 c, Map *d) {
    Unk02003260A *o = IsCharacterHandleValid(&a->mCharacter) != 0 ? a->mCharacter.mUnk_00 : 0;
    if (o != 0) {
        func_020592fc(b, c, o);
    }
}

Unk02003260A *func_020590e0(MapSpawnMgr *a, Unk020519ccB *b, u32 c, Map *d, s32 e) {
    Unk02003260A *r;
    s32 m = e != -1 ? d->mUnk_04 : 0;
    if (b->mUnk_1e60[c].mUnk_18 == 2) {
        Unk02003260D s;
        s.mUnk_04 = 2;
        s.mUnk_08 = 0;
        __clear(&s.mUnk_30, 12);
        s.mUnk_0c = s.mUnk_30;
        s.mUnk_00 = -1;
        s.mUnk_24 = b->mUnk_1e60[c].mUnk_14;
        s.mUnk_18.x = b->mUnk_1e60[c].mUnk_08.x;
        s.mUnk_18.y = b->mUnk_1e60[c].mUnk_08.y;
        s.mUnk_18.z = b->mUnk_1e60[c].mUnk_08.z;
        s.mUnk_2a = -1;
        s.mUnk_2c = -1;
        s.mUnk_28 = b->mUnk_1e60[c].mUnk_04;
        r = (Unk02003260A *) new (func_020038b0(data_020f1884)) Player(&s, d);
    } else if (b->mUnk_1e60[c].mUnk_18 == 3) {
        Unk02040018S s;
        s.mUnk_00 = b->mUnk_1e60[c].mUnk_04;
        s.mUnk_04 = 0;
        s.mUnk_08 = 0;
        s.mUnk_0c = b->mUnk_1e60[c].mUnk_08;
        s.mUnk_18 = b->mUnk_1e60[c].mUnk_14;
        s.mUnk_1c = 0;
        s.mUnk_20 = 1;
        s.mUnk_24 = m;
        s.mUnk_26 = e;
        s.mUnk_28 = 1;
        s.mUnk_2c = 0;
        s.mUnk_2a = 0;
        r = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, d);
    } else if (b->mUnk_1e60[c].mUnk_18 == 4) {
        Unk02040018S s;
        s.mUnk_00 = b->mUnk_1e60[c].mUnk_04;
        s.mUnk_04 = 1;
        s.mUnk_08 = 0;
        s.mUnk_0c = b->mUnk_1e60[c].mUnk_08;
        s.mUnk_18 = b->mUnk_1e60[c].mUnk_14;
        s.mUnk_1c = 0;
        s.mUnk_20 = 1;
        s.mUnk_24 = 0;
        s.mUnk_26 = -1;
        s.mUnk_28 = 0;
        s.mUnk_2c = 0;
        s.mUnk_2a = 0;
        r = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, d);
    } else if (b->mUnk_1e60[c].mUnk_18 == 5) {
        Unk02040018R s;
        s.mUnk_00 = b->mUnk_1e60[c].mUnk_04;
        s.mUnk_04.x = b->mUnk_1e60[c].mUnk_08.x;
        s.mUnk_04.y = b->mUnk_1e60[c].mUnk_08.y;
        s.mUnk_04.z = b->mUnk_1e60[c].mUnk_08.z;
        s.mUnk_10 = 0;
        s.mUnk_12 = -1;
        r = (Unk02003260A *) new (func_020038b0(data_020f1884)) Yakumono(&s, d);
    } else if (b->mUnk_1e60[c].mUnk_18 == 6) {
        Unk02040018R s;
        s.mUnk_00 = b->mUnk_1e60[c].mUnk_04;
        s.mUnk_04.x = b->mUnk_1e60[c].mUnk_08.x;
        s.mUnk_04.y = b->mUnk_1e60[c].mUnk_08.y;
        s.mUnk_04.z = b->mUnk_1e60[c].mUnk_08.z;
        s.mUnk_10 = 0;
        s.mUnk_12 = -1;
        r = (Unk02003260A *) new (func_020038b0(data_020f1884)) Item(&s, d, 0);
    }
    func_020592fc(b, c, r);
    return r;
}

void func_02058f54(MapSpawnMgr *a, Unk020519ccB *b, Map *c) {
    u32 i;
    s32 j;
    s32 k;
    Unk02003260A *o;
    MapSpawnSlot *p;
    Unk02003260A *z = 0;
    for (i = 0; i < b->mUnk_1e5c; i++) {
        k = b->mUnk_1e60[i].mUnk_00;
        if (k == -1) {
            func_020590e0(a, b, i, c, -1);
        } else if (k < 0x1000) {
            if (k < a->mObjectSpawnCount) {
                p = &a->mObjectSlots[k];
                o = IsCharacterHandleValid(&p->mCharacter) != 0 ? p->mCharacter.mUnk_00 : z;
                if (o != 0) {
                    if (o != 0) {
                        o->vfunc_04();
                    }
                }
                UpdateObjectSpawnSlot(&a->mObjectSlots[k], a, &a->mObjectSpawns[k], c, 1);
                func_020592d4(&a->mObjectSlots[k], b, i, c);
            } else {
                func_02058c0c(a, func_020590e0(a, b, i, c, k), k);
            }
        } else {
            for (j = 0; j < a->mCharacterSlotCount; j++) {
                if (k == a->mCharacterSlots[j].mSpawnId) {
                    p = &a->mCharacterSlots[j];
                    o = IsCharacterHandleValid(&p->mCharacter) != 0 ? p->mCharacter.mUnk_00 : z;
                    if (o != 0) {
                        if (o != 0) {
                            o->vfunc_04();
                        }
                    }
                    UpdateCharacterSpawnSlot(&a->mCharacterSlots[j], a, c, 0, 1);
                    func_020592d4(&a->mCharacterSlots[j], b, i, c);
                }
            }
        }
    }
}

void func_02058f48(MapSpawnMgr *a, Map *b) {
    AdvanceGeneConditions(&a->mUnk_08, b);
}

void func_02058ebc(MapSpawnMgr *a, Map *b, s32 c) {
    u32 i;
    s32 j;
    for (i = 0; i < a->mObjectSpawnCount; i++) {
        if (a->mObjectSlots[i].mEnabled != 0) {
            UpdateObjectSpawnSlot(&a->mObjectSlots[i], a, &a->mObjectSpawns[i], b, 0);
        }
    }
    for (j = 0; j < a->mCharacterSlotCount; j++) {
        if (a->mCharacterSlots[j].mEnabled != 0) {
            UpdateCharacterSpawnSlot(&a->mCharacterSlots[j], a, b, c, 0);
        }
    }
}

MapObjectSpawn *func_02058e9c(MapSpawnMgr *a, s32 b) {
    if (b < 0x1000) {
        return &a->mObjectSpawns[b];
    }
    return 0;
}

s32 func_02058e4c(MapSpawnMgr *a, s32 b) {
    if (b < 0x1000) {
        if (a->mObjectSpawns != 0) {
            if (a->mObjectSpawns[b].mKind == SPAWN_KIND_YAKUMONO) {
                return 1;
            }
            return 0;
        }
    } else {
        if (a->mCharacterSpawns != 0) {
            if (a->mCharacterSpawns[b - 0x1000].mYakumonoId != 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

s32 func_02058e0c(MapSpawnMgr *a) {
    u32 n = a->mUnk_25c;
    if (n < a->mObjectSlotCount) {
        a->mObjectSlots[n].mEnabled = 1;
        a->mUnk_25c++;
        return n;
    }
    return -1;
}

s32 func_02058dcc(MapSpawnMgr *a, u32 b) {
    if (b < a->mObjectSlotCount) {
        if (a->mUnk_25c <= b) {
            a->mUnk_25c = b + 1;
        }
        a->mObjectSlots[b].mEnabled = 1;
        return b;
    }
    return -1;
}

s32 func_02058cf0(MapSpawnMgr *a, Unk02003260A *b) {
    u32 i;
    s32 j;
    Unk02003260A *z = 0;
    for (i = 0; i < a->mUnk_25c; i++) {
        MapSpawnSlot *p = &a->mObjectSlots[i];
        Unk02003260A *o = IsCharacterHandleValid(&p->mCharacter) != 0 ? p->mCharacter.mUnk_00 : z;
        if (b == o) {
            return i;
        }
    }
    for (j = 0; j < a->mCharacterSlotCount; j++) {
        MapSpawnSlot *q = &a->mCharacterSlots[j];
        Unk02003260A *o = IsCharacterHandleValid(&q->mCharacter) != 0 ? q->mCharacter.mUnk_00 : z;
        if (b == o) {
            MapSpawnSlot *t = &a->mCharacterSlots[j];
            PlayerSpawn *h = a->mCharacterSlots[j].mPlayerSpawn;
            CharacterSpawn *g = t->mCharacterSpawn;
            if (h != 0 && a->mPlayerSpawns != 0) {
                return (h - a->mPlayerSpawns) + 0x1000;
            }
            if (g != 0 && a->mCharacterSpawns != 0) {
                return (g - a->mCharacterSpawns) + 0x1000;
            }
            return -1;
        }
    }
    return -1;
}

Unk02003260A *func_02058c70(MapSpawnMgr *a, s32 b) {
    Unk02003260A *r;
    s32 i;
    s32 n;
    if (b < 0) {
        r = 0;
    } else if (b < 0x1000) {
        MapSpawnSlot *p = &a->mObjectSlots[b];
        if (IsCharacterHandleValid(&p->mCharacter) != 0) {
            r = p->mCharacter.mUnk_00;
        } else {
            r = 0;
        }
    } else {
        r = 0;
        i = 0;
        n = a->mCharacterSlotCount;
        for (; i < n; i++) {
            MapSpawnSlot *q = &a->mCharacterSlots[i];
            MapSpawnSlot *c = a->mCharacterSlots;
            if (b == q->mSpawnId) {
                r = IsCharacterHandleValid(&c[i].mCharacter) != 0 ? q->mCharacter.mUnk_00 : 0;
                break;
            }
        }
    }
    return r;
}

void func_02058c0c(MapSpawnMgr *a, Unk02003260A *b, s32 c) {
    s32 i;
    if (c >= 0) {
        if (c < 0x1000) {
            SetCharacterHandle(&a->mObjectSlots[c].mCharacter, b);
        } else {
            for (i = 0; i < a->mCharacterSlotCount; i++) {
                MapSpawnSlot *p = &a->mCharacterSlots[i];
                if (c == p->mSpawnId) {
                    SetCharacterHandle(&p->mCharacter, b);
                }
            }
        }
    }
}

s32 func_02058b8c(MapSpawnMgr *a, u32 b) {
    u32 i;
    s32 j;
    CharacterSpawn *d;
    for (i = 0; i < a->mObjectSpawnCount; i++) {
        if (b == *(const u16 *) &a->mObjectSpawns[i].mUnk_04) {
            return a->mObjectSpawns[i].mId;
        }
    }

    for (j = 0; j < a->mCharacterSpawnCount; j++) {
        d = (CharacterSpawn *) &a->mCharacterSpawns[(u32) j];
        if (b == d->mUnk_08) {
            if (a->mCharacterSpawns[j].mPlayerId != 0) {
                return a->mCharacterSpawns[j].mPlayerId;
            }
            if (a->mCharacterSpawns[j].mPokemonId != 0) {
                return a->mCharacterSpawns[j].mPokemonId;
            }
            if (a->mCharacterSpawns[j].mYakumonoId != 0) {
                return a->mCharacterSpawns[j].mYakumonoId;
            }
            if (a->mCharacterSpawns[j].mItemId != 0) {
                return a->mCharacterSpawns[(u32) j].mItemId;
            }
            return 0;
        }
    }

    return 0;
}

s32 func_02058af4(MapSpawnMgr *a, s32 b) {
    s32 i;
    CharacterSpawn *p;
    s32 r = 0;
    GameData *d;
    if (b == -1) {
        return r;
    }
    if (b < 0x1000) {
        return r;
    }
    i = b - 0x1000;
    if (a->mPlayerSpawns != 0) {
        return a->mPlayerSpawns[i].mUnk_14;
    }
    p = a->mCharacterSpawns;
    if (p != 0) {
        d = gGameData;
        if (d->mPlayerRecords[d->mUnk_56e6[d->mLocalPlayerIndex]].mPlayerKind == 0 && p[i].mUnk_14 != 0 ||
            p[i].mUnk_18 == 0) {
            return p[i].mUnk_14;
        }
        return p[i].mUnk_18;
    }
    return r;
}

s32 func_02058ae0(MapSpawnMgr *a, Unk02003260A *b) {
    return func_02058af4(a, func_02058cf0(a, b));
}

s32 func_02058a94(MapSpawnMgr *a, s32 b) {
    s32 r = 0;
    s32 i;
    if (b == -1) {
        return r;
    }
    if (b < 0x1000) {
        return r;
    }
    i = b - 0x1000;
    if (a->mPlayerSpawns != 0) {
        return a->mPlayerSpawns[i].mUnk_18;
    }
    if (a->mCharacterSpawns != 0) {
        r = a->mCharacterSpawns[i].mUnk_24;
    }
    return r;
}

s32 func_02058a80(MapSpawnMgr *a, Unk02003260A *b) {
    return func_02058a94(a, func_02058cf0(a, b));
}

void func_02058a00(MapSpawnMgr *a, Unk02003260A *b, s32 c) {
    s32 v = 0;
    if (c >= 0) {
        if (c < 0x1000) {
            if (a->mObjectSpawns[c].mKind == 2) {
                v = a->mObjectSpawns[c].mId;
            }
            a->mObjectSlots[c].mUnk_0c = 1;
        } else {
            s32 i;
            u16 n = a->mCharacterSlotCount;
            for (i = v; i < n; i++) {
                MapSpawnSlot *q = &a->mCharacterSlots[i];
                if (c == q->mSpawnId) {
                    q->mUnk_0c = 1;
                    break;
                }
            }
        }
    }
    AddGeneConditionHits(&a->mUnk_08, b, v);
}

u8 func_020589d4(MapSpawnMgr *a, s32 b) {
    if (b == -1) {
        return 255;
    }
    if (b < 0x1000) {
        return a->mObjectSpawns[b].mUnk_08;
    }
    return 255;
}

s32 func_020589b0(MapFgmHandle *a) {
    Unk020519ccU *p = a->mUnk_10;
    if (p != 0) {
        s32 r = (a->mUnk_1c * p->mUnk_04) >> 7;
        if (r < 0) {
            return 0;
        }
        if (r > 127) {
            return 127;
        }
        return r;
    }
    return a->mUnk_1c;
}

s32 MapFgmHandle::func_v2(s32 a) {
    func_020588e0(this);
    if (HSN::FgmHandle::func_v2(a) != 0) {
        HSN::FgmHandle::func_v8(func_020589b0(this));
        return 1;
    }
    return 0;
}

s32 MapFgmHandle::func_v3(s32 a) {
    func_020588e0(this);
    if (HSN::FgmHandle::func_v3(a) != 0) {
        HSN::FgmHandle::func_v8(func_020589b0(this));
        return 1;
    }
    return 0;
}

void func_0205893c(MapFgmHandle *a) {
    a->HSN::FgmHandle::func_v8(func_020589b0(a));
}

void MapFgmHandle::func_v8(s32 a) {
    s32 r = func_020588e0(this);
    if (mUnk_1c != a) {
        mUnk_1c = a;
        r = 1;
    }
    if (r != 0) {
        func_0205893c(this);
    }
}

s32 func_02058914(MapFgmHandle *a) {
    return a->mUnk_1c;
}

Unk020519ccU *func_02058908() {
    return data_020f44d4;
}

s32 func_020588e0(MapFgmHandle *a) {
    if (a->mUnk_10 == 0 && data_020f44d4 != 0) {
        func_02058870(func_02058908(), a);
        return 1;
    }
    return 0;
}

void func_020588cc(MapFgmHandle *a) {
    if (a->mUnk_10) {
        func_02058848(a->mUnk_10, a);
    }
}

Unk020519ccU *data_020f44d4;

Unk020519ccU::~Unk020519ccU() {
    if (data_020f44d4 == this) {
        data_020f44d4 = 0;
    }
    while (mUnk_00 != 0) {
        func_02058848(this, mUnk_00);
    }
}

void func_02058888(Unk020519ccU *a, s32 b) {
    MapFgmHandle *p;
    if (a->mUnk_04 != b) {
        a->mUnk_04 = b;
        p = a->mUnk_00;
        while (p != 0) {
            func_0205893c(p);
            p = p->mUnk_18;
        }
    }
}

void func_02058870(Unk020519ccU *a, MapFgmHandle *b) {
    b->mUnk_14 = 0;
    b->mUnk_18 = a->mUnk_00;
    if (b->mUnk_18 != 0) {
        b->mUnk_18->mUnk_14 = b;
    }
    b->mUnk_10 = a;
    a->mUnk_00 = b;
}

int func_02058848(Unk020519ccU *a, MapFgmHandle *b) {
    if (b->mUnk_14 != 0) {
        b->mUnk_14->mUnk_18 = b->mUnk_18;
    }
    if (b->mUnk_18 != 0) {
        b->mUnk_18->mUnk_14 = b->mUnk_14;
    }
    if (a->mUnk_00 == b) {
        a->mUnk_00 = b->mUnk_18;
    }
    b->mUnk_18 = 0;
    b->mUnk_14 = 0;
    b->mUnk_10 = 0;
    return 0;
}

inline MapFgmHandle::~MapFgmHandle() {
    func_020588cc(this);
}
