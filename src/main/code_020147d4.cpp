#include "main/code_020147d4.h"
#include "main/code_0201dba4.h"
#include "main/code_020184c8.h"
#include "main/code_0201950c.h"
#include "main/code_0206fd84.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_02053f70.h"
#include "main/code_02000dd8.h"
#include "main/code_02007bc4.h"
#include "main/code_02008c90.h"
#include "main/code_02015cb4.h"
#include "main/code_02017a30.h"
#include "main/code_02017b34.h"
#include "main/code_02017fd0.h"
#include "main/code_0201800c.h"
#include "types.h"
#include "main/code_0201a654.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201a5c8.h"
#include "main/code_02019218.h"
#include "code_020cf3b4.h"
#include "main/code_020b12fc.h"
#include "main/code_020029a8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020179d8.h"
#include "cpu_copy_fill_2.h"
#include "file_archive_access_7.h"
#include "main/code_02002e6c.h"
#include "main/code_0201b854.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a2fb4.h"
#include "main/code_0200f410.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline u32 func_020147d4_inline(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

static inline s32 func_020147d4_inline2(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

s32 func_02015c08(Party *party) {
    enum Unk02015c08A { Unk02015c08A_0 };
    Vec3 origin = party->mPosition;
    s32 count = party->mMemberCount;
    s32 i = 1;
    Unk02015c08A v1 = (Unk02015c08A) origin.x;
    Unk02015c08A v2 = (Unk02015c08A) origin.y;
    Unk02015c08A v3 = (Unk02015c08A) origin.z;
    for (; i < count; i++) {
        if (party->mMembers[i].mRecalled == 0) {
            UnkStruct_02007bc4 *o = GetMemberCharacter(party, i);
            if (o != 0) {
                Vec3 w;
                Vec3 q;
                Vec3 *p;
                w.x = (s32) v1;
                w.y = (s32) v2;
                w.z = (s32) v3;
                p = o->vfunc_130();
                q.x = p->x;
                q.y = p->y;
                q.z = p->z;
                func_020b141c(&w, &q);
                if (func_020b126c(&w) >= 0x1000) {
                    if (o->mUnk_464 == 0) {
                        return TRUE;
                    }
                    if (o->vfunc_b0() == 0) {
                        return FALSE;
                    }
                }
            }
        }
    }
    return TRUE;
}

void RecallFollowers(Party *party, s32 plainOnly) {
    u32 i;
    if (plainOnly != 0) {
        for (i = 1; i < party->mMemberCount; i++) {
            s32 r = 0;
            u32 k = i * 0x68;
            u8 *e = (u8 *) party + k;
            s32 s = *(s32 *) (e + 0x24);
            if (s == 1 && *(u16 *) (e + 0x32) == 0xff00) {
                r = 1;
            }
            if (r != 0) {
                s = 0;
            } else if (s == 1 && *(u16 *) (e + 0x32) == 0xff02) {
                s = 0;
            } else if (s == 1 && *(e + 0x89) == 0) {
                s = 1;
            } else {
                s = 0;
            }
            if (s != 0) {
                func_02017ce8((PartyMember *) ((u8 *) party + 0x24 + k));
            }
        }
    } else {
        for (i = 1; i < party->mMemberCount; i++) {
            func_02017ce8(&party->mMembers[i]);
        }
    }
}

void StartFollowerRunsToPosition(Party *party, s32 paceByDistance) {
    Vec3 target = party->mPosition;
    u32 i;
    if (paceByDistance != 0) {
        for (i = 1; i < party->mMemberCount; i++) {
            if (party->mMembers[i].mRecalled == 0) {
                UnkStruct_02007bc4 *o = GetMemberCharacter(party, i);
                if (o != 0) {
                    Vec3 w;
                    Vec3 q;
                    Vec3 *p;
                    s32 t;
                    w.x = target.x;
                    w.y = target.y;
                    w.z = target.z;
                    p = o->vfunc_130();
                    q.x = p->x;
                    q.y = p->y;
                    q.z = p->z;
                    func_020b141c(&w, &q);
                    w.y = 0;
                    if (func_020b126c(&w) < 0x2000) {
                        t = 0;
                    } else {
                        t = func_020b126c(&w) / 30;
                    }
                    func_02002a50(data_020f1884, o, &target, t);
                }
            }
        }
    } else {
        for (i = 1; i < party->mMemberCount; i++) {
            if (party->mMembers[i].mRecalled == 0) {
                UnkStruct_02007bc4 *o = GetMemberCharacter(party, i);
                if (o != 0) {
                    func_02002af4(data_020f1884, o, &target);
                }
            }
        }
    }
}

void ReturnRecalledFollowers(Party *party) {
    s32 anyReturned = 0;
    Vec3 leaderPos;
    u32 i;
    UnkStruct_02007bc4 *leader = GetMemberCharacter(party, 0);
    Vec3 *p;
    if (leader != 0) {
        p = leader->vfunc_130();
        leaderPos.x = p->x;
        leaderPos.y = p->y;
        leaderPos.z = p->z;
    } else {
        p = &party->mPosition;
        leaderPos.x = p->x;
        leaderPos.y = p->y;
        leaderPos.z = p->z;
    }
    for (i = 1; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mRecalled != 0) {
            func_02017c34(&party->mMembers[i], &leaderPos);
            anyReturned = 1;
        }
    }
    if (anyReturned != 0) {
        ResetTrail(party);
        party->mStillFrames = 600;
    }
}

void UpdateParty(Party *party) {
    s32 count = party->mMemberCount;
    if (count > 0) {
        s32 i;
        s32 x;
        s32 y;
        s32 z;
        s32 cellX;
        s32 cellY;
        s32 cellZ;
        Vec3 *p;
        TrailPoint *e;
        UpdateFollowSpacing(party);
        for (i = 0; i < count; i++) {
            func_02017e9c(&party->mMembers[i]);
        }
        if (GetTrailLength(party) < 1) {
            p = &party->mPosition;
            x = p->x;
            y = p->y;
            z = p->z;
        } else {
            s32 k;
            i = 0;
            if (GetTrailLength(party) <= 0) {
                i = GetTrailLength(party) - 1;
            }
            k = party->mTrailHeadIndex - i;
            if (k < 0) {
                k += 64;
            }
            e = &party->mTrail[k];
            p = &e->mPosition;
            x = p->x;
            y = p->y;
            z = p->z;
        }
        cellX = x >> 9;
        cellY = y >> 9;
        cellZ = z >> 9;
        if (cellX != party->mUnk_9ec || cellY != party->mUnk_9f0 || cellZ != party->mUnk_9f4) {
            party->mUnk_9ec = cellX;
            party->mUnk_9f0 = cellY;
            party->mUnk_9f4 = cellZ;
            party->mStillFrames = 0;
        } else {
            party->mStillFrames++;
        }
        party->mUnk_9e4++;
        UpdateTrailTargets(party);
    }
}

void SetMenuStatus(Party *party) {
    GameData *game = gGameData;
    func_02070884(data_020f4724, (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mHp);
    game = gGameData;
    func_02070878(data_020f4724, (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mHpMax);
    if (FindPartnerIndex(party) != -1) {
        game = gGameData;
        func_0207082c(data_020f4724, (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mPartnerGauge);
        game = gGameData;
        func_02070820(data_020f4724,
                      (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mPartnerGaugeFraction);
        game = gGameData;
        func_02070814(data_020f4724, (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mPartnerGaugeMax);
    } else {
        func_0207082c(data_020f4724, 0);
        func_02070820(data_020f4724, 0);
        func_02070814(data_020f4724, 0);
    }
}

void ModeBase::func_v98(SaveData *b) {}

void ModeMgr::func_v98(SaveData *b) {
    if (mUnk_00064 != 0) {
        mUnk_00064->func_v98(b);
    }
}

void BuildSaveData(GameData *game, SaveData *save) {
    MI_CpuFill8(save, 0, 0x30d4);
    InitSaveData(save);
    data_020f18c8->vfunc_98(save);
    SaveParty(game->mParties, save);
    SavePlayerRecord(game->mPlayerRecords, save);
    func_0201a6cc(gPlayStats, save);
}

void func_0201579c(GameData *game, GameData *destination) {
    MI_CpuCopy8(game, destination, 0x260c);
    destination->mUnk_0004 = func_02000ec0();
}

void SetCommonData(GameData *game, GameData *source) {
    game->mUnk_0000 = source->mUnk_0000;
    game->mUnk_0001 = source->mUnk_0001;
    game->mUnk_0002 = source->mUnk_0002;
    game->mUnk_0003 = source->mUnk_0003;
    game->mUnk_0004 = source->mUnk_0004;
    game->mUnk_0008 = source->mUnk_0008;
    game->mUnk_0009 = source->mUnk_0009;
    game->mDeliveryFlags = source->mDeliveryFlags;
    game->mUnk_000c = source->mUnk_000c;
    game->mUnk_000d = source->mUnk_000d;
    game->mUnk_000e = source->mUnk_000e;
    game->mUnk_000f = source->mUnk_000f;
    game->mUnk_0010 = source->mUnk_0010;
    game->mUnk_0014 = source->mUnk_0014;
    game->mDeliveryMissions = source->mDeliveryMissions;
    LoadDeliveryMissions();
    func_0201a7d8(gMissionData);
}

s32 RegisterDeliveryMission(GameData *game, Unk020155c8 *file) {
    u8 *p = (u8 *) file + file->mUnk_10;
    u32 n = file->mUnk_14;
    TextFile *q = (TextFile *) ((u8 *) file + file->mUnk_18);
    DataFile d;
    DeliveryMission *v1;
    DeliveryMission *entry;
    char v2[12];
    u16 *r;
    u16 *s;
    s32 number;
    u32 i;
    s32 wasUsed;
    ClearDataFile(&d);
    LoadDataFileData(&d, p, n);
    v1 = (DeliveryMission *) FindDataFileEntry(&d, gScenarioSectionName);
    func_020d59ac(v2, func_020d579c((char *) v1, 0x30));
    number = 0;
    for (i = 0; i < 10; i++) {
        s32 c = (s8) v2[i];
        if (c < 48 || c > 57) {
            break;
        }
        number = number * 10 + (c - 48);
    }
    if (number - 1 >= 0 && number - 1 < 7) {
        entry = &game->mDeliveryMissions.mUnk_00[number - 1];
        if (entry->mUnk_000 != 0) {
            wasUsed = 1;
        } else {
            wasUsed = 0;
        }
        MI_CpuCopy8(v1, entry, 100);
        r = entry->mUnk_06c;
        if (v1->mUnk_050 != 0) {
            entry->mUnk_064 = r - entry->mUnk_06c;
            s = GetTextFileEntry(gMessageTextMgr, q, v1->mUnk_050);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            entry->mUnk_064 = 0;
        }
        if (v1->mUnk_054 != 0) {
            entry->mUnk_066 = r - entry->mUnk_06c;
            s = GetTextFileEntry(gMessageTextMgr, q, v1->mUnk_054);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            entry->mUnk_066 = 0;
        }
        if (v1->mUnk_060 != 0) {
            entry->mUnk_068 = r - entry->mUnk_06c;
            s = GetTextFileEntry(gMessageTextMgr, q, v1->mUnk_060);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            entry->mUnk_068 = 0;
        }
        if (wasUsed == 0) {
            SetDeliveryMissionNew(game, number + 0x1038, 1);
        }
    }
    return number - 1;
}

void GameData::ClearDeliveryMission(s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            MI_CpuFill8(&mDeliveryMissions.mUnk_00[slot], 0, 0x56c);
        }
    }
}

s32 IsDeliveryMissionUnlocked(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        if (missionId == DELIVERY_MISSION_FIRST_ID) {
            return func_02015244(game);
        }
        return HasDeliveryUnlockBit(game, missionId);
    }
    return FALSE;
}

s32 IsDeliveryMissionNew(GameData *game, s32 missionId) {
    if (IsDeliveryMissionUnlocked(game, missionId) == 0) {
        return FALSE;
    }
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if ((game->mDeliveryFlags & (1 << slot)) > 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

void SetDeliveryMissionNew(GameData *game, s32 missionId, s32 isNew) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if (isNew != 0) {
                game->mDeliveryFlags |= 1 << slot;
            } else {
                game->mDeliveryFlags &= ~(1 << slot);
            }
        }
    }
}

s32 HasDeliveryUnlockBit(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if ((game->mDeliveryFlags & (1 << (slot + 8))) > 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

void UnlockDeliveryMission(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            game->mDeliveryFlags |= 1 << (slot + 8);
        }
    }
}

u16 *func_02015408(GameData *a, s32 b) {
    s32 d;
    if (IsDeliveryMissionUnlocked(a, b) == 0) {
        return NULL;
    }
    d = b - DELIVERY_MISSION_FIRST_ID;
    if (d < 0 || d >= 7) {
        return NULL;
    }
    return &a->mDeliveryMissions.mUnk_00[d].mUnk_06c[a->mDeliveryMissions.mUnk_00[d].mUnk_064];
}

u16 *func_020153c4(GameData *a, s32 b) {
    s32 d;
    if (IsDeliveryMissionUnlocked(a, b) == 0) {
        return NULL;
    }
    d = b - DELIVERY_MISSION_FIRST_ID;
    if (d < 0 || d >= 7) {
        return NULL;
    }
    return &a->mDeliveryMissions.mUnk_00[d].mUnk_06c[a->mDeliveryMissions.mUnk_00[d].mUnk_066];
}

u16 *func_02015380(GameData *a, s32 b) {
    s32 d;
    if (IsDeliveryMissionUnlocked(a, b) == 0) {
        return NULL;
    }
    d = b - DELIVERY_MISSION_FIRST_ID;
    if (d < 0 || d >= 7) {
        return NULL;
    }
    return &a->mDeliveryMissions.mUnk_00[d].mUnk_06c[a->mDeliveryMissions.mUnk_00[d].mUnk_068];
}

u32 func_02015348(GameData *a, s32 b) {
    s32 d;
    if (IsDeliveryMissionUnlocked(a, b) == 0) {
        return 0;
    }
    d = b - DELIVERY_MISSION_FIRST_ID;
    if (d < 0 || d >= 7) {
        return 0;
    }
    return a->mDeliveryMissions.mUnk_00[d].mUnk_058;
}

s32 func_02015338(GameData *a) {
    return (a->mUnk_0009 & 1) > 0 ? TRUE : FALSE;
}

void func_02015320(GameData *a, s32 b) {
    if (b != 0) {
        a->mUnk_0009 |= 1;
    } else {
        a->mUnk_0009 &= ~1;
    }
}

s32 func_0201530c(GameData *a) {
    if ((a->mUnk_0009 & 2) > 0) {
        return TRUE;
    }
    return FALSE;
}

void func_020152f4(GameData *a, s32 b) {
    if (b != 0) {
        a->mUnk_0009 |= 2;
    } else {
        a->mUnk_0009 &= ~2;
    }
}

void func_020152dc(GameData *a, u32 *b, s32 *c, u32 *d, s32 *e) {
    *b = a->mUnk_000c;
    *c = a->mUnk_000d;
    *d = a->mUnk_000e;
    *e = a->mUnk_000f;
}

void func_020152d4(GameData *a) {
    a->mUnk_0008 = 0;
}

void func_0201529c(GameData *a) {
    s32 v[4];
    a->mUnk_0008 = 1;
    if (GetDate(v) == 0) {
        a->mUnk_000c = v[0];
        a->mUnk_000d = v[1];
        a->mUnk_000e = v[2];
        a->mUnk_000f = v[3];
    } else {
        a->mUnk_000c = 0;
        a->mUnk_000d = 1;
        a->mUnk_000e = 1;
        a->mUnk_000f = 0;
    }
}

void func_02015294(GameData *a) {
    a->mUnk_0008 = 2;
}

s32 func_02015280(GameData *a) {
    s32 r = 1;
    u8 s = a->mUnk_0008;
    if (s != 0 && s != 3) {
        r = 0;
    }
    return r;
}

s32 func_02015270(GameData *a) {
    if (a->mUnk_0008 == 1) {
        return TRUE;
    }
    return FALSE;
}

s32 func_02015260(GameData *a) {
    if (a->mUnk_0008 == 2) {
        return TRUE;
    }
    return FALSE;
}

void func_02015254(GameData *a) {
    if (a->mUnk_0008 == 0) {
        a->mUnk_0008 = 3;
    }
}

s32 func_02015244(GameData *a) {
    if (a->mUnk_0008 != 0) {
        return TRUE;
    }
    return FALSE;
}

void GameData::SetupForMission(s32 missionId) {
    Unk02014de0A blank;
    SaveData *save = new SaveData;
    SaveData *current = GetSaveData(gGameData);
    s32 i;
    s32 j;
    save->mUnk_0000 = current->mUnk_0000;
    save->mUnk_0001 = current->mUnk_0001;
    save->mUnk_0002 = current->mUnk_0002;
    save->mUnk_0003 = current->mUnk_0003;
    save->mUnk_0004 = current->mUnk_0004;
    save->mUnk_0008 = current->mUnk_0008;
    save->mUnk_000c = current->mUnk_000c;
    save->mUnk_000e = current->mUnk_000e;
    save->mUnk_0030 = current->mUnk_0030;
    save->mUnk_0430 = current->mUnk_0430;
    save->mUnk_061c = current->mUnk_061c;
    save->mUnk_0641 = current->mUnk_0641;
    save->mUnk_0642 = current->mUnk_0642;
    save->mUnk_0644 = current->mUnk_0644;
    save->mUnk_0646 = current->mUnk_0646;
    save->mUnk_0648 = current->mUnk_0648;
    save->mUnk_0649 = current->mUnk_0649;
    save->mUnk_064a = current->mUnk_064a;
    save->mUnk_064b = current->mUnk_064b;
    save->mUnk_064c = current->mUnk_064c;
    save->mUnk_0650 = current->mUnk_0650;
    save->mUnk_0654 = current->mUnk_0654;
    save->mUnk_072a = current->mUnk_072a;
    save->mUnk_07bc = current->mUnk_07bc;
    save->mUnk_0cb8 = current->mUnk_0cb8;
    save->mUnk_0cbc = current->mUnk_0cbc;
    save->mUnk_0ec4 = current->mUnk_0ec4;
    save->mUnk_14e0 = current->mUnk_14e0;
    save->mUnk_150c = current->mUnk_150c;
    save->mUnk_151c = current->mUnk_151c;
    save->mUnk_1644 = current->mUnk_1644;
    save->mUnk_1e48 = current->mUnk_1e48;
    save->mUnk_14e0.mUnk_00 = 0;
    save->mUnk_150c.mUnk_00 = 0;
    save->mUnk_1644.mUnk_000 = 0;
    save->mUnk_1e48.mUnk_0000 = 0;
    save->mUnk_0646 = 999;
    save->mUnk_0648 = 0;
    save->mUnk_0649 = 0;
    __clear(&blank, 12);
    save->mUnk_0ec4.mUnk_000 = 1;
    save->mUnk_0ec4.mUnk_002 = 1;
    save->mUnk_0ec4.mUnk_01c = 1;
    save->mUnk_0ec4.mUnk_01d = 0;
    save->mUnk_0ec4.mUnk_054 = 0;
    save->mUnk_0ec4.mUnk_056 = 0;
    save->mUnk_0ec4.mUnk_058 = 0;
    save->mUnk_0ec4.mUnk_024 = 1;
    save->mUnk_0ec4.mUnk_028 = 0;
    __clear(blank.mUnk_0c, 12);
    save->mUnk_0ec4.mUnk_02c = blank.mUnk_0c[0];
    save->mUnk_0ec4.mUnk_02e = blank.mUnk_0c[1];
    save->mUnk_0ec4.mUnk_030 = blank.mUnk_0c[2];
    save->mUnk_0ec4.mUnk_032 = blank.mUnk_0c[3];
    save->mUnk_0ec4.mUnk_034 = blank.mUnk_0c[4];
    save->mUnk_0ec4.mUnk_036 = blank.mUnk_0c[5];
    save->mUnk_0ec4.mUnk_020 = 0;
    save->mUnk_0ec4.mUnk_038 = blank.mUnk_00;
    save->mUnk_0ec4.mUnk_03c = blank.mUnk_04;
    save->mUnk_0ec4.mUnk_040 = blank.mUnk_08;
    save->mUnk_0ec4.mUnk_044 = 0;
    save->mUnk_0ec4.mUnk_048 = save->mUnk_000c == 0 ? 1 : 2;
    save->mUnk_0ec4.mUnk_002++;
    save->mUnk_0ec4.mUnk_05c = 0;
    save->mUnk_0ec4.mUnk_05d = 0;
    save->mUnk_0ec4.mUnk_094 = 0;
    save->mUnk_0ec4.mUnk_096 = 0xff00;
    save->mUnk_0ec4.mUnk_098 = 0;
    save->mUnk_0ec4.mUnk_090 = 0;
    save->mUnk_0ec4.mUnk_091 = 0;
    {
        s32 v = 0;
        if (save->mUnk_000c == 0) {
            v = 0xc1;
        } else if (save->mUnk_000c == 1) {
            v = 0xbf;
        }
        save->mUnk_0ec4.mUnk_060 = v;
    }
    save->mUnk_0ec4.mUnk_064 = 1;
    save->mUnk_0ec4.mUnk_068 = 0;
    save->mUnk_0ec4.mUnk_06c = blank.mUnk_00;
    save->mUnk_0ec4.mUnk_070 = blank.mUnk_04;
    save->mUnk_0ec4.mUnk_074 = blank.mUnk_08;
    save->mUnk_0ec4.mUnk_078 = 0;
    save->mUnk_0ec4.mUnk_07c = 0;
    save->mUnk_0ec4.mUnk_080 = 0;
    save->mUnk_0ec4.mUnk_084 = -1;
    save->mUnk_0ec4.mUnk_086 = -1;
    save->mUnk_0ec4.mUnk_088 = 0;
    save->mUnk_0ec4.mUnk_08c = 0;
    save->mUnk_151c.mUnk_00 = 1;
    save->mUnk_151c.mUnk_04 = missionId;
    save->mUnk_151c.mUnk_08 = 0;
    save->mUnk_151c.mUnk_10 = 0;
    save->mUnk_151c.mUnk_11 = 0;
    save->mUnk_151c.mUnk_0c = 0;
    save->mUnk_151c.mUnk_14 = 0;
    save->mUnk_151c.mUnk_18 = 0;
    save->mUnk_151c.mUnk_1c = 0;
    save->mUnk_151c.mUnk_20 = 0;
    save->mUnk_151c.mUnk_24 = 0;
    j = 0;
    for (i = 0; i < 32; i++) {
        save->mUnk_151c.mUnk_28[i] = j;
    }
    for (j = 0; j < 32; j++) {
        save->mUnk_151c.mUnk_a8[j] = 0;
    }
    ApplySaveData(this, save);
    ::operator delete(save);
}

s32 IsExcludedVariable(u32 variableId) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (variableId == gExcludedVariableIds[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void CopyProgressToSaveData(GameData *game, SaveData *save) {
    SaveData *built = new SaveData;
    s32 i;
    s32 j;
    BuildSaveData(game, built);
    for (i = 0; i < 0x100; i++) {
        if (IsExcludedVariable(i) == 0) {
            save->mUnk_0030.mUnk_00[i] = built->mUnk_0030.mUnk_00[i];
        }
    }
    for (i = 0; i < 0x7b; i++) {
        save->mUnk_0430.mUnk_00[i] = built->mUnk_0430.mUnk_00[i];
    }
    for (j = 0; j < 0x25; j++) {
        save->mUnk_061c.mUnk_00[j] = built->mUnk_061c.mUnk_00[j];
    }
    save->mUnk_0641 = built->mUnk_0641;
    save->mUnk_0642 = built->mUnk_0642;
    save->mUnk_0644 = built->mUnk_0644;
    save->mUnk_064a = built->mUnk_064a;
    save->mUnk_064b = built->mUnk_064b;
    save->mUnk_064c = built->mUnk_064c;
    save->mUnk_0650 = built->mUnk_0650;
    for (j = 0; j < 0xd6; j++) {
        save->mUnk_0654.mUnk_00[j] = built->mUnk_0654.mUnk_00[j];
    }
    for (j = 0; j < 0x90; j++) {
        save->mUnk_072a.mUnk_00[j] = built->mUnk_072a.mUnk_00[j];
    }
    save->mUnk_07bc.mUnk_000 = built->mUnk_07bc.mUnk_000;
    save->mUnk_07bc.mUnk_004 = built->mUnk_07bc.mUnk_004;
    save->mUnk_07bc.mUnk_0b0 = built->mUnk_07bc.mUnk_0b0;
    save->mUnk_07bc.mUnk_0fc = built->mUnk_07bc.mUnk_0fc;
    save->mUnk_07bc.mUnk_454 = built->mUnk_07bc.mUnk_454;
    save->mUnk_07bc.mUnk_4c8 = built->mUnk_07bc.mUnk_4c8;
    for (i = 0; i < 65; i++) {
        save->mUnk_0cbc.mUnk_000[i].mUnk_00 = built->mUnk_0cbc.mUnk_000[i].mUnk_00;
        save->mUnk_0cbc.mUnk_000[i].mUnk_01 = built->mUnk_0cbc.mUnk_000[i].mUnk_01;
        save->mUnk_0cbc.mUnk_000[i].mUnk_04 = built->mUnk_0cbc.mUnk_000[i].mUnk_04;
    }
    ::operator delete(built);
}

void ResetPendingCount(GameData *a) {
    a->mPendingCount = 0;
}

void GameData::AddPendingCountToStat() {
    if (GetStat(gPlayStats, 0x11000013) != 0) {
        AddStat(gPlayStats, 0x11000007, mPendingCount);
    }
}

void IncrementPendingCount(GameData *a) {
    a->mPendingCount++;
}

void NopTrailPointConstructor(void *a) {}

Party *ConstructParty(Party *party) {
    PartyMember *member = party->mMembers;
    do {
        member->mCharacter.mUnk_00 = 0;
        member->mTrailTarget.mPoint = 0;
        member->mTrailTarget.mHasPosition = 0;
        member->mTrailTarget.mHeadDistance = 0;
        member->mTrailTarget.mPosition.z = 0;
        member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z;
        member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y;
        ResetPartyMember((Unk02017fd0 *) member);
        member++;
    } while (member != &party->mMembers[24]);
    __cxa_vec_ctor((u8 *) party->mTrail, 0x40, 0x24, NopTrailPointConstructor, NopTrailPointDestructor);
    return party;
}

GameData *GameData::Init() {
    CompressibleFile f;
    DataFile d;
    PlayerRecord *p;
    Party *q;
    s32 i;
    s32 j;
    s32 k;
    u32 s;
    void *t;
    mUnk_56e0 = 0;
    p = mPlayerRecords;
    p->mPlayerKind = 0;
    p->mExperience = 0;
    p->mRank = 1;
    p->mLevel = 1;
    p->mUnk_9e2 = 1;
    p->mHp = 1;
    p->mUnk_9e6 = 100;
    p->mUnk_9e8 = 100;
    p->mUnk_9ea = 1;
    p->mHpMax = 1;
    p->mUnk_9ee = 2;
    p->mName = 0;
    for (i = 0; i < 0x100; i++) {
        p->mVariables[i] = 0;
    }
    for (j = 0; j < 0x7b; j++) {
        p->mUnk_424[j] = 0;
    }
    for (k = 0; k < 0x25; k++) {
        p->mUnk_610[k] = 0;
    }
    for (j = 0; j < 0xd6; j++) {
        p->mUnk_635[j] = 0;
    }
    for (k = 0; k < 0x31; k++) {
        p->mUnk_70b[k] = 0;
    }
    q = mParties;
    __cxa_vec_ctor((u8 *) q, 1, 0x1340, (void (*)(void *)) ConstructParty, (void (*)(void *)) DestructParty);
    InitParty(q, 0);
    func_0201802c(mUnk_7450);
    gGameData = this;
    mUnk_7440 = 0;
    mUnk_56e1 = 2;
    InitAndOpenFile(&f, gGlobalCsvName);
    mGlobalFile = func_020b20e8(func_020147d4_inline(&f, 1));
    ReadFileData(&f, mGlobalFile, 0);
    DC_FlushRange(mGlobalFile, GetFileDataSize(&f));
    s = GetFileDataSize(&f);
    t = mGlobalFile;
    ClearDataFile(&d);
    LoadDataFileData(&d, t, s);
    mRankTable = FindDataFileEntry(&d, gRankSectionName);
    mRankMax = *(u16 *) FindDataFileEntry(&d, gRankMaxSectionName);
    mLevelTable = (LevelRow *) FindDataFileEntry(&d, gLevelSectionName);
    mLevelMax = *(u16 *) FindDataFileEntry(&d, gLevelMaxSectionName);
    if (func_020147d4_inline2(&f)) {
        FS_CloseFile(&f);
    }
    ResetPendingCount(this);
    InitCommonData(this);
    SetupNewGame();
    return this;
}

GameData *GameData::Release() {
    gGameData = NULL;
    ::operator delete(mGlobalFile);
    __cxa_vec_cleanup((u8 *) mParties, 1, 0x1340, (void (*)(void *)) DestructParty);
    return this;
}

void NopTrailPointDestructor(void *a) {}

Party *DestructParty(Party *party) {
    __cxa_vec_cleanup((u8 *) party->mTrail, 0x40, 0x24, NopTrailPointDestructor);
    return party;
}

s32 func_02014908(LevelRow *a) {
    return a->mUnk_06 * 43 / 100;
}

s32 GameData::func_020148d4() {
    if (mUnk_7440 == 0) {
        return FALSE;
    }
    if (GetStat(gPlayStats, 0x11000013) == 0) {
        return TRUE;
    }
    return FALSE;
}

PlayerData *LoadPlayerData(PlayerData *a) {
    CompressibleFile f;
    DataFile d;
    CompressibleFile h;
    DataFile g;
    gPlayerData = a;
    InitAndOpenFile(&f, gPlayerCsvName);
    a->mPlayerFile = func_020b20e8(func_020147d4_inline(&f, 1));
    ReadFileData(&f, a->mPlayerFile, 0);
    DC_FlushRange(a->mPlayerFile, GetFileDataSize(&f));
    {
        u32 s = GetFileDataSize(&f);
        void *p = a->mPlayerFile;
        ClearDataFile(&d);
        LoadDataFileData(&d, p, s);
    }
    a->mCharacterTable = FindDataFileEntry(&d, gCharacterSectionName);
    if (func_020147d4_inline2(&f)) {
        FS_CloseFile(&f);
    }
    InitAndOpenFile(&h, gMyCharCsvName);
    a->mMyCharFile = func_020b20e8(func_020147d4_inline(&h, 1));
    ReadFileData(&h, a->mMyCharFile, 0);
    DC_FlushRange(a->mMyCharFile, GetFileDataSize(&h));
    {
        u32 s = GetFileDataSize(&h);
        void *p = a->mMyCharFile;
        ClearDataFile(&g);
        LoadDataFileData(&g, p, s);
    }
    a->mPlayerParams = (Unk02003260L *) FindDataFileEntry(&g, gPlayerParamSectionName);
    if (func_020147d4_inline2(&h)) {
        FS_CloseFile(&h);
    }
    return a;
}
