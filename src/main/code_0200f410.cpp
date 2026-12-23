#include "main/code_0200f410.h"
#include "main/code_0201dba4.h"
#include "main/code_020148d4.h"
#include "main/code_020585a8.h"
#include "main/code_02040018.h"
#include "main/code_0205f51c.h"
#include "main/code_02002e6c.h"
#include "main/code_0206549c.h"
#include "main/code_020027b8.h"
#include "main/code_02002708.h"
#include "main/code_02014158.h"
#include "main/code_02059db8.h"
#include "main/code_02007bc4.h"
#include "main/code_02007048.h"
#include "main/code_020058f0.h"
#include "main/code_02002770.h"
#include "main/code_020079b0.h"
#include "main/code_020071b0.h"
#include "main/code_02007010.h"
#include "main/code_02045a44.h"
#include "main/code_02045bc0.h"
#include "main/code_02090a0c.h"
#include "main/code_020dab14.h"
#include "main/code_020b126c.h"
#include "types.h"
#include "main/code_020054e0.h"
#include "main/code_020051a8.h"
#include "main/code_02005400.h"
#include "main/code_020050cc.h"
#include "main/code_02004f14.h"
#include "main/code_02006e80.h"
#include "main/code_0200db4c.h"
#include "main/code_0203f27c.h"
#include "main/code_02044bd4.h"
#include "main/code_02047210.h"
#include "main/code_0201a654.h"
#include "main/code_0201c424.h"
#include "main/code_02003e88.h"
#include "main/code_020020d4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020daa10.h"
#include "main/code_0200cd7c.h"
#include "main/code_0200568c.h"
#include "main/code_02006dbc.h"
#include "main/code_02064440.h"
#include "main/code_020147d4.h"
#include "main/code_0200a0d8.h"
#include "main/code_02001afc.h"
#include "main/code_020b1218.h"
#include "main/code_02004768.h"
#include "main/code_02058828.h"
#include "main/code_02096248.h"
#include "main/code_020567c4.h"

static char gPlayerHoverObjDescName[] = "hoverObjDesc";

static char gPlayerCatchObjDescName[] = "catchObjDesc";

static char gPlayerRideObjDescName[] = "rideObjDesc";

static char gPlayerStandObjDescName[] = "standObjDesc";

static char gPlayerPoseObjDescName[] = "poseObjDesc";

static char gPlayerFallObjDescName[] = "fallObjDesc";

static const PlayerMotion gPlayerMotions[31] = {
    {0, 0, 0, 0, 0, {0, 0, 0, 0, 0, 0}, 1, 0},   {1, 2, 0, 14, 1, {1, 0, 0, 2, 1, 0}, 1, 4},
    {2, 0, 0, 0, 1, {1, 0, 0, 2, 1, 0}, 1, 4},   {3, 0, 0, 15, 3, {1, 0, 0, 3, 3, 0}, 3, 4},
    {4, 0, 0, 15, 3, {1, 0, 0, 3, 3, 0}, 3, 4},  {5, 0, 0, 14, 3, {4, 0, 0, 4, 4, 0}, 3, 4},
    {6, 0, 0, 14, 3, {4, 0, 0, 4, 4, 0}, 3, 4},  {7, 0, 0, 14, 3, {1, 0, 0, 3, 3, 0}, 3, 4},
    {8, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4},  {9, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4},
    {10, 0, 0, 15, 3, {6, 0, 0, 6, 6, 0}, 3, 4}, {11, 0, 0, 14, 1, {1, 0, 0, 3, 3, 0}, 1, 4},
    {12, 0, 0, 12, 1, {5, 0, 0, 5, 5, 0}, 1, 4}, {13, 0, 0, 1, 1, {5, 0, 0, 5, 5, 0}, 1, 4},
    {14, 0, 0, 14, 1, {5, 0, 0, 5, 5, 0}, 1, 4}, {15, 0, 0, 15, 1, {5, 0, 0, 5, 5, 0}, 3, 4},
    {16, 0, 0, 16, 1, {4, 0, 0, 4, 4, 0}, 3, 4}, {17, 0, 0, 14, 1, {5, 0, 0, 5, 5, 0}, 1, 4},
    {18, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4}, {19, 0, 0, 0, 0, {6, 0, 0, 6, 6, 0}, 1, 4},
    {20, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4}, {21, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4},
    {22, 0, 0, 14, 6, {6, 0, 0, 6, 6, 0}, 1, 4}, {23, 0, 0, 14, 1, {6, 0, 0, 6, 6, 0}, 1, 4},
    {24, 0, 0, 0, 1, {1, 0, 0, 1, 1, 0}, 1, 4},  {25, 0, 0, 0, 3, {1, 0, 0, 1, 1, 0}, 1, 4},
    {26, 0, 0, 0, 3, {4, 0, 0, 4, 4, 0}, 1, 4},  {27, 0, 0, 0, 1, {1, 0, 0, 1, 5, 0}, 1, 4},
    {28, 0, 0, 0, 3, {1, 0, 0, 1, 5, 0}, 1, 4},  {29, 0, 0, 0, 1, {1, 0, 0, 1, 1, 0}, 1, 4},
    {30, 0, 0, 0, 3, {1, 0, 0, 1, 1, 0}, 1, 4},
};

static const Unk020054e0B gPlayerObjDescNames[31] = {
    {0, gPlayerStandObjDescName},
    {1, gPlayerStandObjDescName},
    {2, "stand2ObjDesc"},
    {3, "walkObjDesc"},
    {4, "runObjDesc"},
    {5, "damageObjDesc"},
    {6, gPlayerFallObjDescName},
    {7, "flyObjDesc"},
    {8, "ladderObjDesc"},
    {9, "ladder_upObjDesc"},
    {10, "ladder_downObjDesc"},
    {11, "landingObjDesc"},
    {12, gPlayerRideObjDescName},
    {13, gPlayerRideObjDescName},
    {14, gPlayerRideObjDescName},
    {15, gPlayerRideObjDescName},
    {16, gPlayerRideObjDescName},
    {17, "sleepObjDesc"},
    {18, gPlayerPoseObjDescName},
    {19, "pose_koObjDesc"},
    {20, "pose2ObjDesc"},
    {21, "encountObjDesc"},
    {22, gPlayerCatchObjDescName},
    {23, gPlayerHoverObjDescName},
    {24, "dodostandObjDesc"},
    {25, "dodowalkObjDesc"},
    {26, "dododamageObjDesc"},
    {27, "dodoriostandObjDesc"},
    {28, "dodoriowalkObjDesc"},
    {29, "laplacestandObjDesc"},
    {30, "laplacewalkObjDesc"},
};

static const PlayerIdCharacter gPlayerIdCharacters[3] = {
    {1, 0},
    {2, 2},
    {0, 0},
};

const PlayerStateFlags gPlayerStateFlags[64] = {
    {0, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},  {1, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {2, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1}},  {3, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {4, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},  {5, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},
    {6, {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1}},  {7, {1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0}},
    {8, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},  {9, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {10, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {11, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {12, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {13, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {14, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {15, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {16, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {17, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {18, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {19, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {20, {1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1}}, {21, {0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1}},
    {22, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {23, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {24, {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {25, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {26, {0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1}}, {27, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {28, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {29, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {30, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {31, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
    {32, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {33, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {34, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}}, {35, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}},
    {36, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {37, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {38, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}}, {39, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {40, {0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1}}, {41, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {42, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {43, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {44, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {45, {0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {46, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {47, {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    {48, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {49, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {50, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {51, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1}},
    {52, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {53, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {54, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {55, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {56, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {57, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {58, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {59, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {60, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {61, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {62, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {63, {0, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1}},
};

static const RideData gRideData[5] = {
    {0, 0, 0, 0},  {1, "pokemon/dodo.dat", 4, 9}, {2, "pokemon/dodorio.dat", 4, 10}, {3, "pokemon/laplace.dat", 4, 10},
    {4, "", 0, 0},
};

struct Unk0200fe80A {
    Vec3 m;
};

static inline void RemoveCharacterFromList(Unk02003260A *character) {
    if (character->mUnk_480 != NULL) {
        if (character->mUnk_488 != NULL) {
            character->mUnk_488->mUnk_484 = character->mUnk_484;
        }
        if (character->mUnk_484 != NULL) {
            character->mUnk_484->mUnk_488 = character->mUnk_488;
        }
        if (character->mUnk_480->mCharacter == character) {
            character->mUnk_480->mCharacter = character->mUnk_484;
        }
        character->mUnk_480 = NULL;
    }
}

#pragma thumb off

void SetCharacterHeading(Unk02003260A *character, s32 heading) {
    character->mUnk_3cc = heading;
    if (character->mUnk_418 & 0x800) {
        character->mUnk_68c.mAngle = heading;
        character->mUnk_68c.mIsDirectionSet = 0;
    }
}

void UnkStruct_02007bc4::SetRideHeading(s32 heading) {
    if (mUnk_418 & 0x800) {
        mUnk_6b8.mAngle = heading;
        mUnk_6b8.mIsDirectionSet = 0;
    }
}

s32 func_02014038(UnkStruct_02007bc4 *a) {
    Unk02003260P *record;
    s32 isBlocked;
    if (a->mUnk_2f8 != NULL) {
        record = a->mUnk_2f8->mUnk_1a68;
        if (record != NULL) {
            isBlocked = record->mUnk_10 != 0;
        } else {
            isBlocked = 0;
        }
        if (isBlocked != 0) {
            return 0;
        }
    }
    enum Unk02014038A { Unk02014038A_0 };
    Unk02014038A state = (Unk02014038A) a->mUnk_5f0;
    return gPlayerStateFlags[state].mFlags[0];
}

s32 func_02013fdc(UnkStruct_02007bc4 *a) {
    Unk02003260P *record;
    s32 isBlocked;
    if (a->mUnk_2f8 != NULL) {
        record = a->mUnk_2f8->mUnk_1a68;
        if (record != NULL) {
            isBlocked = record->mUnk_10 != 0;
        } else {
            isBlocked = 0;
        }
        if (isBlocked != 0) {
            return 0;
        }
    }
    enum Unk02013fdcA { Unk02013fdcA_0 };
    Unk02013fdcA state = (Unk02013fdcA) a->mUnk_5f0;
    return gPlayerStateFlags[state].mFlags[1];
}

s32 func_02013f80(UnkStruct_02007bc4 *character) {
    Unk02003260P *record;
    if (character->mUnk_2f8 != NULL) {
        record = character->mUnk_2f8->mUnk_1a68;
        if ((record != NULL ? record->mUnk_10 != 0 : 0) != 0) {
            return 0;
        }
    }
    enum Unk02013f80A { Unk02013f80A_0 };
    Unk02013f80A state = (Unk02013f80A) character->mUnk_5f0;
    return gPlayerStateFlags[state].mFlags[15];
}

BOOL func_02013f6c(UnkStruct_02007bc4 *character) {
    return (character->mUnk_604 & 0x80) != 0;
}

s32 UnkStruct_02007bc4::GetOccasionalMotion(s32 motion) {
    return gPlayerMotions[motion].mOccasionalMotion;
}

BOOL UnkStruct_02007bc4::IsOccasionalMotionAllowed() {
    s32 nextMotion;
    if (mUnk_464 != NULL) {
        return FALSE;
    }
    if (mUnk_684 != 0) {
        return FALSE;
    }
    nextMotion = GetOccasionalMotion(mUnk_67c);
    if (nextMotion == 0) {
        return FALSE;
    }
    if (nextMotion == mUnk_67c) {
        return FALSE;
    }
    return mUnk_574[nextMotion] != 0;
}

void UnkStruct_02007bc4::SetupBodyRadius() {
    mUnk_3e8 = mUnk_550->mUnk_0f[0] << 9;
}

void UnkStruct_02007bc4::SetupProbeRadius() {
    s32 radius = mUnk_550->mUnk_0f[1] << 9;
    mUnk_2fc.mUnk_04 = radius;
    mUnk_2fc.mRadius = AdjustProbeRadius(&mUnk_2fc, radius);
}

void UnkStruct_02007bc4::SetupMoveParams() {
    s32 rideKind = mUnk_750;
    s32 radius;
    mUnk_2fc.mCollisionMask.mCollision = 6;
    if (rideKind == 1) {
        mUnk_630 = (mUnk_62c->mUnk_14 * 0x6488 / 0x168) / 0x3c;
        mUnk_634 = (mUnk_62c->mUnk_16 << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_18 << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_1a << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_1c << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_1e << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_20 << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_22 << 9) / 0x3c;
        mUnk_2fc.mCollisionMask.mTerrain = 4;
        radius = mUnk_62c->mUnk_24 << 9;
        mUnk_2fc.mUnk_04 = radius;
        mUnk_2fc.mRadius = AdjustProbeRadius(&mUnk_2fc, radius);
        mUnk_3e8 = mUnk_62c->mUnk_26 << 9;
    } else if (rideKind == 2) {
        mUnk_630 = (mUnk_62c->mUnk_28 * 0x6488 / 0x168) / 0x3c;
        mUnk_634 = (mUnk_62c->mUnk_2a << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_2c << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_2e << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_30 << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_32 << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_34 << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_36 << 9) / 0x3c;
        mUnk_2fc.mCollisionMask.mTerrain = 4;
        radius = mUnk_62c->mUnk_38 << 9;
        mUnk_2fc.mUnk_04 = radius;
        mUnk_2fc.mRadius = AdjustProbeRadius(&mUnk_2fc, radius);
        mUnk_3e8 = mUnk_62c->mUnk_3a << 9;
    } else if (rideKind == 3) {
        mUnk_630 = (mUnk_62c->mUnk_3c * 0x6488 / 0x168) / 0x3c;
        mUnk_634 = (mUnk_62c->mUnk_3e << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_40 << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_42 << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_44 << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_46 << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_48 << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_4a << 9) / 0x3c;
        mUnk_2fc.mCollisionMask.mTerrain = -21;
        radius = mUnk_62c->mUnk_4c << 9;
        mUnk_2fc.mUnk_04 = radius;
        mUnk_2fc.mRadius = AdjustProbeRadius(&mUnk_2fc, radius);
        mUnk_3e8 = mUnk_62c->mUnk_4e << 9;
    } else if (rideKind == 4) {
        mUnk_630 = 0xd6;
        mUnk_634 = (mUnk_62c->mUnk_52 << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_54 << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_56 << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_58 << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_5a << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_5c << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_5e << 9) / 0x3c;
        mUnk_2fc.mCollisionMask.mTerrain = 4;
        radius = mUnk_62c->mUnk_60 << 9;
        mUnk_2fc.mUnk_04 = radius;
        mUnk_2fc.mRadius = AdjustProbeRadius(&mUnk_2fc, radius);
        mUnk_3e8 = mUnk_62c->mUnk_62 << 9;
    } else {
        mUnk_630 = (mUnk_62c->mUnk_00 * 0x6488 / 0x168) / 0x3c;
        mUnk_634 = (mUnk_62c->mUnk_02 << 9) / 0x3c;
        mUnk_638 = (mUnk_62c->mUnk_04 << 9) / 0xe10;
        mUnk_63c = (mUnk_62c->mUnk_06 << 9) / 0xe10;
        mUnk_640 = (mUnk_62c->mUnk_08 << 9) / 0x3c;
        mUnk_644 = (mUnk_62c->mUnk_0a << 9) / 0xe10;
        mUnk_648 = (mUnk_62c->mUnk_0c << 9) / 0xe10;
        mUnk_64c = (mUnk_62c->mUnk_0e << 9) / 0x3c;
        mUnk_2fc.mCollisionMask.mTerrain = 4;
        SetupProbeRadius();
        SetupBodyRadius();
    }
    mUnk_3dc = mUnk_630;
    if (mUnk_48c == 2 && vfunc_18c() != 0xff && mUnk_554 != NULL) {
        mUnk_640 = (mUnk_554->mUnk_10 << 9) / 0x3c;
        mUnk_64c = mUnk_640 << 1;
    }
}

MapFgmHandle::MapFgmHandle() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

inline Control::~Control() {
    mInUse = 0;
}

inline PlayerPad::~PlayerPad() {}

void DestructSegmentAnimator(void) {}

#pragma thumb on

inline Unk02012ef4E::Unk02012ef4E() {
    InitShadow((Shadow *) this, 0);
}

Player::Player(Unk02003260D *spawn, Map *map) : Character(map), mUnk_480(NULL), mUnk_484(NULL), mUnk_488(NULL) {
    UnkStruct_02007bc4 *a = (UnkStruct_02007bc4 *) this;
    Vec3 v;
    s32 characterIndex;
    s32 rideKind;
    s32 i;
    s32 h;
    u32 d;
    u32 k;
    a->mUnk_54c = 0;
    a->mUnk_600 = 1;
    a->mUnk_601 = 0;
    a->mUnk_604 = 0;
    a->mUnk_608 = 0;
    a->mUnk_60c = 0;
    a->mUnk_60d = 0;
    a->mUnk_60e = 0;
    a->mUnk_610 = 0;
    a->mUnk_612 = 0;
    a->mUnk_613 = 0;
    a->mUnk_614 = 0;
    a->mUnk_615 = 0;
    a->mUnk_616 = 0;
    a->mUnk_617 = 0;
    a->mUnk_618 = 0;
    a->mUnk_61a = 0;
    a->mUnk_650.x = a->mUnk_650.y = a->mUnk_650.z = 0;
    a->mUnk_67c = 0;
    a->mUnk_680 = 0;
    a->mUnk_684 = 0;
    a->mUnk_688 = 0;
    ResetBillboardAnimator(&a->mUnk_68c);
    ResetBillboardAnimator(&a->mUnk_6b8);
    a->mUnk_6e0 = NULL;
    a->mUnk_702 = 0;
    a->mUnk_703 = 0;
    a->mUnk_738.x = a->mUnk_738.y = a->mUnk_738.z = 0;
    a->mUnk_744.x = a->mUnk_744.y = a->mUnk_744.z = 0;
    a->mUnk_750 = 0;
    a->mUnk_754.mCharacter = NULL;
    a->mUnk_760 = NULL;
    a->mUnk_7e8.mUnk_00 = 0;
    a->mUnk_7e8.mUnk_04 = 0;
    a->mUnk_7fc = 0;
    if (map != NULL) {
        CharacterHandle *g = (CharacterHandle *) &map->mUnk_1920;
        if (a->mUnk_480 != NULL) {
            if (a->mUnk_488 != NULL) {
                a->mUnk_488->mUnk_484 = a->mUnk_484;
            }
            if (a->mUnk_484 != NULL) {
                a->mUnk_484->mUnk_488 = a->mUnk_488;
            }
            if (a->mUnk_480->mCharacter == a) {
                a->mUnk_480->mCharacter = a->mUnk_484;
            }
            a->mUnk_480 = NULL;
        }
        a->mUnk_484 = g->mCharacter;
        a->mUnk_488 = NULL;
        if (g->mCharacter != NULL) {
            g->mCharacter->mUnk_488 = a;
        }
        g->mCharacter = a;
        a->mUnk_480 = g;
    }
    if (spawn != NULL) {
        a->mUnk_62c = gPlayerData->mPlayerParams;
        a->mUnk_48c = spawn->mUnk_04;
        a->mUnk_5f4 = spawn->mUnk_0c.mUnk_00;
        a->mUnk_5f6 = spawn->mUnk_0c.mUnk_02;
        a->mUnk_5f8 = spawn->mUnk_0c.mUnk_04;
        a->mUnk_5fa = spawn->mUnk_0c.mUnk_06;
        a->mUnk_5fc = spawn->mUnk_0c.mUnk_08;
        a->mUnk_5fe = spawn->mUnk_0c.mUnk_0a;
        characterIndex = 0;
        rideKind = spawn->mUnk_08;
        if (rideKind == 4) {
            rideKind = characterIndex;
        }
        if (a->mUnk_48c == 1) {
            a->mUnk_554 = *(Unk02003260M **) &spawn->mUnk_28;
            h = 0;
            a->mUnk_558 = (signed char) spawn->mUnk_00;
            *(u8 *) &a->mUnk_55a = 0;
            Unk02003260P *n;
            if (map == NULL) {
                goto else_h;
            }
            n = map->mUnk_1a68;
            if (n != NULL && n->mUnk_16 != 0) {
                h = 1;
            }
            if (h != 0) {
                a->SetupRide(4, FALSE);
                if (a->vfunc_24() == 0) {
                    characterIndex = 45;
                } else if (a->vfunc_24() == 1) {
                    characterIndex = 46;
                } else {
                    characterIndex = 45;
                }
            } else {
            else_h:
                if (spawn->mUnk_08 == 4) {
                    ClearPartyRide(&gGameData->mParties[a->mUnk_558]);
                }
                for (i = 0; i < 3; i++) {
                    if ((s32) a->mUnk_554 == gPlayerIdCharacters[i].mPlayerId) {
                        characterIndex = gPlayerIdCharacters[i].mCharacterIndex;
                        break;
                    }
                }
            }
            a->mUnk_4a0 = spawn->mUnk_00;
            a->mUnk_418 |= 0x10000;
            a->mUnk_418 |= 0x20000;
        } else if (a->mUnk_48c == 2) {
            if (gMissionData != NULL) {
                a->mUnk_55a = spawn->mUnk_28;
                a->mUnk_55c = spawn->mUnk_2a;
                a->mUnk_558 = spawn->mUnk_00;
                Unk02003260M *m = NULL;
                if (spawn->mUnk_28 != -1) {
                    Unk020f18b4B *t = gMissionData->mLoadedData;
                    if (t != NULL) {
                        m = &t->mUnk_20[spawn->mUnk_28];
                    }
                }
                a->mUnk_554 = m;
                a->mUnk_55e = MEMBER_RECALL_DELAY_FRAMES;
                a->mUnk_564 = 0;
                a->mUnk_565 = 0;
                a->mUnk_566 = 0;
                if (a->mUnk_554 != NULL) {
                    a->mUnk_8f = a->mUnk_554->mUnk_06;
                }
                a->mUnk_560 = spawn->mUnk_2c;
                if (spawn->mUnk_2c >= 0x1000) {
                    s32 k = spawn->mUnk_2c - 0x1000;
                    s32 n = 0;
                    Unk020f18b4B *t = gMissionData->mLoadedData;
                    CharacterSpawn *q = (t != 0) ? t->mUnk_1c : NULL;
                    if (q != NULL) {
                        if (q->mX != 0 && q->mZ != 0) {
                            n = q[k].mScriptId;
                        } else {
                            n = ((PlayerSpawn *) q)[k].mScriptId;
                        }
                    }
                    if (n != 0) {
                        SetCharacterScript(gCharacterMgr, a, n);
                    }
                }
                a->mUnk_63c = 0x58e;
                a->mUnk_648 = 0x58e;
                if (a->mUnk_554 != NULL) {
                    characterIndex = a->mUnk_554->mUnk_04;
                } else {
                    characterIndex = a->mUnk_55c;
                }
            } else {
                characterIndex = 0;
                a->mUnk_55a = -1;
                a->mUnk_554 = NULL;
            }
        }
        a->mUnk_550 = (Unk02003260O *) gPlayerData->mCharacterTable + characterIndex;
        if (a->mUnk_550->mUnk_05 != 0) {
            a->mUnk_8c |= 4;
        } else {
            a->mUnk_8c &= ~4;
        }
        if (a->mUnk_550->mUnk_04 == 0) {
            a->mUnk_404 = 1;
        } else if (a->mUnk_550->mUnk_04 == 1) {
            a->mUnk_404 = 3;
        } else if (a->mUnk_550->mUnk_04 == 2) {
            a->mUnk_404 = 4;
        } else if (a->mUnk_550->mUnk_04 == 3) {
            a->mUnk_404 = 2;
        } else if (a->mUnk_550->mUnk_04 == 4) {
            a->mUnk_404 = 2;
        }
        const void *path = a->mUnk_550->mUnk_00;
        if (map != NULL && map->mUnk_04 != 45 && map->mUnk_04 != 100 && map->mUnk_04 != 127 && map->mUnk_04 != 0x102 &&
            map->mUnk_04 != 0x103 && map->mUnk_04 != 0x109 && map->mUnk_04 != 37 && map->mUnk_04 != 203) {
            if (characterIndex == 0) {
                path = "player/hero_noride";
            } else if (characterIndex == 2) {
                path = "player/heroine_noride";
            }
        }
        func_02005420(&a->mUnk_45c, this, path, gPlayerObjDescNames, 31, a->mUnk_574, 1);
        Billboard *z = this;
        ResetBillboardAnimator(&a->mUnk_68c);
        a->mUnk_68c.mBillboard = z;
        a->mUnk_68c.mDataTable = a->mUnk_574;
        SetVec(&v, 0x10000, 0x10000, 0x1000);
        a->mUnk_78 = v.x;
        a->mUnk_7c = v.y;
        a->mUnk_80 = v.z;
        SetZSortPolygonAttr((ZSort *) &a->mUnk_08, 0, 0, 3, 21, 30, 0);
        if (rideKind != 0) {
            a->SetupRide(rideKind, FALSE);
        }
        a->mUnk_418 |= 0x10;
        ((Unk02012ef4B *) &a->mUnk_344)->vfunc_08(a);
        a->mUnk_358 = 4;
        if (a->mUnk_48c == 1) {
            SetTouchListed((Unk02045a44B *) &a->mUnk_344, 0);
            a->mUnk_350 &= ~2;
        } else if (a->mUnk_550->mUnk_08 == 0) {
            SetTouchListed((Unk02045a44B *) &a->mUnk_344, 0);
            a->mUnk_350 &= ~2;
        } else if (a->mUnk_550->mUnk_08 == 1) {
            SetTouchListed((Unk02045a44B *) &a->mUnk_344, 1);
            a->mUnk_350 |= 2;
            d = (u32) a->mUnk_550->mUnk_0a >> 1;
            a->mUnk_354 = 0;
            a->mUnk_368 = d;
        } else if (a->mUnk_550->mUnk_08 == 2) {
            SetTouchListed((Unk02045a44B *) &a->mUnk_344, 1);
            a->mUnk_350 |= 2;
            k = (u32) a->mUnk_550->mUnk_0b >> 1;
            d = (u32) a->mUnk_550->mUnk_0a >> 1;
            a->mUnk_354 = 1;
            *(u16 *) &a->mUnk_368 = d;
            *(u16 *) ((u8 *) a + 0x36a) = k;
        }
        a->mUnk_61c = 0;
        a->mUnk_65c = 0;
        a->ClearVelocity();
        a->mUnk_620 = a->mUnk_624 = a->mUnk_628 = 0;
        a->mUnk_670 = a->mUnk_674 = a->mUnk_678 = 0;
        SetCharacterHeading(a, spawn->mUnk_24);
        Vec3 w = spawn->mUnk_18;
        a->vfunc_128(&w);
        a->mUnk_390.x = w.x;
        a->mUnk_390.y = w.y;
        a->mUnk_390.z = w.z;
        SetBillboardPosition(&a->mUnk_08, &w);
        a->mUnk_3d0 = 0;
        a->mUnk_3dc = a->mUnk_630;
        Vec3 x;
        SetVec(&x, 0, 0, -(a->mUnk_550->mUnk_0e << 9));
        a->mUnk_3a8 = x.x;
        a->mUnk_3ac = x.y;
        a->mUnk_3b0 = x.z;
        a->SetupBodyRadius();
        if (a->mUnk_48c == 1) {
            a->mUnk_2bc[0] = 1;
            a->mUnk_2bf |= COLLISION_FLAG_ENABLED;
        } else {
            a->mUnk_2bc[0] = 2;
            a->mUnk_2bf &= ~COLLISION_FLAG_ENABLED;
        }
        a->mUnk_370 = a->mUnk_374 = a->mUnk_378 = 0;
        a->SetupProbeRadius();
        a->mUnk_66c = 0;
        a->mUnk_668 = 0;
        if (a->mUnk_48c == 2) {
            a->mUnk_2fc.mCollisionMask.mCollision |= 0x40;
        }
        SetShadowSize((Shadow *) &a->mUnk_4d4, a->mUnk_550->mUnk_07 << 9);
        a->SetupMoveParams();
        a->EnterRestState();
        if (a->mUnk_5fc != 0) {
            func_020050cc(a, 1);
        }
        if (a->mUnk_5f6 != 0) {
            a->func_02004fdc(1);
        }
        if (a->mUnk_5f8 != 0) {
            a->func_02004fb0(1);
        }
        if (a->mUnk_5fa != 0) {
            func_02004f14(a, 1);
            a->func_02010b58();
        }
        if ((a->mUnk_5fe & 1) > 0) {
            a->func_0200820c(0);
        }
        if (a->mUnk_48c == 2) {
            a->mUnk_418 |= 0x80000;
        }
        a->mUnk_60d = (GetProbeNonFlowCollisionAt(&a->mUnk_2fc, a->vfunc_130()) & 0x90) ? 1 : 0;
        a->vfunc_114();
    }
}

#pragma thumb off

Player::~Player() {
    Unk02003260A *a = (Unk02003260A *) this;
    s32 i;
    if (a->mUnk_480 != NULL) {
        RemoveCharacterFromList(a);
    }
    for (i = 0; i < 2; i++) {
        a->mUnk_508[i].func_v4(0);
    }
    if (a->mUnk_760 != NULL) {
        ReleaseDataFileRef(a->mUnk_760);
        a->mUnk_760 = NULL;
    }
    if (a->mUnk_6e0 != NULL) {
        FreeBillboard(gBillboardPool, a->mUnk_6e0);
    }
}

void func_02012c50(UnkStruct_02007bc4 *character) {
    character->mUnk_4aa = 1;
    character->mUnk_4a9 = character->mUnk_4aa;
    character->mUnk_4a4 = 0;
}

void func_02012c44(UnkStruct_02007bc4 *character) {
    character->mUnk_4ab = 1;
}

s32 Player::func_020022e0() {
    s32 b;
    Unk02003260M *c;
    if (mUnk_48c == 1) {
        return gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mUnk_558]].mPlayerKind;
    } else if (mUnk_48c == 2) {
        b = func_020022a4();
        if (b < 0) {
            return 2;
        }
        if (gMissionData->mLoadedData != NULL) {
            c = &gMissionData->mLoadedData->mUnk_20[b];
        } else {
            c = NULL;
        }
        if (c != NULL) {
            return c->mUnk_08;
        }
        return 2;
    }
    return 2;
}

void Player::func_020024f8(s32 memberIndex) {
    mUnk_41e = memberIndex;
    if (memberIndex == 255) {
        mCharacterFlags = mCharacterFlags & ~0x10000;
        mCharacterFlags = mCharacterFlags & ~0x20000;
    } else {
        mCharacterFlags = mCharacterFlags | 0x10000;
        mCharacterFlags = mCharacterFlags | 0x20000;
    }
}

BOOL ShouldSkipUpdate(UnkStruct_02007bc4 *character) {
    if (character->mUnk_5f0 == 37) {
        return FALSE;
    }
    if (character->mUnk_5f0 == 36) {
        return FALSE;
    }
    if (character->mUnk_418 & 3) {
        return FALSE;
    }
    if (character->mUnk_464 != NULL) {
        if (character->vfunc_b0() == 0) {
            return FALSE;
        }
    }
    if (character->mUnk_474 != NULL || character->mUnk_468 != NULL) {
        return FALSE;
    }
    return character->vfunc_18c() == 255;
}

void UnkStruct_02007bc4::func_02012a88(Vec3 *position) {
    mUnk_384 = position->x;
    mUnk_388 = position->y;
    mUnk_38c = position->z;
    if (mUnk_5f0 > 33) {
        EnterRestState();
    }
}

BOOL UnkStruct_02007bc4::ApplyMotion(s32 motion) {
    s32 applied;
    s32 descIndex;
    Unk02007048B *objDesc;
    s32 rideDescIndex;
    applied = 0;
    descIndex = gPlayerMotions[motion].mDescIndex;
    if (mUnk_750 != 0) {
        descIndex = gPlayerMotions[motion].mRidingDescIndex;
    }
    if (descIndex == 14) {
        switch (mUnk_750) {
            case 1:
                descIndex = 24;
                break;
            case 2:
                descIndex = 27;
                break;
            case 3:
                descIndex = 29;
                break;
            default:
                descIndex = 1;
                break;
        }
    } else if (descIndex == 15) {
        switch (mUnk_750) {
            case 1:
                descIndex = 25;
                break;
            case 2:
                descIndex = 28;
                break;
            case 3:
                descIndex = 30;
                break;
            default:
                descIndex = 3;
                break;
        }
    } else if (descIndex == 16) {
        switch (mUnk_750) {
            case 1:
                descIndex = 26;
                break;
            case 2:
                descIndex = 27;
                break;
            case 3:
                descIndex = 29;
                break;
            default:
                descIndex = 3;
                break;
        }
    }
    objDesc = mUnk_574[descIndex];
    if (objDesc == 0 && descIndex != gPlayerMotions[motion].mFallbackMotion) {
        applied = ApplyMotion(gPlayerMotions[motion].mFallbackMotion);
    } else {
        if (objDesc != 0) {
            if (mUnk_68c.mDirectionMode != gPlayerMotions[descIndex].mDirectionModes[mUnk_550->mUnk_04]) {
                mUnk_68c.mDirectionMode = gPlayerMotions[descIndex].mDirectionModes[mUnk_550->mUnk_04];
                mUnk_68c.mIsDirectionSet = 0;
            }
            mUnk_404 = gPlayerMotions[descIndex].mDirectionModes[mUnk_550->mUnk_04];
            if (mUnk_68c.mBillboard != NULL && mUnk_68c.mDataTable[descIndex] != 0) {
                SetBillboardDataAndRestart(mUnk_68c.mBillboard, mUnk_68c.mDataTable[descIndex]);
                mUnk_68c.mAnimId = descIndex;
                mUnk_68c.mPrevFrameIndex = -1;
                mUnk_68c.mFrameIndex = 0;
                mUnk_68c.mFrameFraction = 0;
                UpdateBillboardDirection(&mUnk_68c);
            }
            applied = 1;
        }
        if (mUnk_750 != 0 && mUnk_6b8.mBillboard != 0) {
            rideDescIndex = gPlayerMotions[motion].mRidePokemonDescIndex;
            if (mUnk_6b8.mDirectionMode != gPlayerMotions[rideDescIndex].mRidePokemonDirectionMode) {
                mUnk_6b8.mDirectionMode = gPlayerMotions[rideDescIndex].mRidePokemonDirectionMode;
                mUnk_6b8.mIsDirectionSet = 0;
            }
            if (mUnk_6b8.mBillboard != 0 && mUnk_6b8.mDataTable[rideDescIndex] != 0) {
                SetBillboardDataAndRestart(mUnk_6b8.mBillboard, mUnk_6b8.mDataTable[rideDescIndex]);
                mUnk_6b8.mAnimId = rideDescIndex;
                mUnk_6b8.mPrevFrameIndex = -1;
                mUnk_6b8.mFrameIndex = 0;
                mUnk_6b8.mFrameFraction = 0;
                UpdateBillboardDirection(&mUnk_6b8);
            }
        }
    }
    return applied;
}

void UnkStruct_02007bc4::SetMotion(s32 motion) {
    if (mUnk_67c != motion) {
        if (ApplyMotion(motion) != 0) {
            ResetOccasionalMotionTimer(motion);
        }
        mUnk_67c = motion;
    }
}

void UnkStruct_02007bc4::ResetOccasionalMotionTimer(s32 motion) {
    if (GetOccasionalMotion(motion) == 0) {
        mUnk_688 = 0;
    } else {
        mUnk_688 = mUnk_62c->mUnk_c8 + RandomBelow(&gMapMgr->mUnk_04, mUnk_62c->mUnk_ca - mUnk_62c->mUnk_c8);
    }
    mUnk_684 = 0;
}

void UnkStruct_02007bc4::UpdateOccasionalMotion() {
    s32 b;
    if (mUnk_684 != 0) {
        if (IsAnimEnding(&mUnk_2a8, mUnk_38) != 0) {
            ApplyMotion(mUnk_67c);
            ResetOccasionalMotionTimer(mUnk_67c);
        }
    } else if (mUnk_688 != 0) {
        if (IsOccasionalMotionAllowed() != 0) {
            mUnk_688 = mUnk_688 - 1;
            if (mUnk_688 == 0) {
                b = GetOccasionalMotion(mUnk_67c);
                if (ApplyMotion(b) != 0) {
                    mUnk_684 = b;
                }
            }
        }
    }
}

void UnkStruct_02007bc4::func_02012630(s32 enabled) {
    if (enabled == ((mUnk_418 & 0x800) != 0)) {
        return;
    }
    if (enabled != 0) {
        mUnk_418 = mUnk_418 | 0x800;
    } else {
        mUnk_418 = mUnk_418 & ~0x800;
    }
    if (enabled != 0) {
        SetCharacterHeading(this, mUnk_6b4);
        if (mUnk_750 != 0 && mUnk_6b8.mBillboard != 0) {
            SetRideHeading(mUnk_6b4);
        }
    } else {
        mUnk_6b4 = vfunc_138();
    }
}

void UnkStruct_02007bc4::func_02012574() {
    Vec3 v = *vfunc_130();
    s32 i;
    for (i = 0; i < 96; i++) {
        Vec3 *p = vfunc_130();
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.z = v.z - (i << 9);
        if (GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &v, 6) != 0) {
            break;
        }
    }
    v.z = v.z - 0x800;
    mUnk_734 = vfunc_130()->z - v.z;
}

BOOL UnkStruct_02007bc4::SetupFallPastCells() {
    Vec3 v = *vfunc_130();
    Vec3 w;
    Vec3 q;
    Vec3 r;
    MapColl s;
    s32 i;
    s32 j;
    SetVec(&w, 0, 0, 0x400);
    Vec3 *p = vfunc_130();
    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    r.z = q.z;
    r.x = q.x;
    r.y = q.y;
    r.z = q.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &r, 246) == 0) {
            break;
        }
        CopyVec(&q, &r);
        r.z = r.z + 0x1000;
    }
    if (i == 72) {
        mUnk_724 = v.x;
        mUnk_728 = v.y;
        mUnk_72c = v.z;
        return FALSE;
    }
    s = mUnk_2fc;
    s.mUnk_04 = s.mUnk_04 + 0x400;
    s.mRadius = AdjustProbeRadius(&s, s.mUnk_04);
    s.mCollisionMask.mCollision = 246;
    for (j = 0; j < 20; j++) {
        if (IsProbeAreaFree(&s, &q) != 0) {
            break;
        }
        q.z = q.z + 0x200;
    }
    mUnk_724 = q.x;
    mUnk_728 = q.y;
    mUnk_72c = q.z;
    q.y = v.y + (mUnk_72c - v.z);
    mUnk_384 = q.x;
    mUnk_388 = q.y;
    mUnk_38c = q.z;
    mUnk_70c = (mUnk_62c->mUnk_ac << 9) / 3600;
    return TRUE;
}

BOOL UnkStruct_02007bc4::StartFallPastCells() {
    s32 r = SetupFallPastCells();
    func_02005530(this, 0);
    return r;
}

BOOL UnkStruct_02007bc4::SetupJump(s32 cellsX, s32 cellsZ, s32 jumpKind) {
    mUnk_704 = jumpKind;
    s32 stepX = (cellsX << 12) / 2;
    s32 stepZ = (cellsZ << 12) / 2;
    Vec3 step;
    SetVec(&step, stepX, 0, stepZ);
    Vec3 *p = vfunc_130();
    mUnk_718 = p->x;
    mUnk_71c = p->y;
    mUnk_720 = p->z;
    Vec3 target;
    Vec3 spot;
    target.x = mUnk_718;
    target.y = mUnk_71c;
    target.z = mUnk_720;
    target.x += (cellsX * mUnk_62c->mUnk_68[mUnk_704].mDistanceCells) << 12;
    target.z += (cellsZ * mUnk_62c->mUnk_68[mUnk_704].mDistanceCells) << 12;
    spot.x = spot.y = spot.z = 0;
    s32 i;
    for (i = 0; i < 24; i++) {
        CopyVec(&spot, &target);
        if (IsProbeAreaFree(&mUnk_2fc, &spot) != 0) {
            break;
        }
        spot.z += mUnk_62c->mUnk_68[mUnk_704].mShiftCellsZ << 12;
        if (IsProbeAreaFree(&mUnk_2fc, &spot) != 0) {
            break;
        }
        spot.z += mUnk_62c->mUnk_68[mUnk_704].mShiftCellsZ << 13;
        if (IsProbeAreaFree(&mUnk_2fc, &spot) != 0) {
            break;
        }
        AddToVec(&target, &step);
    }
    if (i == 24) {
        return FALSE;
    }
    mUnk_724 = spot.x;
    mUnk_728 = spot.y;
    mUnk_72c = spot.z;
    mUnk_708 = (mUnk_62c->mUnk_68[mUnk_704].mRiseSpeed << 9) / 60;
    mUnk_70c = (mUnk_62c->mUnk_68[mUnk_704].mGravity << 9) / 3600;
    mUnk_714 = DivideFixed(mUnk_708, mUnk_70c) << 1;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return TRUE;
}

BOOL UnkStruct_02007bc4::SetupJumpDown() {
    Vec3 v0;
    SetVec(&v0, 0, 0, 0x800);
    Vec3 v1 = *vfunc_130();
    Vec3 v2;
    Vec3 v3;
    v2 = v1;
    v2.z += 0x1000;
    v3.x = v3.y = v3.z = 0;
    s32 i;
    for (i = 0; i < 72; i++) {
        CopyVec(&v3, &v2);
        if (IsProbeAreaFree(&mUnk_2fc, &v3) != 0) {
            break;
        }
        AddToVec(&v2, &v0);
    }
    if (i == 72) {
        return FALSE;
    }
    mUnk_724 = v3.x;
    mUnk_728 = v3.y;
    mUnk_72c = v3.z;
    v3.y = mUnk_72c - v1.z;
    mUnk_384 = v3.x;
    mUnk_388 = v3.y;
    mUnk_38c = v3.z;
    mUnk_708 = 0;
    mUnk_70c = (mUnk_62c->mUnk_68[1].mUnk_08 << 9) / 3600;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return TRUE;
}

BOOL UnkStruct_02007bc4::SetupJumpTo(Vec3 *goal) {
    Vec3 *p = vfunc_130();
    mUnk_718 = p->x;
    mUnk_71c = p->y;
    mUnk_720 = p->z;
    mUnk_724 = goal->x;
    mUnk_728 = goal->y;
    mUnk_72c = goal->z;
    mUnk_708 = 0;
    mUnk_708 = (mUnk_62c->mUnk_68[1].mRiseSpeed << 9) / 60;
    mUnk_70c = (mUnk_62c->mUnk_68[1].mGravity << 9) / 3600;
    mUnk_714 = DivideFixed(mUnk_708, mUnk_70c) << 1;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return TRUE;
}

BOOL UnkStruct_02007bc4::UpdateJump() {
    if (mUnk_60a < (mUnk_714 >> 12)) {
        s32 angle;
        s32 speed;
        Vec3 toGoal;
        Vec3 flatPosition;
        Vec3 remaining;
        Vec3 start;
        Vec3 v10;
        Vec3 v11;
        Vec3 v14;
        Vec3 v13;
        Vec3 v12;
        toGoal.x = mUnk_724;
        toGoal.y = mUnk_728;
        toGoal.z = mUnk_72c;
        start.x = mUnk_718;
        start.y = mUnk_71c;
        start.z = mUnk_720;
        SubtractFromVec(&toGoal, &start);
        if (GetVecLengthXZ(&toGoal) > 0) {
            SetCharacterHeading(this, FX_Atan2(-toGoal.x, -toGoal.z));
        }
        *(Unk02040480A *) &flatPosition = *(Unk02040480A *) vfunc_130();
        flatPosition.y = 0;
        remaining.x = remaining.y = remaining.z = 0;
        v10.x = mUnk_724;
        v10.y = mUnk_728;
        v10.z = mUnk_72c;
        CopyVec(&remaining, &v10);
        v11 = flatPosition;
        SubtractFromVec(&remaining, &v11);
        speed = DivideFixed(VEC_Mag(&remaining), mUnk_714 - (mUnk_60a << 12));
        angle = vfunc_138();
        s32 sine;
        if (angle >= 0) {
            sine = gSinCosTable[(((angle << 16) / 0x6488) & 0xffff) >> 4 << 1];
        } else {
            sine = -gSinCosTable[(((-angle << 16) / 0x6488) & 0xffff) >> 4 << 1];
        }
        v12.x = -sine;
        v12.y = 0;
        if (angle < 0) {
            angle = -angle;
        }
        v12.z = -gSinCosTable[((((angle << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
        *(Unk02040480A *) &v13 = *(Unk02040480A *) &v12;
        v14 = v13;
        CopyVec(&mUnk_650, &v14);
        ScaleVec(&mUnk_650, speed);
        mUnk_708 = mUnk_708 - mUnk_70c;
        mUnk_710 = mUnk_710 + mUnk_708;
        mUnk_65c = mUnk_710 - vfunc_130()->y;
        return FALSE;
    }
    mUnk_65c = 0;
    ClearVelocity();
    mUnk_384 = mUnk_724;
    mUnk_388 = mUnk_728;
    mUnk_38c = mUnk_72c;
    return TRUE;
}

BOOL UnkStruct_02007bc4::SetupFall() {
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 *p = vfunc_130();
    Vec3 *b;
    v0.x = p->x;
    v0.y = p->y;
    v0.z = p->z;
    v1.x = v0.x;
    v1.y = v0.y;
    v1.z = v0.z;
    s32 i;
    for (i = 1; i < 8; i++) {
        v1.x -= 0x600;
        if (GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &v1, 64) == 0) {
            v1.x += 0x600;
            break;
        }
    }

    v2.x = v0.x;
    v2.y = v0.y;
    v2.z = v0.z;
    for (i = 1; i < 8; i++) {
        v2.x += 0x600;
        if (GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &v2, 64) == 0) {
            v2.x -= 0x600;
            break;
        }
    }

    v0.x = v1.x + v2.x >> 1;
    v3.x = v0.x;
    v3.y = v0.y;
    v3.z = v0.z;
    s32 f = 1;
    for (i = 1; i < 3; i++) {
        v3.z += 0x1000;
        if (GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &v3, 64) == 0) {
            f = 0;
            break;
        }
    }

    s32 g = v0.z & -0x1000;
    v0.z = g;
    Vec3 v4 = v0;
    if (f != 0) {
        Vec3 v5;
        Vec3 v6;
        Vec3 v7;
        v5.x = v0.x;
        v5.y = v0.y;
        v5.z = g;
        for (i = 0; i < 24; i++) {
            v5.z += 0x1000;
            v6.x = v5.x;
            v6.y = v5.y;
            v6.z = v5.z;
            v6.x += 0x1000;
            v7.x = v5.x;
            v7.y = v5.y;
            v7.z = v5.z;
            v7.x -= 0x1000;
            if (GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &v5, 64) == 0 ||
                GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &v6, 64) == 0 ||
                GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &v7, 64) == 0) {
                v5.z -= 0x1000;
            }
        }

        v5.z -= 0x1000;
        if (v5.z < v4.z) {
            v5.z = v4.z;
        }
        Vec3 *r = CopyVec(&v0, &v5);
        mUnk_724 = r->x;
        mUnk_728 = r->y;
        mUnk_72c = r->z;
    } else {
        b = (Vec3 *) (&v4);
        mUnk_724 = b->x;
        mUnk_728 = v4.y;
        mUnk_72c = v4.z;
    }
    v0.y = mUnk_72c - v4.z;
    mUnk_384 = v0.x;
    mUnk_388 = v0.y;
    mUnk_38c = v0.z;
    mUnk_708 = 0;
    mUnk_70c = (mUnk_62c->mUnk_68[1].mUnk_08 << 9) / 3600;
    mUnk_710 = 0;
    func_02005530(this, 0);
    return TRUE;
}

BOOL UnkStruct_02007bc4::FindFreeSpotBelow(Vec3 *spot) {
    s32 i;
    s32 mask = mUnk_2fc.mCollisionMask.mCollision | 0x10000010;
    Vec3 step;
    SetVec(&step, 0, 0, 0x400);
    Vec3 *p = vfunc_130();
    Vec3 clearSpot;
    clearSpot.x = p->x;
    clearSpot.y = p->y;
    clearSpot.z = p->z;
    Vec3 probeSpot;
    probeSpot.x = clearSpot.x;
    probeSpot.y = clearSpot.y;
    probeSpot.z = clearSpot.z;
    probeSpot.z = clearSpot.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &probeSpot, mask) == 0) {
            break;
        }
        CopyVec(&clearSpot, &probeSpot);
        probeSpot.z += 0x1000;
    }
    if (i == 72) {
        return FALSE;
    }
    while (clearSpot.z < probeSpot.z) {
        if (GetProbeNonFlowCollisionBitsAt(&mUnk_2fc, &clearSpot, mask) == 0) {
            break;
        }
        clearSpot.z += 0x80;
    }
    spot->x = clearSpot.x;
    spot->y = clearSpot.y;
    spot->z = clearSpot.z;
    return TRUE;
}

s32 UnkStruct_02007bc4::func_020117f4() {
    vfunc_134(0x3244);
    func_02005530(this, 0);
    return TRUE;
}

s32 UnkStruct_02007bc4::func_020117bc() {
    vfunc_134(0x3244);
    func_02005530(this, 1);
    mUnk_660 = 0;
    return TRUE;
}

BOOL UnkStruct_02007bc4::TryStartJump() {
    s32 angleDiff;
    s32 cellFlags;
    if (mUnk_600 != 0 && mUnk_5f0 != 0x26 && mUnk_5f0 != 0x28) {
        cellFlags = mUnk_604;
        if (cellFlags & 0x100) {
            angleDiff = 0x3244 - vfunc_138();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mUnk_62c->mUnk_64 * 7 && func_020051fc(this) < -0x2aa && SetupJump(0, 1, 0) != 0) {
                vfunc_134(0x3244);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x400) {
            angleDiff = -0x1922 - vfunc_138();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mUnk_62c->mUnk_64 * 7 && func_02005208(this) > 0x2aa && SetupJump(1, 0, 0) != 0) {
                vfunc_134(-0x1922);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x200) {
            angleDiff = 0x1922 - vfunc_138();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mUnk_62c->mUnk_64 * 7 && func_02005208(this) < -0x2aa && SetupJump(-1, 0, 0) != 0) {
                vfunc_134(0x1922);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x800) {
            angleDiff = 0x3244 - vfunc_138();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mUnk_62c->mUnk_68[0].mUnk_08 * 7 && func_020051fc(this) < -0x2aa &&
                SetupJump(0, 1, 1) != 0) {
                vfunc_134(0x3244);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x2000) {
            angleDiff = -0x1922 - vfunc_138();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mUnk_62c->mUnk_68[0].mUnk_08 * 7 && func_02005208(this) > 0x2aa &&
                SetupJump(1, 0, 1) != 0) {
                vfunc_134(-0x1922);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x1000) {
            angleDiff = 0x1922 - vfunc_138();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mUnk_62c->mUnk_68[0].mUnk_08 * 7 && func_02005208(this) < -0x2aa &&
                SetupJump(-1, 0, 1) != 0) {
                vfunc_134(0x1922);
                EnterState38();
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL UnkStruct_02007bc4::TryJumpDown() {
    if (mUnk_600 != 0 && mUnk_5f0 != 40 && (mUnk_604 & 0x20)) {
        s32 b = 0x3244 - vfunc_138();
        if (b > 0x3244) {
            b -= ((b + 0x3244) / 0x6488) * 0x6488;
        } else if (b < -0x3244) {
            s32 c;
            if (b < 0) {
                c = -b;
            } else {
                c = b;
            }
            b += ((c + 0x3244) / 0x6488) * 0x6488;
        }
        if (b < 0) {
            b = -b;
        }
        if (b < 210 && func_020051fc(this) < -682 && SetupJumpDown() != 0) {
            vfunc_134(0x3244);
            EnterState41();
            return TRUE;
        }
    }
    return FALSE;
}

BOOL UnkStruct_02007bc4::TryStartFall() {
    if (mUnk_48c != 1) {
        return FALSE;
    }
    if (mUnk_60c != 0) {
        return FALSE;
    }
    if (mUnk_600 != 0 && mUnk_5f0 != 40 && (mUnk_604 & 0x40) && SetupFall() != 0) {
        EnterState45();
        return TRUE;
    }
    return FALSE;
}

BOOL UnkStruct_02007bc4::IsAtLadderTop() {
    Vec3 v = *vfunc_130();
    v.z -= 0x4000;
    if ((GetProbeNonFlowCollisionAt(&mUnk_2fc, &v) & 0x90) == 0) {
        if (IsProbeAreaFree(&mUnk_2fc, &v) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsOffLadder(Unk02003260A *character) {
    return (character->mUnk_604 & 0x90) == 0;
}

s32 GetLadderStepFgm(s32 terrain) {
    if (terrain & 1) {
        return 24;
    }
    if (terrain & 2) {
        return 64;
    }
    if (terrain & 0x200) {
        return 26;
    }
    return 0;
}

void ModeBase::func_v115(s32 b) {}

void ModeMgr::func_v115(s32 value) {
    if (mUnk_00064 != NULL) {
        mUnk_00064->func_v115(value);
    }
}

s32 ModeBase::func_v66() {
    return 0;
}

s32 ModeMgr::func_v66() {
    if (mUnk_00064 == NULL) {
        return 0;
    }
    return mUnk_00064->func_v66();
}

BOOL UnkStruct_02007bc4::TryUseLadder() {
    if (mUnk_600 != 0 && mUnk_5f0 != 7 && mUnk_5f0 != 34 && mUnk_5f0 != 35 && mUnk_5f0 != 30 && mUnk_5f0 != 31) {
        if (mUnk_604 & 4) {
            return FALSE;
        }
        if (IsOffLadder(this) == 0) {
            if (mUnk_60d != 0) {
                func_020117f4();
                EnterLadderState();
                return TRUE;
            }
            Vec3 v;
            Vec3 w;
            Vec3 *p = vfunc_130();
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            Vec3 *q = &mUnk_390;
            w.x = q->x;
            w.y = q->y;
            w.z = q->z;
            SubtractFromVec(&v, &w);
            v.y = 0;
            if (mUnk_48c == 1 && (mUnk_604 & 0x80)) {
                if (v.z > 0) {
                    data_020f18c8->vfunc_115(mUnk_558);
                    EnterState31();
                } else {
                    if (data_020f18c8->vfunc_66() != 0) {
                        return FALSE;
                    }
                    data_020f18c8->vfunc_115(mUnk_558);
                    EnterState30();
                }
                return TRUE;
            }
            if (v.z > 0) {
                func_020117f4();
                EnterLadderDownState();
            } else {
                func_020117f4();
                EnterLadderState();
                s32 r = GetProbeTerrainAt(&mUnk_2fc, vfunc_130());
                mUnk_508[0].func_v2(GetLadderStepFgm(r));
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL UnkStruct_02007bc4::TryEnterState63() {
    if (mUnk_2f8 != NULL && mUnk_2f8->mUnk_04 == 61 && mUnk_600 != 0 &&
        (mUnk_5f0 == 1 || ((u32) (mUnk_5f0 - 3) <= 3)) && func_020117bc() != 0) {
        EnterState63();
        return TRUE;
    }
    return FALSE;
}

s32 UnkStruct_02007bc4::IsFreeAtOffset(Vec3 *position, s32 offsetX, s32 offsetZ) {
    Vec3 spot;
    spot.x = position->x + (offsetX << 9);
    spot.y = position->y;
    spot.z = position->z + (offsetZ << 9);
    return IsProbeAreaFree(&mUnk_2fc, &spot);
}

s32 FindFreeSide(UnkStruct_02007bc4 *a, Vec3 *b, Vec3 *c) {
    s32 i = 1;
    s32 j = 1;
    s32 k = 1;
    while (i < 32) {
        s32 c = a->IsFreeAtOffset(b, i, j);
        s32 d = a->IsFreeAtOffset(b, -i, k);
        if (c != 0) {
            return 0x1000;
        }
        if (d != 0) {
            return -0x1000;
        }
        i += 4;
    }
    return 0;
}

void UnkStruct_02007bc4::SetStatusValues(Unk02003260E status) {
    u16 prevFlags = mUnk_5fe;
    mUnk_5f4 = status.mUnk_00;
    mUnk_5f6 = status.mUnk_02;
    mUnk_5f8 = status.mUnk_04;
    mUnk_5fa = status.mUnk_06;
    mUnk_5fc = status.mUnk_08;
    mUnk_5fe = status.mUnk_0a;
    if ((prevFlags & 1) == 0 && (mUnk_5fe & 1) != 0) {
        func_0200820c(0);
    }
}

void UnkStruct_02007bc4::func_02010ba4() {
    u16 b = RandomBelow(&gMapMgr->mUnk_04, 360) + 600;
    if (mUnk_5fa < b) {
        mUnk_5fa = b;
    }
    func_02010b58();
}

void UnkStruct_02007bc4::func_02010b58() {
    mUnk_6e4 = RandomBelow(&gMapMgr->mUnk_04, 360) + 120;
    mUnk_6e6 = RandomBelow(&gMapMgr->mUnk_04, 3);
}

void UnkStruct_02007bc4::StartSlowTimer() {
    u16 b = RandomBelow(&gMapMgr->mUnk_04, 1200) + 1200;
    if (mUnk_5fc < b) {
        mUnk_5fc = b;
    }
}

void UnkStruct_02007bc4::vfunc_14c(HitArea *area) {
    s32 knockedBack;
    s32 statused;
    s32 pushedBack;
    s32 typeBits = area->mKindBits;
    if (mUnk_615 != 0) {
        return;
    }
    if (mUnk_617 != 0) {
        return;
    }
    if (mUnk_61a != 0) {
        return;
    }
    pushedBack = statused = knockedBack = 0;
    if (typeBits & 0x100000) {
        knockedBack = 1;
    }
    if (typeBits & 0x400000) {
        func_02010ba4();
        func_02004f14(this, 1);
        statused = 1;
    }
    if (typeBits & 0x80) {
        StartSlowTimer();
        func_02005008(this, 1);
        statused = 1;
    }
    if (typeBits & 0x80000) {
        pushedBack = 1;
    }
    Vec3 v;
    Vec3 w;
    Vec3 *p = vfunc_130();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    w.x = area->mPosX;
    w.y = area->mPosY;
    w.z = area->mPosZ;
    SubtractFromVec(&v, &w);
    if (knockedBack != 0) {
        if (IsZeroVec(&v) == 0) {
            ResizeVec(&v, (mUnk_62c->mUnk_a8 << 12) / 100);
        }
        v.y = (mUnk_62c->mUnk_aa << 9) / 60;
        if (mUnk_750 != 0) {
            EnterRideDamageState(&v, (mUnk_62c->mUnk_ac << 9) / 3600);
        } else {
            EnterDamageState(&v, (mUnk_62c->mUnk_ac << 9) / 3600);
        }
        func_02004ed4(1);
        mUnk_610 = mUnk_62c->mUnk_a4;
        s32 g = mUnk_62c->mUnk_ae;
        mUnk_618 = g;
        if (g > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
    } else if (statused != 0) {
        if (IsZeroVec(&v) == 0) {
            ResizeVec(&v, (mUnk_62c->mUnk_b4 << 12) / 100);
        }
        v.y = (mUnk_62c->mUnk_b6 << 9) / 60;
        if (mUnk_750 != 0) {
            EnterRideDamageState(&v, (mUnk_62c->mUnk_b8 << 9) / 3600);
        } else {
            EnterDamageState(&v, (mUnk_62c->mUnk_b8 << 9) / 3600);
        }
        mUnk_610 = mUnk_62c->mUnk_b0;
        s32 g = mUnk_62c->mUnk_ba;
        mUnk_618 = g;
        if (g > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
    } else if (pushedBack != 0) {
        if (IsZeroVec(&v) == 0) {
            ResizeVec(&v, 0x199);
        }
        v.y = 0x300;
        EnterState50(&v);
    }
}

void Player::func_020024b0() {}

Vec3 Player::func_02002434() {
    Vec3 v;
    Vec3 w;
    SetVec(&v, mUnk_550->mUnk_0c << 9, mUnk_550->mUnk_0d << 9, 0);
    w.x = mUnk_670;
    w.y = mUnk_674;
    w.z = mUnk_678;
    AddToVec(&v, &w);
    return v;
}

void Player::func_020024e4() {
    mUnk_61a = 60;
}

void UnkStruct_02007bc4::func_02010718(s32 damageKind) {
    func_02012c44(this);
    if (damageKind == 3 || damageKind == 4 || damageKind == 1) {
        s32 c = mUnk_62c->mUnk_96;
        mUnk_618 = c;
        if (c > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
        func_02012c44(this);
    } else if (damageKind == 2) {
        s32 c = mUnk_62c->mUnk_a2;
        mUnk_618 = c;
        if (c > 0) {
            mUnk_615 = 1;
        } else {
            mUnk_615 = 0;
        }
        func_02012c44(this);
    }
}

s32 Player::func_v70(s32 b, s32 c) {
    Character::func_v70(b, c);
    return 1;
}

s32 UnkStruct_02007bc4::func_020105f4(s32 b) {
    MapSpawnMgr *d;
    s32 e;
    s32 f;
    if (mUnk_48c == 2) {
        if (func_0200405c((Character *) this) == 0) {
            return 0;
        }
    }
    if (((Character *) this)->Character::func_02003e88(b) != 0) {
        return 1;
    }
    if (mUnk_48c != 1 && mUnk_48c == 2) {
        if (mUnk_560 != -1) {
            d = mUnk_2f8->mUnk_19e4;
            if (d != NULL) {
                e = GetSpawnTalkScriptId(d, mUnk_560);
                f = GetSpawnTalkMessageId(d, mUnk_560);
                if (e != 0) {
                    data_020f18c8->vfunc_112(b, e, this, 0);
                    return 1;
                }
                if (f != 0) {
                    data_020f18c8->vfunc_30(b, f, this);
                    return 1;
                }
            }
        }
    }
    return 0;
}

void Player::vfunc_14() {
    UnkStruct_02007bc4 *a = (UnkStruct_02007bc4 *) this;
    if (a->mUnk_2f8 != NULL) {
        Unk02040018F q = GetMapScreenPosition(&a->mUnk_2f8, a->vfunc_130());
        s32 x = q.mUnk_00;
        s32 y = q.mUnk_04;
        if (a->mUnk_48c == 1) {
            a->mUnk_35c = x;
            a->mUnk_360 = *(s32 *) &q.mUnk_04 - 20;
        } else {
            s32 t = a->mUnk_550->mUnk_09;
            a->mUnk_35c = x;
            a->mUnk_360 = y - t;
        }
        a->mUnk_364 = a->vfunc_130()->z;
    }
}

s32 UnkStruct_02007bc4::GetPartyIndex() {
    return mUnk_558;
}

void UnkStruct_02007bc4::NopPlayerUpdate() {}

void StartJumpFgm(MapFgmHandle *handles) {
    handles->func_v2(47);
}

void StartFallFgm(MapFgmHandle *handles) {
    (handles + 1)->func_v2(46);
}

void StartLandingFgm(MapFgmHandle *handles) {
    handles->func_v2(11);
    (handles + 1)->func_v4(0);
}

void UnkStruct_02007bc4::ReleaseRide() {
    if (mUnk_750 != 0) {
        if (mUnk_760 != NULL) {
            ReleaseDataFileRef(mUnk_760);
            mUnk_760 = NULL;
        }
        if (mUnk_6e0 != NULL) {
            FreeBillboard(gBillboardPool, mUnk_6e0);
            mUnk_6e0 = NULL;
        }
        ResetBillboardAnimator(&mUnk_6b8);
        if (mUnk_550->mUnk_05 != 0) {
            mUnk_8c |= 4;
        } else {
            mUnk_8c &= ~4;
        }
    }
    mUnk_750 = 0;
    SetupMoveParams();
}

void UnkStruct_02007bc4::SetupRide(s32 rideKind, s32 loadFile) {
    Vec3 v;
    if (loadFile != 0) {
        if (mUnk_750 != 0) {
            ReleaseRide();
        }
        if (rideKind != 0) {
            mUnk_6e0 = AllocBillboard(gBillboardPool);
            if (mUnk_6e0 != NULL) {
                const RideData *e = &gRideData[rideKind];
                const void *d = e->mPath;
                if (mUnk_760 == NULL) {
                    mUnk_760 = new (&mUnk_764) CachedDataFileRef;
                }
                func_02005420(mUnk_760, mUnk_6e0, d, gPlayerObjDescNames, 31, mUnk_76c, 1);
                SetVec(&v, 0x10000, 0x10000, 0x1000);
                Billboard *q = mUnk_6e0;
                q->mUnk_70.x = v.x;
                q->mUnk_70.y = v.y;
                q->mUnk_70.z = v.z;
                SetZSortPolygonAttr(mUnk_6e0, 0, 0, 3, 21, 30, 0);
                Billboard *p = mUnk_6e0;
                ResetBillboardAnimator(&mUnk_6b8);
                mUnk_6b8.mBillboard = p;
                mUnk_6b8.mDataTable = mUnk_76c;
            }
        }
    }
    mUnk_750 = rideKind;
    mUnk_8c |= 4;
    SetupMoveParams();
}

void UnkStruct_02007bc4::ReleaseExtraBillboard() {
    if (mUnk_6e0 != NULL) {
        FreeBillboard(gBillboardPool, mUnk_6e0);
        mUnk_6e0 = NULL;
    }
    ResetBillboardAnimator(&mUnk_6b8);
}

void UnkStruct_02007bc4::CreatePoseKoBillboard() {
    Vec3 v;
    if (mUnk_6e0 != NULL) {
        ReleaseExtraBillboard();
    }
    if (mUnk_574[19] != 0) {
        mUnk_6e0 = AllocBillboard(gBillboardPool);
        if (mUnk_6e0 != NULL) {
            func_02005450(mUnk_6e0, mUnk_574, 31, 1);
            SetVec(&v, 0x10000, 0x10000, 0x1000);
            Billboard *q = mUnk_6e0;
            q->mUnk_70.x = v.x;
            q->mUnk_70.y = v.y;
            q->mUnk_70.z = v.z;
            SetZSortPolygonAttr(mUnk_6e0, 0, 0, 3, 21, 30, 0);
            Billboard *p = mUnk_6e0;
            ResetBillboardAnimator(&mUnk_6b8);
            mUnk_6b8.mBillboard = p;
            mUnk_6b8.mDataTable = mUnk_574;
            if (mUnk_6b8.mBillboard != 0) {
                Unk02007048B *r = mUnk_6b8.mDataTable[19];
                if (r != NULL) {
                    SetBillboardDataAndRestart(mUnk_6b8.mBillboard, r);
                    mUnk_6b8.mAnimId = 19;
                    mUnk_6b8.mPrevFrameIndex = -1;
                    mUnk_6b8.mFrameIndex = 0;
                    mUnk_6b8.mFrameFraction = 0;
                    UpdateBillboardDirection(&mUnk_6b8);
                }
            }
        }
    }
}

void UnkStruct_02007bc4::ResetStateFields() {
    mUnk_600 = 0;
    mUnk_616 = 0;
    mUnk_670 = mUnk_674 = mUnk_678 = 0;
    mUnk_702 = 0;
    mUnk_41f = 30;
    mUnk_3d0 = mUnk_640;
}

void UnkStruct_02007bc4::EnterRestState() {
    mUnk_5f0 = 1;
    mUnk_60a = 0;
    SetMotion(1);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterState2() {
    mUnk_5f0 = 2;
    mUnk_60a = 0;
    SetMotion(20);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterState3() {
    mUnk_5f0 = 3;
    mUnk_60a = 0;
    SetMotion(1);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterWalkState() {
    mUnk_5f0 = 4;
    mUnk_60a = 0;
    SetMotion(3);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterState5() {
    mUnk_5f0 = 5;
    mUnk_60a = 0;
    SetMotion(3);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::EnterState6() {
    mUnk_5f0 = 6;
    mUnk_60a = 0;
    SetMotion(3);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::EnterLadderState() {
    mUnk_5f0 = 7;
    mUnk_60a = 0;
    SetMotion(8);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterLadderUpState() {
    Unk0200fe80A v;
    Vec3 w;
    Vec3 x;
    mUnk_5f0 = 34;
    mUnk_60a = 0;
    SetMotion(9);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
    w = *vfunc_130();
    CopyVec(&mUnk_738, &w);
    mUnk_738.z = mUnk_738.z - 0x4000;
    x = *vfunc_130();
    CopyVec(&mUnk_744, &x);
    SubtractFromVec(&mUnk_744, &mUnk_738);
    v = *(Unk0200fe80A *) vfunc_130();
    v.m.z = v.m.z - 0x3000;
    mUnk_384 = v.m.x;
    mUnk_388 = v.m.y;
    mUnk_38c = v.m.z;
}

void UnkStruct_02007bc4::EnterLadderDownState() {
    Vec3 v;
    Vec3 w;
    mUnk_5f0 = 35;
    mUnk_60a = 0;
    SetMotion(10);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
    v = *vfunc_130();
    CopyVec(&mUnk_738, &v);
    mUnk_738.z = mUnk_738.z + 0x4000;
    w = *vfunc_130();
    CopyVec(&mUnk_744, &w);
    SubtractFromVec(&mUnk_744, &mUnk_738);
}

void UnkStruct_02007bc4::EnterState30() {
    mUnk_5f0 = 30;
    mUnk_60a = 0;
    SetMotion(1);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
    SetCharacterHeading(this, 0);
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::EnterState31() {
    mUnk_5f0 = 31;
    mUnk_60a = 0;
    SetMotion(1);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
    SetCharacterHeading(this, 0x3244);
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::EnterState38() {
    mUnk_5f0 = 38;
    mUnk_60a = 0;
    SetMotion(1);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterState39() {
    mUnk_5f0 = 39;
    mUnk_60a = 0;
    SetMotion(3);
    ResetStateFields();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::EnterState41() {
    mUnk_5f0 = 41;
    mUnk_60a = 0;
    SetMotion(7);
    ResetStateFields();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::EnterState42() {
    mUnk_5f0 = 42;
    mUnk_60a = 0;
    SetMotion(7);
    ResetStateFields();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::EnterState43() {
    mUnk_5f0 = 43;
    mUnk_60a = 0;
    SetMotion(6);
    ResetStateFields();
    mUnk_601 = 0;
}

void UnkStruct_02007bc4::EnterState44() {
    mUnk_5f0 = 44;
    mUnk_60a = 0;
    SetMotion(6);
    ResetStateFields();
}

void UnkStruct_02007bc4::EnterState45() {
    mUnk_5f0 = 45;
    mUnk_60a = 0;
    SetMotion(6);
    ResetStateFields();
    mUnk_601 = 0;
    StartFallFgm(mUnk_508);
}

void UnkStruct_02007bc4::EnterLandingState(u32 frames) {
    mUnk_5f0 = 40;
    mUnk_60a = 0;
    SetMotion(11);
    ResetStateFields();
    mUnk_600 = 1;
    mUnk_730 = frames;
}

void UnkStruct_02007bc4::EnterStandLandingState(u32 frames) {
    mUnk_5f0 = 40;
    mUnk_60a = 0;
    SetMotion(1);
    ResetStateFields();
    mUnk_601 = 1;
    mUnk_600 = 1;
    mUnk_730 = frames;
}

void UnkStruct_02007bc4::EnterDamageStateStill() {
    mUnk_5f0 = 46;
    mUnk_60a = 0;
    SetMotion(5);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_616 = 1;
    mUnk_620 = mUnk_624 = mUnk_628 = 0;
    mUnk_61c = 0;
}

void UnkStruct_02007bc4::EnterDamageState(Vec3 *push, s32 gravity) {
    mUnk_5f0 = 46;
    mUnk_60a = 0;
    SetMotion(5);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_620 = push->x;
    mUnk_624 = push->y;
    mUnk_628 = push->z;
    mUnk_61c = gravity;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    func_02005530(this, 0);
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::EnterRideDamageStateStill() {
    mUnk_5f0 = 23;
    mUnk_60a = 0;
    SetMotion(16);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_616 = 1;
    mUnk_620 = mUnk_624 = mUnk_628 = 0;
    mUnk_61c = 0;
}

void UnkStruct_02007bc4::EnterRideDamageState(Vec3 *push, s32 gravity) {
    mUnk_5f0 = 23;
    mUnk_60a = 0;
    SetMotion(16);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_620 = push->x;
    mUnk_624 = push->y;
    mUnk_628 = push->z;
    mUnk_61c = gravity;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::EnterState47() {
    mUnk_5f0 = 47;
    mUnk_60a = 0;
    SetMotion(6);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::EnterState48(Vec3 *push) {
    mUnk_5f0 = 48;
    mUnk_60a = 0;
    SetMotion(7);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_620 = push->x;
    mUnk_624 = push->y;
    mUnk_628 = push->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    func_02005530(this, 0);
    mUnk_610 = mUnk_62c->mUnk_8c;
    s32 c = mUnk_62c->mUnk_96;
    mUnk_618 = c;
    if (c > 0) {
        mUnk_615 = 1;
    } else {
        mUnk_615 = 0;
    }
}

void UnkStruct_02007bc4::EnterState49(Vec3 *push) {
    mUnk_5f0 = 49;
    mUnk_60a = 0;
    SetMotion(5);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_620 = push->x;
    mUnk_624 = push->y;
    mUnk_628 = push->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    func_02005530(this, 0);
    func_02004ed4(1);
    mUnk_610 = mUnk_62c->mUnk_98;
    s32 c = mUnk_62c->mUnk_a2;
    mUnk_618 = c;
    if (c > 0) {
        mUnk_615 = 1;
    } else {
        mUnk_615 = 0;
    }
}

void UnkStruct_02007bc4::EnterState50(Vec3 *push) {
    mUnk_5f0 = 50;
    mUnk_60a = 0;
    SetMotion(6);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_620 = push->x;
    mUnk_624 = push->y;
    mUnk_628 = push->z;
    mUnk_61c = (mUnk_62c->mUnk_ac << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    func_02005530(this, 0);
    func_02004ed4(1);
    mUnk_610 = 0;
    mUnk_618 = 60;
    mUnk_615 = 1;
    mUnk_616 = 1;
}

void UnkStruct_02007bc4::EnterState51() {
    mUnk_5f0 = 51;
    mUnk_60a = 0;
    SetMotion(1);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_600 = 1;
    func_02005530(this, 0);
    func_02004ed4(1);
}

void UnkStruct_02007bc4::EnterState20() {
    mUnk_5f0 = 20;
    mUnk_60a = 0;
    SetMotion(14);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterState21() {
    mUnk_5f0 = 21;
    mUnk_60a = 0;
    SetMotion(15);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_600 = 1;
    mUnk_3d0 = mUnk_64c;
}

void UnkStruct_02007bc4::EnterState18() {
    mUnk_5f0 = 18;
    mUnk_60a = 0;
    SetMotion(1);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterState19() {
    mUnk_5f0 = 19;
    mUnk_60a = 0;
    SetMotion(12);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::EnterState22() {
    ReleaseRide();
    mUnk_5f0 = 22;
    mUnk_60a = 0;
    SetMotion(7);
    ResetStateFields();
    mUnk_601 = 0;
    mUnk_600 = 1;
    Unk02003260A *b = func_02008488();
    if (b != NULL) {
        if (mUnk_75c != 0) {
            b->vfunc_70();
        } else {
            RemoveMemberCharacter(&gGameData->mParties[mUnk_558], b);
        }
    }
    SetupJumpTo(vfunc_130());
}
