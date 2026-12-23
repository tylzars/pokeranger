#include "main/code_0201b174.h"
#include "main/code_0206fd84.h"
#include "main/code_020b45b8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "code_020cbe2c.h"
#include "main/code_02001afc.h"
#include "main/code_02001418.h"
#include "main/code_020b44a0.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"

#pragma thumb on

static inline s32 func_0201b174_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0201b174_inline2(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

s32 LoadMissionFile(MissionData *missionData) {
    CompressibleFile file;
    CompressibleFile deliveryFile;
    char name[48];
    DataFile g;
    s32 loaded = 0;
    s32 f0;
    s32 result;
    u8 *bytes = NULL;
    u32 size = 0;
    s32 n16;
    s32 m1;
    s32 j1;
    s32 k1;
    s32 m2;
    s32 m3;
    s32 c;
    s32 k2;
    s32 k3;
    s32 v;
    u8 *q;
    u8 *s;
    u32 *p;
    s32 r6;
    s32 m;
    s32 i;

    if (missionData->mMissionId < DELIVERY_MISSION_FIRST_ID || missionData->mMissionId > DELIVERY_MISSION_LAST_ID) {
        InitFile(&file);
        if (OpenCompressibleFile(&file, missionData->mUnk_164)) {
            loaded = 1;
            size = GetFileDataSize(&file);
            missionData->mMissionFile = (u8 *) func_020b20e8(size);
            ReadFileData(&file, missionData->mMissionFile, 0);
            DC_FlushRange(missionData->mMissionFile, size);
            bytes = missionData->mMissionFile;
            missionData->mUnk_14c = NULL;
            missionData->mUnk_150 = NULL;
            missionData->mUnk_154 = NULL;
            missionData->mUnk_158 = 0;
            missionData->mUnk_15c = 0;
            result = loaded;
        } else {
            result = 2;
        }
        if (func_0201b174_inline(&file)) {
            FS_CloseFile(&file);
        }
    } else {
        InitFile(&deliveryFile);
        if (OpenCompressibleFile(&deliveryFile, missionData->mUnk_164)) {
            missionData->mMissionFile = (u8 *) func_020b20e8(func_0201b174_inline2(&deliveryFile, 1));
            if (ReadFileData(&deliveryFile, missionData->mMissionFile, 0)) {
                DC_FlushRange(missionData->mMissionFile, GetFileDataSize(&deliveryFile));
                loaded = 1;
                result = loaded;
            } else {
                result = 2;
            }
        } else {
            result = 2;
        }
        if (func_0201b174_inline(&deliveryFile)) {
            FS_CloseFile(&deliveryFile);
        }
        if (loaded == 0) {
            char *c1 = func_020d579c(missionData->mUnk_164, 0x2f);
            func_020d59ac(name, c1 != 0 ? c1 + 1 : missionData->mUnk_164);
            r6 = GetSaveFileSize(data_020f187c, name);
            if (r6 == 0) {
                missionData->mMissionFile = (u8 *) func_020b20e8(0x20);
            } else {
                missionData->mMissionFile = (u8 *) func_020b20e8(r6);
            }
            switch (ReadSaveFileByName(data_020f187c, missionData->mMissionFile, r6, name)) {
                case 0:
                    if (r6 > 0) {
                        DC_FlushRange(missionData->mMissionFile, r6);
                        loaded = 1;
                        result = loaded;
                    } else {
                        result = 2;
                    }
                    break;
                case 1:
                case 3:
                case 4:
                    result = 2;
                    break;
                case 2:
                case 5:
                    result = 3;
                    break;
            }
        }
        if (loaded != 0) {
            p = (u32 *) missionData->mMissionFile;
            missionData->mUnk_14c = missionData->mMissionFile + p[0];
            missionData->mUnk_150 = missionData->mMissionFile + p[2];
            bytes = missionData->mMissionFile + p[4];
            missionData->mUnk_154 = missionData->mMissionFile + p[6];
            missionData->mUnk_158 = p[1];
            missionData->mUnk_15c = p[3];
            size = p[5];
        }
    }
    if (loaded != 0) {
        ClearDataFile(&g);
        LoadDataFileData(&g, bytes, size);
        missionData->mMissionInfo = FindDataFileEntry(&g, "missioninfo");
        missionData->mPointList = FindDataFileEntry(&g, "pointlist");
        missionData->mEventList = FindDataFileEntry(&g, "eventlist");
        q = FindDataFileEntry(&g, "eventlistend");
        missionData->mEventCount = q != 0 ? (q - missionData->mEventList) / 0x58 : 0;
        missionData->mNpcList = FindDataFileEntry(&g, "npclist");
        q = FindDataFileEntry(&g, "npclistend");
        missionData->mNpcCount = q != 0 ? (q - missionData->mNpcList) / 0x5c : 0;
        c = missionData->mNpcCount;
        if (c != 0) {
            s = missionData->mNpcList;
            n16 = q - s;
            if (((Unk0201b174D *) s)->mUnk_0c == 0 || ((Unk0201b174D *) s)->mUnk_0e == 0) {
                v = 0;
            } else {
                s32 f1;
                s32 f2;
                f0 = (u32) n16 % 0x50 == 0 ? 1 : 0;
                f1 = (u32) n16 % 0x54 == 0 ? 1 : 0;
                f2 = (u32) n16 % 0x5c == 0 ? 1 : 0;
                if (f0 && f1 && f2) {
                } else if (f0 && !f1 && !f2) {
                    v = 1;
                } else if (!f0 && f1 && !f2) {
                    v = 2;
                } else if (!f0 && !f1 && f2) {
                    v = 3;
                } else if (f0 && f1) {
                    v = 2;
                    m = (u32) n16 / 0x50;
                    for (i = 0; i < m; i++) {
                        if (((Unk0201b174D *) s)[i].mUnk_0c == 0 || ((Unk0201b174D *) s)[i].mUnk_0e == 0) {
                            v = 1;
                            break;
                        }
                    }
                } else if (f0 && f2) {
                    v = 3;
                    for (i = 0; i < c; i++) {
                        if (((Unk0201b174B *) s)[i].mUnk_0c == 0 || ((Unk0201b174B *) s)[i].mUnk_0e == 0) {
                            v = 1;
                            break;
                        }
                    }
                } else if (f1 && f2) {
                    v = 3;
                    for (i = 0; i < c; i++) {
                        if (((Unk0201b174B *) s)[i].mUnk_0c == 0 || ((Unk0201b174B *) s)[i].mUnk_0e == 0) {
                            v = 2;
                            break;
                        }
                    }
                }
            }
            if (v == 0) {
                k1 = 0;
                m1 = (u32) n16 / 0x50;
                missionData->mConvertedNpcList = (Unk0201b174B *) func_020b20e8(m1 * 0x5c);
                {
                    Unk0201b174B *w = missionData->mConvertedNpcList;
                    Unk0201b174C *x = (Unk0201b174C *) s;
                    s32 i;
                    for (i = 0; i < m1; i++, w++, x++) {
                        w->mUnk_00 = x->mUnk_00;
                        w->mUnk_02 = k1;
                        w->mUnk_04 = k1;
                        w->mUnk_06 = k1;
                        w->mUnk_08 = k1;
                        w->mUnk_0a = x->mUnk_04;
                        w->mUnk_0c = x->mUnk_08;
                        w->mUnk_0e = x->mUnk_0c;
                        w->mUnk_10 = x->mUnk_10;
                        w->mUnk_12 = k1;
                        w->mUnk_14 = x->mUnk_14;
                        w->mUnk_18 = k1;
                        w->mUnk_24 = k1;
                        w->mUnk_28 = x->mUnk_1c;
                        for (j1 = k1; j1 < 4; j1++) {
                            w->mUnk_2c[j1][0] = x->mUnk_20[j1][0];
                            w->mUnk_2c[j1][1] = x->mUnk_20[j1][1];
                            w->mUnk_2c[j1][2] = x->mUnk_20[j1][2];
                        }
                    }
                }
                missionData->mNpcList = (u8 *) missionData->mConvertedNpcList;
                missionData->mNpcCount = m1;
            } else if (v == 1) {
                k2 = 0;
                m2 = (u32) n16 / 0x50;
                missionData->mConvertedNpcList = (Unk0201b174B *) func_020b20e8(m2 * 0x5c);
                {
                    Unk0201b174B *w = missionData->mConvertedNpcList;
                    Unk0201b174D *x = (Unk0201b174D *) s;
                    s32 i;
                    s32 j2;
                    for (i = 0; i < m2; i++, w++, x++) {
                        w->mUnk_00 = x->mUnk_00;
                        w->mUnk_02 = x->mUnk_02;
                        w->mUnk_04 = x->mUnk_04;
                        w->mUnk_06 = x->mUnk_06;
                        w->mUnk_08 = x->mUnk_08;
                        w->mUnk_0a = x->mUnk_0a;
                        w->mUnk_0c = x->mUnk_0c;
                        w->mUnk_0e = x->mUnk_0e;
                        w->mUnk_10 = x->mUnk_10;
                        w->mUnk_12 = x->mUnk_12;
                        w->mUnk_14 = x->mUnk_14;
                        w->mUnk_18 = k2;
                        w->mUnk_24 = x->mUnk_18;
                        w->mUnk_28 = x->mUnk_1c;
                        for (j2 = k2; j2 < 4; j2++) {
                            w->mUnk_2c[j2][0] = x->mUnk_20[j2][0];
                            w->mUnk_2c[j2][1] = x->mUnk_20[j2][1];
                            w->mUnk_2c[j2][2] = x->mUnk_20[j2][2];
                        }
                    }
                }
                missionData->mNpcList = (u8 *) missionData->mConvertedNpcList;
                missionData->mNpcCount = m2;
            } else if (v == 2) {
                k3 = 0;
                m3 = (u32) n16 / 0x54;
                missionData->mConvertedNpcList = (Unk0201b174B *) func_020b20e8(m3 * 0x5c);
                {
                    Unk0201b174B *w = missionData->mConvertedNpcList;
                    Unk0201b174E *x = (Unk0201b174E *) s;
                    s32 i;
                    for (i = 0; i < m3; i++, w++, x++) {
                        s32 j3;
                        w->mUnk_00 = x->mUnk_00;
                        w->mUnk_02 = x->mUnk_02;
                        w->mUnk_04 = x->mUnk_04;
                        w->mUnk_06 = x->mUnk_06;
                        w->mUnk_08 = x->mUnk_08;
                        w->mUnk_0a = x->mUnk_0a;
                        w->mUnk_0c = x->mUnk_0c;
                        w->mUnk_0e = x->mUnk_0e;
                        w->mUnk_10 = x->mUnk_10;
                        w->mUnk_12 = x->mUnk_12;
                        w->mUnk_14 = x->mUnk_14;
                        w->mUnk_18 = x->mUnk_18;
                        w->mUnk_1c = k3;
                        w->mUnk_20 = k3;
                        w->mUnk_24 = x->mUnk_1c;
                        w->mUnk_28 = x->mUnk_20;
                        for (j3 = k3; j3 < 4; j3++) {
                            w->mUnk_2c[j3][0] = x->mUnk_24[j3][0];
                            w->mUnk_2c[j3][1] = x->mUnk_24[j3][1];
                            w->mUnk_2c[j3][2] = x->mUnk_24[j3][2];
                        }
                    }
                }
                missionData->mNpcList = (u8 *) missionData->mConvertedNpcList;
                missionData->mNpcCount = m3;
            }
        }
        missionData->mNpcParams = FindDataFileEntry(&g, "npcparam");
        missionData->mMissionTricks = FindDataFileEntry(&g, "missiontrick");
        q = FindDataFileEntry(&g, "missiontrickend");
        missionData->mMissionTrickCount = q != 0 ? (q - missionData->mMissionTricks) / 0x30 : 0;
        missionData->mMissionScores = FindDataFileEntry(&g, "missionscore");
        q = FindDataFileEntry(&g, "missionscoreend");
        missionData->mMissionScoreCount = q != 0 ? (q - missionData->mMissionScores) / 0x10 : 0;
        missionData->mMapEvents = FindDataFileEntry(&g, "mapevent");
        q = FindDataFileEntry(&g, "mapeventend");
        missionData->mMapEventCount = q != 0 ? (q - missionData->mMapEvents) / 0x3c : 0;
        missionData->mYakuMessages = FindDataFileEntry(&g, "yakumsg");
        q = FindDataFileEntry(&g, "yakumsgend");
        missionData->mYakuMessageCount = q != 0 ? (q - missionData->mYakuMessages) / 0x40 : 0;
        missionData->mUnk_134 = &missionData->mMissionInfo;
    }
    return result;
}

#pragma thumb off
