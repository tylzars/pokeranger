#include "main/code_0205a898.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_0201c184.h"
#include "main/code_0201c21c.h"
#include "main/code_02040018.h"
#include "main/code_02048acc.h"
#include "main/code_02053a20.h"
#include "main/code_02053f40.h"
#include "main/code_020588e0.h"
#include "main/code_02006e80.h"
#include "main/code_020588cc.h"
#include "main/code_0205f6f8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "fixed_vector_math_4.h"
#include "code_020c1734.h"
#include "code_020c1b28.h"
#include "main/code_02047210.h"
#include "main/code_0205e7d4.h"
#include "main/code_0201a654.h"
#include "main/code_020027b8.h"
#include "main/code_02003e88.h"
#include "main/code_02002770.h"
#include "main/code_0202cb30.h"
#include "main/code_020346f0.h"
#include "main/code_0205f738.h"
#include "main/code_02015cb4.h"
#include "main/code_02091280.h"
#include "main/code_02092d04.h"
#include "main/code_02095958.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02058918.h"
#include "main/code_02059db8.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_0200f410.h"
#include "main/code_02002e90.h"
#include "main/code_02019288.h"
#include "main/code_0202c42c.h"
#include "main/code_0204307c.h"
#include "main/code_0205611c.h"
#include "main/code_020d93b4.h"
#include "main/code_0205ed84.h"
#include "main/code_0205f778.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bb8.h"
#include "main/code_02096248.h"
#include "main/code_02017a30.h"
#include "main/code_020194b0.h"
#include "main/code_020af688.h"

#pragma thumb on

static const s32 data_020ddb08[8] = {0, -3217, -6434, -9651, 12868, 9651, 6434, 3217};

static inline Vec3 func_0205a898_inline(Unk02040018E *b, s32 x, s32 z) {
    Vec3 t = b->mUnk_19ec;
    t.x += x << 9;
    t.z += z << 9;
    return t;
}

static inline Vec3 func_0205abc8_inline(Unk02040018E *e, s32 c, s32 d) {
    Vec3 t = e->mUnk_19ec;
    t.x += c << 9;
    t.z += d << 9;
    return t;
}

s32 func_0205b688(s32 a) {
    if (a < 0 || a > 7) {
        a = 4;
    }
    return data_020ddb08[a];
}

s32 func_0205b654(s32 a) {
    s32 r = a * 0x3244 / 180;
    if (r > 0x3244) {
        r -= 0x6488;
    } else if (r < -0x3244) {
        r += 0x6488;
    }
    return r;
}

s32 func_0205b5fc(MapSpawnSlot *a, Map *b, s32 c, s32 d) {
    Vec3 u = func_0205abc8_inline((Unk02040018E *) b, c, d);
    if (b->vfunc_13(&u) == 0) {
        a->mEnabled = 0;
        return 0;
    }
    return 1;
}

void func_0205b5e4(MapSpawnSlot *a) {
    a->mPlayerSpawn = 0;
    a->mCharacterSpawn = 0;
    a->mEnabled = 0;
    a->mRespawnTimer = 0;
    a->mSpawnId = -1;
    a->mUnk_14 = 0;
    a->mCharacter.mUnk_00 = 0;
    a->mUnk_16 = 0;
    a->mScriptId = 0;
}

void func_0205b5cc(MapSpawnSlot *a, MapSpawnMgr *b, Map *c, s32 d) {
    a->mPlayerSpawn = 0;
    a->mCharacterSpawn = 0;
    a->mUnk_0c = 0;
    a->mEnabled = 0;
    a->mRespawnTimer = 0;
    a->mSpawnId = d;
    a->mUnk_14 = 0;
    a->mCharacter.mUnk_00 = 0;
    a->mUnk_16 = 0;
    a->mScriptId = 0;
}

MapSpawnSlot *func_0205b3ec(MapSpawnSlot *a, MapSpawnMgr *b, MapObjectSpawn *c, Map *d, s32 e) {
    MapObjectSpawnOption *p;
    Unk02003260A *o;
    s32 f;
    u16 t;
    a->mPlayerSpawn = 0;
    a->mCharacterSpawn = 0;
    a->mUnk_0c = 0;
    a->mEnabled = 1;
    a->mRespawnTimer = 0;
    a->mSpawnId = e;
    a->mUnk_14 = 0;
    a->mCharacter.mUnk_00 = 0;
    if (c == 0) {
        return a;
    }
    if (func_0205b5fc(a, d, c->mX, c->mZ) == 0) {
        return a;
    }
    t = b->mMissionProgress;
    if (c->mProgressBounds == (SPAWN_HAS_START | SPAWN_HAS_END) && c->mStartProgress >= c->mEndProgress) {
        if (c->mStartProgress > t && c->mEndProgress <= t) {
            return a;
        }
    } else {
        if ((c->mProgressBounds & SPAWN_HAS_START) != 0 && c->mStartProgress > t) {
            return a;
        }
        if ((c->mProgressBounds & SPAWN_HAS_END) != 0 && c->mEndProgress <= t) {
            return a;
        }
    }
    if (c->mKind == SPAWN_KIND_YAKUMONO) {
        func_0205af0c(a, c->mId, c->mX, c->mZ, (Unk02040018E *) d, e, b);
    } else if (c->mKind == SPAWN_KIND_POKEMON) {
        p = c->mOption;
        if (p != 0) {
            o = 0;
            if (p->mUnk_00 != 0) {
                o = func_0205ae30(a, c->mId, c->mX, c->mZ, 0, (Unk02040018E *) d, e, p->mUnk_00, p->mUnk_02);
            } else if (p->mUnk_01 != 0) {
                o = func_0205ae30(a, c->mId, c->mX, c->mZ, 0, (Unk02040018E *) d, e, 2, p->mUnk_02);
            } else if (p->mUnk_04 != 0) {
                o = func_0205ad54(a, c->mId, c->mX, c->mZ, (Unk02040018E *) d, e, p->mUnk_04, p->mHeight);
            } else if (p->mUnk_05 != 0) {
                o = func_0205ac88(a, c->mId, c->mX, c->mZ, (Unk02040018E *) d, e, p->mUnk_02);
            }
            if (o != 0) {
                if (p->mUnk_08 == 2) {
                    ((UnkStruct_020346f0 *) o)->SetIgnoresHomeArea(0);
                } else if (p->mUnk_08 == 1) {
                    ((UnkStruct_020346f0 *) o)->SetIgnoresHomeArea(1);
                }
            }
        } else {
            func_0205ae30(a, c->mId, c->mX, c->mZ, 0, (Unk02040018E *) d, e, 0, 0);
        }
    } else if (c->mKind == 2) {
        func_0205b10c(a, b, c, d, e);
    } else if (c->mKind == SPAWN_KIND_ITEM) {
        func_0205abc8(a, c->mId, c->mX, c->mZ, (Unk02040018E *) d, e);
    }
    o = IsCharacterHandleValid(&a->mCharacter) != 0 ? a->mCharacter.mUnk_00 : 0;
    if (o != 0) {
        if (c->mUnk_04 != 0) {
            o->mUnk_478 = c->mUnk_04;
        }
        f = func_0201ad40(gMissionData, o);
        if (f > 0) {
            func_02002770(data_020f1884, o, f);
        }
        a->mUnk_16 = c->mUnk_04;
        a->mScriptId = f;
    }
    return a;
}

MapSpawnSlot *func_0205b38c(MapSpawnSlot *a, MapSpawnMgr *b, PlayerSpawn *c, Map *d, s32 e) {
    Unk02003260A *o;
    a->mPlayerSpawn = c;
    a->mCharacterSpawn = 0;
    a->mUnk_0c = 0;
    a->mEnabled = 1;
    a->mRespawnTimer = 0;
    a->mSpawnId = e;
    a->mUnk_14 = 0;
    a->mCharacter.mUnk_00 = 0;
    if (func_0205b5fc(a, d, c->mX, c->mZ) == 0) {
        return a;
    }
    o = func_0205a898(a, (Unk02040018E *) d, e);
    if (o != 0) {
        if (c->mScriptId != 0) {
            func_02002770(data_020f1884, o, c->mScriptId);
        }
        a->mUnk_16 = 0;
        a->mScriptId = c->mScriptId;
    }
    return a;
}

MapSpawnSlot *func_0205b184(MapSpawnSlot *a, MapSpawnMgr *b, CharacterSpawn *c, Map *d, s32 e) {
    Unk02003260A *o;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 f;
    a->mPlayerSpawn = 0;
    a->mCharacterSpawn = c;
    a->mUnk_0c = 0;
    a->mEnabled = 1;
    a->mRespawnTimer = 0;
    a->mSpawnId = e;
    a->mUnk_14 = 0;
    a->mCharacter.mUnk_00 = 0;
    if (func_0205b5fc(a, d, c->mX, c->mZ) == 0) {
        return a;
    }
    o = 0;
    if (c->mPlayerId != 0) {
        o = func_0205a898(a, (Unk02040018E *) d, e);
    } else {
        v1 = 0;
        v2 = 0;
        v3 = 0;
        v4 = 0;
        if (gMissionState != 0) {
            if (CheckCondition(gMissionState, &c->mFirstCondition) != 0) {
                v4 = 1;
            }
        }
        if (v4 != 0) {
            if (CheckCondition(gMissionState, &c->mSecondCondition) != 0) {
                v3 = 1;
            }
        }
        if (v3 != 0) {
            if (CheckCondition(gMissionState, &c->mThirdCondition) != 0) {
                v2 = 1;
            }
        }
        if (v2 != 0) {
            if (CheckCondition(gMissionState, &c->mFourthCondition) != 0) {
                v1 = 1;
            }
        }
        if (v1 != 0) {
            if (c->mPokemonId != 0) {
                o = func_0205ae30(a, c->mPokemonId, c->mX, c->mZ, c->mHeadingDegrees, (Unk02040018E *) d, e,
                                  (c->mFlags & 1) != 0 ? 1 : 0, 0);
                if (o != 0) {
                    if ((c->mFlags & 2) != 0) {
                        o->mUnk_418 |= 0x80000;
                    }
                    if ((c->mFlags & 8) != 0) {
                        o->mUnk_418 |= 0x1000000;
                    }
                    if ((c->mFlags & 4) != 0) {
                        o->mUnk_2fc.mDisabled = 1;
                    }
                    if ((c->mFlags & 0x100) != 0) {
                        o->mUnk_418 |= 0x200000;
                    }
                    if ((c->mFlags & 0x10) != 0) {
                        ((UnkStruct_020346f0 *) o)->SetIgnoresHomeArea(0);
                    } else if ((c->mFlags & 0x20) != 0) {
                        ((UnkStruct_020346f0 *) o)->SetIgnoresHomeArea(1);
                    }
                }
            } else if (c->mYakumonoId != 0) {
                o = func_0205af0c(a, c->mYakumonoId, c->mX, c->mZ, (Unk02040018E *) d, e, b);
            } else if (c->mItemId != 0) {
                o = func_0205abc8(a, c->mItemId, c->mX, c->mZ, (Unk02040018E *) d, e);
            }
        }
    }
    if (o != 0) {
        if (c->mUnk_08 != 0) {
            o->mUnk_478 = c->mUnk_08;
        }
        f = func_0201ad40(gMissionData, o);
        if (f == 0) {
            f = c->mScriptId;
        }
        if (f > 0) {
            func_02002770(data_020f1884, o, f);
        }
        a->mUnk_16 = c->mUnk_08;
        a->mScriptId = f;
    }
    return a;
}

void *func_0205b154(MapSpawnSlot *t) {
    Unk02003260A *o;
    if (IsCharacterHandleValid(&t->mCharacter) != 0) {
        o = IsCharacterHandleValid(&t->mCharacter) != 0 ? t->mCharacter.mUnk_00 : 0;
        if (o != 0) {
            o->vfunc_04();
        }
    }
    return t;
}

Vec3 func_0205b12c(s32 a) {
    return gGameData->mParties[a].mPosition;
}

void func_0205b10c(MapSpawnSlot *a, MapSpawnMgr *b, MapObjectSpawn *c, Map *d, s32 e) {
    b->mUnk_08.mUnk_08[c->mId].mUnk_04 = 1;
    a->mPokemonId = PickGeneListItem(gGeneList, c->mId);
}

Unk02003260A *func_0205afc8(MapSpawnSlot *a, MapSpawnMgr *b, MapObjectSpawn *c, Unk02040018E *d, s32 e) {
    MapObjectSpawnOption *p;
    Unk02003260A *o;
    s32 f;
    s32 n;
    if (a->mPokemonId != 0) {
        n = c->mId;
        f = 0;
        if (b->mUnk_08.mUnk_08[n].mUnk_00 != 0 && b->mUnk_08.mUnk_08[n].mUnk_02 == 0) {
            f = 1;
        }
        if (f != 0) {
            if (a->mUnk_0c != 0) {
                if (CanPickGeneListItem(&b->mUnk_08, n) != 0) {
                    a->mPokemonId = PickGeneListItem(gGeneList, c->mId);
                    if (a->mPokemonId == 0) {
                        return 0;
                    }
                    a->mUnk_0c = 0;
                } else {
                    return 0;
                }
            }
            p = c->mOption;
            if (p != 0) {
                if (p->mUnk_00 != 0) {
                    o = func_0205ae30(a, a->mPokemonId, c->mX, c->mZ, 0, d, e, p->mUnk_00, p->mUnk_02);
                } else if (p->mUnk_01 != 0) {
                    o = func_0205ae30(a, a->mPokemonId, c->mX, c->mZ, 0, d, e, 1, 0);
                } else if (p->mUnk_05 != 0) {
                    o = func_0205ac88(a, a->mPokemonId, c->mX, c->mZ, d, e, p->mUnk_02);
                } else {
                    o = func_0205ae30(a, a->mPokemonId, c->mX, c->mZ, 0, d, e, 0, 0);
                }
            } else {
                o = func_0205ae30(a, a->mPokemonId, c->mX, c->mZ, 0, d, e, 0, 0);
            }
            if (o != 0) {
                n = func_0201ad40(gMissionData, o);
                if (n > 0) {
                    func_02002770(data_020f1884, o, n);
                }
                a->mUnk_16 = 0;
                a->mScriptId = n;
            }
            return o;
        }
    }
    return 0;
}

Unk02003260A *func_0205af0c(MapSpawnSlot *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, MapSpawnMgr *g) {
    Unk02040018R s;
    Unk02003260A *o;
    Unk02092d04K *q;
    if (b != 0) {
        q = FindMapObjectData(gMapObjectRecords, e->mUnk_08, f);
        if (q != 0) {
            if (q->mUnk_04 == 5) {
                return 0;
            }
            if (q->mUnk_08 != -1) {
                func_02058dcc(g, q->mUnk_08);
            }
        }
        s.mUnk_00 = b;
        Vec3 u = func_0205abc8_inline(e, c, d);
        s.mUnk_04.x = u.x;
        s.mUnk_04.y = u.y;
        s.mUnk_04.z = u.z;
        s.mUnk_10 = e->mUnk_08;
        s.mUnk_12 = f;
        o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Yakumono(&s, e);
        SetCharacterHandle(&a->mCharacter, o);
        return o;
    }
    return 0;
}

Unk02003260A *func_0205ae30(MapSpawnSlot *a, s32 b, s32 c, s32 d, s32 e, Unk02040018E *f, s32 g, s32 h, s32 i) {
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    Vec3 u = func_0205abc8_inline(f, c, d);
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = func_0205b654(e);
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = f->mUnk_08;
    s.mUnk_26 = g;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, f);
    if (h == 1) {
        ((UnkStruct_020346f0 *) o)->SetState21();
    } else if (h == 2) {
        ((UnkStruct_020346f0 *) o)->SetState21WithAngle(func_0205b688(i));
    }
    n = o->vfunc_1c();
    if (f->mUnk_1a38 != 0) {
        f->mUnk_1a38[n] = f->mUnk_1a38[n] & 1;
    }
    SetCharacterHandle(&a->mCharacter, o);
    return o;
}

Unk02003260A *func_0205ad54(MapSpawnSlot *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g, s32 h) {
    Vec3 u = func_0205abc8_inline(e, c, d);
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    u.y += h << 9;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = e->mUnk_08;
    s.mUnk_26 = f;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, e);
    if (g == 1) {
        ((UnkStruct_020346f0 *) o)->SetState21WithBit6();
    } else if (g == 2) {
        ((UnkStruct_020346f0 *) o)->SetState21WithBit7();
    }
    n = o->vfunc_1c();
    if (e->mUnk_1a38 != 0) {
        e->mUnk_1a38[n] = e->mUnk_1a38[n] & 1;
    }
    SetCharacterHandle(&a->mCharacter, o);
    return o;
}

Unk02003260A *func_0205ac88(MapSpawnSlot *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f, s32 g) {
    Unk02040018S s;
    Unk02003260A *o;
    s32 n;
    s.mUnk_00 = b;
    s.mUnk_04 = 0;
    s.mUnk_08 = 0;
    Vec3 u = func_0205abc8_inline(e, c, d);
    s.mUnk_0c.x = u.x;
    s.mUnk_0c.y = u.y;
    s.mUnk_0c.z = u.z;
    s.mUnk_18 = 0x3244;
    s.mUnk_1c = 0;
    s.mUnk_20 = 1;
    s.mUnk_24 = e->mUnk_08;
    s.mUnk_26 = f;
    s.mUnk_28 = 1;
    s.mUnk_2c = 0;
    s.mUnk_2a = 0;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&s, e);
    ((UnkStruct_020346f0 *) o)->StartState18WithAngle(func_0205b688(g));
    n = o->vfunc_1c();
    if (e->mUnk_1a38 != 0) {
        e->mUnk_1a38[n] = e->mUnk_1a38[n] & 1;
    }
    SetCharacterHandle(&a->mCharacter, o);
    return o;
}

Unk02003260A *func_0205abc8(MapSpawnSlot *a, s32 b, s32 c, s32 d, Unk02040018E *e, s32 f) {
    Unk02040018R s;
    Unk02003260A *o;
    if (func_02019408(&gGameData->mPlayerRecords[gGameData->mUnk_56e6[gGameData->mLocalPlayerIndex]], b) == 0) {
        return 0;
    }
    s.mUnk_00 = b;
    Vec3 u = func_0205abc8_inline(e, c, d);
    s.mUnk_04.x = u.x;
    s.mUnk_04.y = u.y;
    s.mUnk_04.z = u.z;
    s.mUnk_10 = e->mUnk_08;
    s.mUnk_12 = f;
    o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Item(&s, (Unk02003260C *) e, 0);
    SetCharacterHandle(&a->mCharacter, o);
    return o;
}

Unk02003260A *func_0205a898(MapSpawnSlot *a, Unk02040018E *b, s32 c) {
    s32 v;
    s32 e;
    s32 f;
    s32 g;
    Unk02003260D s;
    PlayerSpawn *h;
    CharacterSpawn *k;
    Unk02003260A *o;
    if (a->mPlayerSpawn != 0) {
        v = 0;
        e = 0;
        f = 0;
        g = 0;
        if (gMissionState != 0) {
            if (CheckCondition(gMissionState, &a->mPlayerSpawn->mFirstCondition) != 0) {
                g = 1;
            }
        }
        if (g != 0) {
            if (CheckCondition(gMissionState, &a->mPlayerSpawn->mSecondCondition) != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            if (CheckCondition(gMissionState, &a->mPlayerSpawn->mThirdCondition) != 0) {
                e = 1;
            }
        }
        if (e != 0) {
            if (CheckCondition(gMissionState, &a->mPlayerSpawn->mFourthCondition) != 0) {
                v = 1;
            }
        }
    } else if (a->mCharacterSpawn != 0) {
        v = 0;
        e = 0;
        f = 0;
        g = 0;
        if (gMissionState != 0) {
            if (CheckCondition(gMissionState, &a->mCharacterSpawn->mFirstCondition) != 0) {
                g = 1;
            }
        }
        if (g != 0) {
            if (CheckCondition(gMissionState, &a->mCharacterSpawn->mSecondCondition) != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            if (CheckCondition(gMissionState, &a->mCharacterSpawn->mThirdCondition) != 0) {
                e = 1;
            }
        }
        if (e != 0) {
            if (CheckCondition(gMissionState, &a->mCharacterSpawn->mFourthCondition) != 0) {
                v = 1;
            }
        }
    } else {
        v = 0;
    }
    if (IsCharacterHandleValid(&a->mCharacter) == 0) {
        if (v != 0) {
            g = 0;
            if (a->mCharacterSpawn != 0) {
                g = a->mCharacterSpawn->mFlags;
            }
            s.mUnk_04 = 2;
            s.mUnk_08 = 0;
            __clear(&s.mUnk_30, 12);
            s.mUnk_0c = s.mUnk_30;
            s.mUnk_00 = -1;
            s.mUnk_2a = -1;
            s.mUnk_2c = c;
            if (a->mPlayerSpawn != 0) {
                s.mUnk_28 = a->mPlayerSpawn->mPlayerId;
                h = a->mPlayerSpawn;
                Vec3 u = func_0205a898_inline(b, h->mX, h->mZ);
                s.mUnk_18.x = u.x;
                s.mUnk_18.y = u.y;
                s.mUnk_18.z = u.z;
            } else if (a->mCharacterSpawn != 0) {
                s.mUnk_28 = a->mCharacterSpawn->mPlayerId;
                k = a->mCharacterSpawn;
                Vec3 u = func_0205a898_inline(b, k->mX, k->mZ);
                s.mUnk_18.x = u.x;
                s.mUnk_18.y = u.y;
                s.mUnk_18.z = u.z;
            } else {
                s.mUnk_28 = 1;
                s.mUnk_18.z = 0;
                s.mUnk_18.y = 0;
                s.mUnk_18.x = 0;
            }
            f = 0;
            if (a->mPlayerSpawn != 0) {
                f = a->mPlayerSpawn->mHeadingDegrees;
            } else if (a->mCharacterSpawn != 0) {
                f = a->mCharacterSpawn->mHeadingDegrees;
            }
            s.mUnk_24 = func_0205b654(f);
            if ((g & 0x80) != 0) {
                s.mUnk_08 = 2;
            }
            o = (Unk02003260A *) new (func_020038b0(data_020f1884)) Player(&s, (Unk02003260C *) b);
            if (a->mCharacterSpawn != 0 && a->mCharacterSpawn->mUnk_08 != 0) {
                o->mUnk_478 = a->mCharacterSpawn->mUnk_08;
            }
            f = func_0201ad40(gMissionData, o);
            if (f == 0) {
                if (a->mPlayerSpawn != 0) {
                    f = a->mPlayerSpawn->mScriptId;
                }
                if (a->mCharacterSpawn != 0) {
                    f = a->mCharacterSpawn->mScriptId;
                }
            }
            if (f > 0) {
                func_02002770(data_020f1884, o, f);
            }
            if ((g & 4) != 0) {
                o->mUnk_2fc.mDisabled = 1;
            }
            if ((g & 0x100) != 0) {
                o->mUnk_418 |= 0x200000;
            }
            if ((g & 0x40) != 0) {
                ((UnkStruct_02007bc4 *) o)->func_0200820c(0);
            }
            a->mUnk_16 = o->mUnk_478;
            a->mScriptId = f;
            SetCharacterHandle(&a->mCharacter, o);
            func_02003810(data_020f1884, o);
            return o;
        }
    } else if (v == 0) {
        if (IsCharacterHandleValid(&a->mCharacter) != 0) {
            o = IsCharacterHandleValid(&a->mCharacter) != 0 ? a->mCharacter.mUnk_00 : 0;
            if (o->vfunc_34() == -1) {
                o = IsCharacterHandleValid(&a->mCharacter) != 0 ? a->mCharacter.mUnk_00 : 0;
                if (o != 0) {
                    o->vfunc_04();
                }
                SetCharacterHandle(&a->mCharacter, 0);
            }
        }
    }
    return 0;
}

#pragma thumb off
