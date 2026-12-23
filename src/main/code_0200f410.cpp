#pragma thumb off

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

static char gPlayerFallObjDescName[] = "fallObjDesc";

static char gPlayerHoverObjDescName[] = "hoverObjDesc";

static char gPlayerRideObjDescName[] = "rideObjDesc";

static char gPlayerCatchObjDescName[] = "catchObjDesc";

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

static char gPlayerStandObjDescName[] = "standObjDesc";

static char gPlayerPoseObjDescName[] = "poseObjDesc";

static const ObjDescName gPlayerObjDescNames[31] = {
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

static inline void RemoveCharacterFromList(Player *character) {
    if (character->mListHead != NULL) {
        if (character->mPrevCharacter != NULL) {
            character->mPrevCharacter->mNextCharacter = character->mNextCharacter;
        }
        if (character->mNextCharacter != NULL) {
            character->mNextCharacter->mPrevCharacter = character->mPrevCharacter;
        }
        if (character->mListHead->mFirst == character) {
            character->mListHead->mFirst = character->mNextCharacter;
        }
        character->mListHead = NULL;
    }
}

void SetCharacterHeading(Player *character, s32 heading) {
    character->mCharacterHeading = heading;
    if (character->mCharacterFlags & 0x800) {
        character->mAnimator.mAngle = heading;
        character->mAnimator.mIsDirectionSet = 0;
    }
}

void Player::SetRideHeading(s32 heading) {
    if (mCharacterFlags & 0x800) {
        mRideAnimator.mAngle = heading;
        mRideAnimator.mIsDirectionSet = 0;
    }
}

BOOL IsMenuOpenAllowed(Player *character) {
    MapParams *record;
    s32 isBlocked;
    if (character->mAccessMap != NULL) {
        record = character->mAccessMap->mParams;
        if (record != NULL) {
            isBlocked = record->mPlayerActionsDisabled != 0;
        } else {
            isBlocked = 0;
        }
        if (isBlocked != 0) {
            return 0;
        }
    }
    enum Unk02014038A { Unk02014038A_0 };
    Unk02014038A state = (Unk02014038A) character->mState;
    return gPlayerStateFlags[state].mFlags[0];
}

BOOL IsTouchAllowed(Player *character) {
    MapParams *record;
    s32 isBlocked;
    if (character->mAccessMap != NULL) {
        record = character->mAccessMap->mParams;
        if (record != NULL) {
            isBlocked = record->mPlayerActionsDisabled != 0;
        } else {
            isBlocked = 0;
        }
        if (isBlocked != 0) {
            return 0;
        }
    }
    enum Unk02013fdcA { Unk02013fdcA_0 };
    Unk02013fdcA state = (Unk02013fdcA) character->mState;
    return gPlayerStateFlags[state].mFlags[1];
}

BOOL IsMemberRecallAllowed(Player *character) {
    MapParams *record;
    if (character->mAccessMap != NULL) {
        record = character->mAccessMap->mParams;
        if ((record != NULL ? record->mPlayerActionsDisabled != 0 : 0) != 0) {
            return 0;
        }
    }
    enum Unk02013f80A { Unk02013f80A_0 };
    Unk02013f80A state = (Unk02013f80A) character->mState;
    return gPlayerStateFlags[state].mFlags[15];
}

// Using a recall ladder calls the members back.
BOOL IsOnRecallLadder(Player *character) {
    return (character->mCollisionBits & 0x80) != 0;
}

s32 Player::GetOccasionalMotion(s32 motion) {
    return gPlayerMotions[motion].mOccasionalMotion;
}

BOOL Player::IsOccasionalMotionAllowed() {
    s32 nextMotion;
    if (mControl != NULL) {
        return FALSE;
    }
    if (mOccasionalMotion != 0) {
        return FALSE;
    }
    nextMotion = GetOccasionalMotion(mMotion);
    if (nextMotion == 0) {
        return FALSE;
    }
    if (nextMotion == mMotion) {
        return FALSE;
    }
    return mObjDescs[nextMotion] != 0;
}

void Player::SetupBodyRadius() {
    mBodyRadius = mCharacterData->mBodyRadius << 9;
}

void Player::SetupProbeRadius() {
    s32 radius = mCharacterData->mProbeRadius << 9;
    MapColl::mUnroundedRadius = radius;
    mRadius = AdjustProbeRadius(*this, radius);
}

void Player::SetupMoveParams() {
    s32 rideKind = mRideKind;
    s32 radius;
    mCollisionMask.mCollision = 6;
    if (rideKind == 1) {
        mBaseTurnPerFrame = (mPlayerParams->mDodoTurnDegrees * 0x6488 / 0x168) / 0x3c;
        mSpeedEaseLimit = (mPlayerParams->mDodoSpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mDodoWalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mDodoWalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mDodoWalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mDodoRunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mDodoRunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mDodoRunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = 4;
        radius = mPlayerParams->mDodoProbeRadius << 9;
        MapColl::mUnroundedRadius = radius;
        mRadius = AdjustProbeRadius(*this, radius);
        mBodyRadius = mPlayerParams->mDodoBodyRadius << 9;
    } else if (rideKind == 2) {
        mBaseTurnPerFrame = (mPlayerParams->mDodorioTurnDegrees * 0x6488 / 0x168) / 0x3c;
        mSpeedEaseLimit = (mPlayerParams->mDodorioSpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mDodorioWalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mDodorioWalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mDodorioWalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mDodorioRunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mDodorioRunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mDodorioRunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = 4;
        radius = mPlayerParams->mDodorioProbeRadius << 9;
        MapColl::mUnroundedRadius = radius;
        mRadius = AdjustProbeRadius(*this, radius);
        mBodyRadius = mPlayerParams->mDodorioBodyRadius << 9;
    } else if (rideKind == 3) {
        mBaseTurnPerFrame = (mPlayerParams->mLaplaceTurnDegrees * 0x6488 / 0x168) / 0x3c;
        mSpeedEaseLimit = (mPlayerParams->mLaplaceSpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mLaplaceWalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mLaplaceWalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mLaplaceWalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mLaplaceRunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mLaplaceRunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mLaplaceRunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = -21;
        radius = mPlayerParams->mLaplaceProbeRadius << 9;
        MapColl::mUnroundedRadius = radius;
        mRadius = AdjustProbeRadius(*this, radius);
        mBodyRadius = mPlayerParams->mLaplaceBodyRadius << 9;
    } else if (rideKind == 4) {
        mBaseTurnPerFrame = 0xd6;
        mSpeedEaseLimit = (mPlayerParams->mRide4SpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mRide4WalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mRide4WalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mRide4WalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mRide4RunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mRide4RunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mRide4RunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = 4;
        radius = mPlayerParams->mRide4ProbeRadius << 9;
        MapColl::mUnroundedRadius = radius;
        mRadius = AdjustProbeRadius(*this, radius);
        mBodyRadius = mPlayerParams->mRide4BodyRadius << 9;
    } else {
        mBaseTurnPerFrame = (mPlayerParams->mTurnDegrees * 0x6488 / 0x168) / 0x3c;
        mSpeedEaseLimit = (mPlayerParams->mSpeedEaseLimit << 9) / 0x3c;
        mWalkAccel = (mPlayerParams->mWalkAccel << 9) / 0xe10;
        mWalkDecel = (mPlayerParams->mWalkDecel << 9) / 0xe10;
        mWalkSpeedMax = (mPlayerParams->mWalkSpeedMax << 9) / 0x3c;
        mRunAccel = (mPlayerParams->mRunAccel << 9) / 0xe10;
        mRunDecel = (mPlayerParams->mRunDecel << 9) / 0xe10;
        mRunSpeedMax = (mPlayerParams->mRunSpeedMax << 9) / 0x3c;
        mCollisionMask.mTerrain = 4;
        SetupProbeRadius();
        SetupBodyRadius();
    }
    mTurnPerFrame = mBaseTurnPerFrame;
    if (mKind == 2 && GetMemberIndex() != 0xff && mPlayerIdOrData != NULL) {
        mWalkSpeedMax = (mPlayerIdOrData->mWalkSpeedMax << 9) / 0x3c;
        mRunSpeedMax = mWalkSpeedMax << 1;
    }
}

MapFgmHandle::MapFgmHandle() {
    mList = 0;
    mPrevHandle = 0;
    mNextHandle = 0;
    mVolume = 0x7f;
}

inline Control::~Control() {
    mInUse = 0;
}

inline PlayerPad::~PlayerPad() {}

#pragma thumb on

inline Shadow::Shadow(s32 a) {
    InitShadow(this, a);
}

static inline s32 func_02012ef4_inline(Map *map) {
    s32 h = 0;
    MapParams *n = map->mParams;
    if (n != NULL && n->mUseRide4 != 0) {
        h = 1;
    }
    return h;
}

Player::Player(PlayerMemberRecord *spawn, Map *map)
    : Character(map), mListHead(NULL), mNextCharacter(NULL), mPrevCharacter(NULL), mShadow(0), mStateFgmId(0),
      mTerrainEnabled(1), mHitAreaEnabled(0), mCollisionBits(0), mUpdateFrames(0), mFallDisabled(0),
      mSpawnedOnLadder(0), mUpdateHeld(0), mUpdateHoldTimer(0), mHit(0), mPushedByCharacter(0), mToonShaded(0),
      mInvincible(0), mInvincibleTimerPaused(0), mHitDisabled(0), mInvincibleTimer(0), mNoHitTimer(0), mMotion(0),
      mPrevMotion(0), mOccasionalMotion(0), mOccasionalMotionTimer(0) {
    Player *a = this;
    Vec3 v;
    s32 characterIndex;
    s32 rideKind;
    s32 i;
    u32 d;
    u32 k;
    a->mExtraBillboard = NULL;
    a->mColorBlend = 0;
    a->mStateHeld = 0;
    a->mLadderEndPos.x = a->mLadderEndPos.y = a->mLadderEndPos.z = 0;
    a->mLadderCameraOffset.x = a->mLadderCameraOffset.y = a->mLadderCameraOffset.z = 0;
    a->mRideKind = 0;
    a->mRideHandle.mCharacter = NULL;
    a->mRideDataFile = NULL;
    a->mSurfaceEffect.mEmitter = 0;
    a->mSurfaceEffect.mUnk_04 = 0;
    a->mCameraLookAtSet = 0;
    if (map != NULL) {
        CharacterList *g = &map->mCharacterList;
        if (a->mListHead != NULL) {
            if (a->mPrevCharacter != NULL) {
                a->mPrevCharacter->mNextCharacter = a->mNextCharacter;
            }
            if (a->mNextCharacter != NULL) {
                a->mNextCharacter->mPrevCharacter = a->mPrevCharacter;
            }
            if (a->mListHead->mFirst == a) {
                a->mListHead->mFirst = a->mNextCharacter;
            }
            a->mListHead = NULL;
        }
        a->mNextCharacter = g->mFirst;
        a->mPrevCharacter = NULL;
        if (g->mFirst != NULL) {
            g->mFirst->mPrevCharacter = a;
        }
        g->mFirst = a;
        a->mListHead = g;
    }
    if (spawn != NULL) {
        a->mPlayerParams = gPlayerData->mPlayerParams;
        a->mKind = spawn->mPlayerKind;
        a->mStatusValues.mSleepStatus = spawn->mStatusValues.mValues[0];
        a->mStatusValues.mConditionFlag20Status = spawn->mStatusValues.mValues[1];
        a->mStatusValues.mConditionFlag80Status = spawn->mStatusValues.mValues[2];
        a->mStatusValues.mCondition4Timer = spawn->mStatusValues.mValues[3];
        a->mStatusValues.mSlowTimer = spawn->mStatusValues.mValues[4];
        a->mStatusValues.mStatusFlags = spawn->mStatusValues.mValues[5];
        characterIndex = 0;
        rideKind = spawn->mRideKind;
        if (rideKind == 4) {
            rideKind = characterIndex;
        }
        if (a->mKind == 1) {
            a->mPlayerIdOrData = *(NpcParams **) &spawn->mIds;
            a->mPartyIndex = (signed char) spawn->mPlayerIndex;
            a->mUnk_55aB = 0;
            if (map != NULL && func_02012ef4_inline(map)) {
                a->SetupRide(4, FALSE);
                if (a->GetPlayerKind() == 0) {
                    characterIndex = 45;
                } else if (a->GetPlayerKind() == 1) {
                    characterIndex = 46;
                } else {
                    characterIndex = 45;
                }
            } else {
                if (spawn->mRideKind == 4) {
                    ClearPartyRide(&gGameData->mParties[a->mPartyIndex]);
                }
                for (i = 0; i < 3; i++) {
                    if ((s32) a->mPlayerIdOrData == gPlayerIdCharacters[i].mPlayerId) {
                        characterIndex = gPlayerIdCharacters[i].mCharacterIndex;
                        break;
                    }
                }
            }
            a->mPlayerPad.mPlayerIndex = spawn->mPlayerIndex;
            a->mCharacterFlags |= 0x10000;
            a->mCharacterFlags |= 0x20000;
        } else if (a->mKind == 2) {
            if (gMissionData != NULL) {
                a->mCharacterId = spawn->mIds.mPlayerIdOrDataIndex;
                a->mCharacterIndex = spawn->mIds.mCharacterIndex;
                a->mPartyIndex = spawn->mPlayerIndex;
                NpcParams *m = NULL;
                if (spawn->mIds.mPlayerIdOrDataIndex != -1) {
                    MissionDataView *t = gMissionData->mLoadedData;
                    if (t != NULL) {
                        m = &t->mNpcParams[spawn->mIds.mPlayerIdOrDataIndex];
                    }
                }
                a->mPlayerIdOrData = m;
                a->mRecallTimer = MEMBER_RECALL_DELAY_FRAMES;
                a->mPassingWalls = 0;
                a->mBlockedFrames = 0;
                a->mWallPassTimer = 0;
                if (a->mPlayerIdOrData != NULL) {
                    a->mPaletteRow = a->mPlayerIdOrData->mPaletteRow;
                }
                a->mSpawnId = spawn->mIds.mSpawnId;
                if (spawn->mIds.mSpawnId >= 0x1000) {
                    s32 k = spawn->mIds.mSpawnId - 0x1000;
                    s32 n = 0;
                    MissionDataView *t = gMissionData->mLoadedData;
                    CharacterSpawn *q = (t != 0) ? t->mNpcList : NULL;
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
                a->mWalkDecel = 0x58e;
                a->mRunDecel = 0x58e;
                if (a->mPlayerIdOrData != NULL) {
                    characterIndex = a->mPlayerIdOrData->mCharacterIndex;
                } else {
                    characterIndex = a->mCharacterIndex;
                }
            } else {
                characterIndex = 0;
                a->mCharacterId = -1;
                a->mPlayerIdOrData = NULL;
            }
        }
        a->mCharacterData = gPlayerData->mCharacterTable + characterIndex;
        if (a->mCharacterData->mDrawsPartsReversed != 0) {
            a->mDrawFlags |= 4;
        } else {
            a->mDrawFlags &= ~4;
        }
        if (a->mCharacterData->mDirectionModeIndex == 0) {
            a->mFacingMode = 1;
        } else if (a->mCharacterData->mDirectionModeIndex == 1) {
            a->mFacingMode = 3;
        } else if (a->mCharacterData->mDirectionModeIndex == 2) {
            a->mFacingMode = 4;
        } else if (a->mCharacterData->mDirectionModeIndex == 3) {
            a->mFacingMode = 2;
        } else if (a->mCharacterData->mDirectionModeIndex == 4) {
            a->mFacingMode = 2;
        }
        const char *path = a->mCharacterData->mPath;
        if (map != NULL && map->mMapId != 45 && map->mMapId != 100 && map->mMapId != 127 && map->mMapId != 0x102 &&
            map->mMapId != 0x103 && map->mMapId != 0x109 && map->mMapId != 37 && map->mMapId != 203) {
            if (characterIndex == 0) {
                path = "player/hero_noride";
            } else if (characterIndex == 2) {
                path = "player/heroine_noride";
            }
        }
        LoadBillboardObjDescs((CachedDataFileRef *) &a->mDataFileRef, this, path, gPlayerObjDescNames, 31, a->mObjDescs,
                              1);
        Billboard *z = this;
        ResetBillboardAnimator(&a->mAnimator);
        a->mAnimator.mBillboard = z;
        a->mAnimator.mDataTable = a->mObjDescs;
        SetVec(&v, 0x10000, 0x10000, 0x1000);
        a->mScale.x = v.x;
        a->mScale.y = v.y;
        a->mScale.z = v.z;
        SetZSortPolygonAttr(*a, 0, 0, 3, 21, 30, 0);
        if (rideKind != 0) {
            a->SetupRide(rideKind, FALSE);
        }
        a->mCharacterFlags |= 0x10;
        TPTarget &base = *a;
        base.func_v2(a);
        a->mTouchPriority = 4;
        if (a->mKind == 1) {
            SetTouchListed(*a, 0);
            a->mTouchFlags &= ~2;
        } else if (a->mCharacterData->mTouchShapeKind == 0) {
            SetTouchListed(*a, 0);
            a->mTouchFlags &= ~2;
        } else if (a->mCharacterData->mTouchShapeKind == 1) {
            SetTouchListed(*a, 1);
            a->mTouchFlags |= 2;
            d = (u32) a->mCharacterData->mTouchWidth >> 1;
            a->mTouchShape = 0;
            a->mUnk_24_w = d;
        } else if (a->mCharacterData->mTouchShapeKind == 2) {
            SetTouchListed(*a, 1);
            a->mTouchFlags |= 2;
            k = (u32) a->mCharacterData->mTouchHeight >> 1;
            d = (u32) a->mCharacterData->mTouchWidth >> 1;
            a->mTouchShape = 1;
            a->mTouchExtentX = d;
            a->mTouchExtentY = k;
        }
        a->mPushGravity = 0;
        a->mVerticalVelocity = 0;
        a->ClearVelocity();
        a->mPushVelocityX = a->mPushVelocityY = a->mPushVelocityZ = 0;
        a->mDrawOffsetX = a->mDrawOffsetY = a->mDrawOffsetZ = 0;
        SetCharacterHeading(a, spawn->mHeading);
        Vec3 w = spawn->mPosition.mVec;
        a->SetPosition(&w);
        a->mPrevPos.x = w.x;
        a->mPrevPos.y = w.y;
        a->mPrevPos.z = w.z;
        SetBillboardPosition(*a, w);
        a->mCharacterSpeed = 0;
        a->mTurnPerFrame = a->mBaseTurnPerFrame;
        Vec3 x;
        SetVec(&x, 0, 0, -(a->mCharacterData->mBodyOffsetZ << 9));
        a->mBodyOffsetX = x.x;
        a->mBodyOffsetY = x.y;
        a->mBodyOffsetZ = x.z;
        a->SetupBodyRadius();
        if (a->mKind == 1) {
            a->mKindBits = 1;
            a->mFlags |= COLLISION_FLAG_ENABLED;
        } else {
            a->mKindBits = 2;
            a->mFlags &= ~COLLISION_FLAG_ENABLED;
        }
        a->mCollisionPush.x = a->mCollisionPush.y = a->mCollisionPush.z = 0;
        a->SetupProbeRadius();
        a->mMoveSpeed = 0;
        a->mMoveSpeedEasing = 0;
        if (a->mKind == 2) {
            a->mCollisionMask.mCollision |= 0x40;
        }
        SetShadowSize(&a->mShadow, a->mCharacterData->mShadowSize << 9);
        a->SetupMoveParams();
        a->EnterRestState();
        if (a->mStatusValues.mSlowTimer != 0) {
            SetCondition8EffectHold(a, 1);
        }
        if (a->mStatusValues.mConditionFlag20Status != 0) {
            a->SetConditionFlag20(1);
        }
        if (a->mStatusValues.mConditionFlag80Status != 0) {
            a->SetConditionFlag80(1);
        }
        if (a->mStatusValues.mCondition4Timer != 0) {
            SetCondition4Effect(a, 1);
            a->SetRandomInputRotation();
        }
        if ((a->mStatusValues.mStatusFlags & 1) > 0) {
            a->StartHover(0);
        }
        if (a->mKind == 2) {
            a->mCharacterFlags |= 0x80000;
        }
        a->mSpawnedOnLadder = (GetProbeNonFlowCollisionAt(*a, a->GetPosition()) & 0x90) ? 1 : 0;
        a->UpdateAnim();
    }
}

#pragma thumb off

Player::~Player() {
    Player *a = this;
    s32 i;
    if (a->mListHead != NULL) {
        RemoveCharacterFromList(a);
    }
    for (i = 0; i < 2; i++) {
        a->mFgmHandles[i].Stop(0);
    }
    if (a->mRideDataFile != NULL) {
        ReleaseDataFileRef(a->mRideDataFile);
        a->mRideDataFile = NULL;
    }
    if (a->mExtraBillboard != NULL) {
        FreeBillboard(gBillboardPool, a->mExtraBillboard);
    }
}

void IgnorePlayerHeldInput(Player *character) {
    character->mPlayerPad.mIgnoresHeldDirections = 1;
    character->mPlayerPad.mHeldInputIgnored = character->mPlayerPad.mIgnoresHeldDirections;
    character->mPlayerPad.mPrevHeldKeys = 0;
}

void KeepPlayerHeldInput(Player *character) {
    character->mPlayerPad.mKeepHeldInput = 1;
}

s32 Player::GetPlayerKind() {
    s32 entryIndex;
    NpcParams *entry;
    if (mKind == 1) {
        return gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mPlayerKind;
    } else if (mKind == 2) {
        entryIndex = GetCharacterId();
        if (entryIndex < 0) {
            return 2;
        }
        if (gMissionData->mLoadedData != NULL) {
            entry = &gMissionData->mLoadedData->mNpcParams[entryIndex];
        } else {
            entry = NULL;
        }
        if (entry != NULL) {
            return entry->mPlayerKind;
        }
        return 2;
    }
    return 2;
}

void Player::SetMemberIndex(s32 memberIndex) {
    mMemberIndex = memberIndex;
    if (memberIndex == 255) {
        mCharacterFlags = mCharacterFlags & ~0x10000;
        mCharacterFlags = mCharacterFlags & ~0x20000;
    } else {
        mCharacterFlags = mCharacterFlags | 0x10000;
        mCharacterFlags = mCharacterFlags | 0x20000;
    }
}

BOOL ShouldSkipUpdate(Player *character) {
    if (character->mState == 37) {
        return FALSE;
    }
    if (character->mState == 36) {
        return FALSE;
    }
    if (character->mCharacterFlags & 3) {
        return FALSE;
    }
    if (character->mControl != NULL) {
        if (character->IsControlDone() == 0) {
            return FALSE;
        }
    }
    if (character->mScriptThread != NULL || character->mScriptControl != NULL) {
        return FALSE;
    }
    return character->GetMemberIndex() == 255;
}

void Player::SetPosition(Vec3 *position) {
    mPos.x = position->x;
    mPos.y = position->y;
    mPos.z = position->z;
    if (mState > 33) {
        EnterRestState();
    }
}

BOOL Player::ApplyMotion(s32 motion) {
    s32 applied;
    s32 descIndex;
    ObjDescEntry *objDesc;
    s32 rideDescIndex;
    applied = 0;
    descIndex = gPlayerMotions[motion].mDescIndex;
    if (mRideKind != 0) {
        descIndex = gPlayerMotions[motion].mRidingDescIndex;
    }
    if (descIndex == 14) {
        switch (mRideKind) {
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
        switch (mRideKind) {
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
        switch (mRideKind) {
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
    objDesc = mObjDescs[descIndex];
    if (objDesc == 0 && descIndex != gPlayerMotions[motion].mFallbackMotion) {
        applied = ApplyMotion(gPlayerMotions[motion].mFallbackMotion);
    } else {
        if (objDesc != 0) {
            if (mAnimator.mDirectionMode !=
                gPlayerMotions[descIndex].mDirectionModes[mCharacterData->mDirectionModeIndex]) {
                mAnimator.mDirectionMode =
                    gPlayerMotions[descIndex].mDirectionModes[mCharacterData->mDirectionModeIndex];
                mAnimator.mIsDirectionSet = 0;
            }
            mFacingMode = gPlayerMotions[descIndex].mDirectionModes[mCharacterData->mDirectionModeIndex];
            if (mAnimator.mBillboard != NULL && mAnimator.mDataTable[descIndex] != 0) {
                SetBillboardDataAndRestart(*mAnimator.mBillboard, mAnimator.mDataTable[descIndex]);
                mAnimator.mAnimId = descIndex;
                mAnimator.mPrevFrameIndex = -1;
                mAnimator.mFrameIndex = 0;
                mAnimator.mFrameFraction = 0;
                UpdateBillboardDirection(&mAnimator);
            }
            applied = 1;
        }
        if (mRideKind != 0 && mRideAnimator.mBillboard != 0) {
            rideDescIndex = gPlayerMotions[motion].mRidePokemonDescIndex;
            if (mRideAnimator.mDirectionMode != gPlayerMotions[rideDescIndex].mRidePokemonDirectionMode) {
                mRideAnimator.mDirectionMode = gPlayerMotions[rideDescIndex].mRidePokemonDirectionMode;
                mRideAnimator.mIsDirectionSet = 0;
            }
            if (mRideAnimator.mBillboard != 0 && mRideAnimator.mDataTable[rideDescIndex] != 0) {
                SetBillboardDataAndRestart(*mRideAnimator.mBillboard, mRideAnimator.mDataTable[rideDescIndex]);
                mRideAnimator.mAnimId = rideDescIndex;
                mRideAnimator.mPrevFrameIndex = -1;
                mRideAnimator.mFrameIndex = 0;
                mRideAnimator.mFrameFraction = 0;
                UpdateBillboardDirection(&mRideAnimator);
            }
        }
    }
    return applied;
}

void Player::SetMotion(s32 motion) {
    if (mMotion != motion) {
        if (ApplyMotion(motion) != 0) {
            ResetOccasionalMotionTimer(motion);
        }
        mMotion = motion;
    }
}

void Player::ResetOccasionalMotionTimer(s32 motion) {
    if (GetOccasionalMotion(motion) == 0) {
        mOccasionalMotionTimer = 0;
    } else {
        mOccasionalMotionTimer = mPlayerParams->mOccasionalMotionDelayMin +
                                 RandomBelow(&gMapMgr->mRandom, mPlayerParams->mOccasionalMotionDelayMax -
                                                                    mPlayerParams->mOccasionalMotionDelayMin);
    }
    mOccasionalMotion = 0;
}

void Player::UpdateOccasionalMotion() {
    s32 b;
    if (mOccasionalMotion != 0) {
        if (IsAnimEnding(&mAnim, mData) != 0) {
            ApplyMotion(mMotion);
            ResetOccasionalMotionTimer(mMotion);
        }
    } else if (mOccasionalMotionTimer != 0) {
        if (IsOccasionalMotionAllowed() != 0) {
            mOccasionalMotionTimer = mOccasionalMotionTimer - 1;
            if (mOccasionalMotionTimer == 0) {
                b = GetOccasionalMotion(mMotion);
                if (ApplyMotion(b) != 0) {
                    mOccasionalMotion = b;
                }
            }
        }
    }
}

void Player::SetAnimUpdatesEnabled(s32 enabled) {
    if (enabled == ((mCharacterFlags & 0x800) != 0)) {
        return;
    }
    if (enabled != 0) {
        mCharacterFlags = mCharacterFlags | 0x800;
    } else {
        mCharacterFlags = mCharacterFlags & ~0x800;
    }
    if (enabled != 0) {
        SetCharacterHeading(this, mSavedHeading);
        if (mRideKind != 0 && mRideAnimator.mBillboard != 0) {
            SetRideHeading(mSavedHeading);
        }
    } else {
        mSavedHeading = GetHeading();
    }
}

// Stores the distance up the screen to the first collision cell, plus a margin, as the rise offset.
void Player::SetupRiseOffset() {
    Vec3 probe = *GetPosition();
    s32 i;
    for (i = 0; i < 96; i++) {
        Vec3 *position = GetPosition();
        probe.x = position->x;
        probe.y = position->y;
        probe.z = position->z;
        probe.z = probe.z - (i << 9);
        if (GetProbeNonFlowCollisionBitsAt(*this, &probe, 6) != 0) {
            break;
        }
    }
    probe.z = probe.z - 0x800;
    mRiseOffset = GetPosition()->z - probe.z;
}

BOOL Player::SetupFallPastCells() {
    Vec3 v = *GetPosition();
    Vec3 w;
    Vec3 q;
    Vec3 r;
    MapColl s;
    s32 i;
    s32 j;
    SetVec(&w, 0, 0, 0x400);
    Vec3 *p = GetPosition();
    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    r.z = q.z;
    r.x = q.x;
    r.y = q.y;
    r.z = q.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (GetProbeNonFlowCollisionBitsAt(*this, &r, 246) == 0) {
            break;
        }
        CopyVec(&q, &r);
        r.z = r.z + 0x1000;
    }
    if (i == 72) {
        mLandingPos.x = v.x;
        mLandingPos.y = v.y;
        mLandingPos.z = v.z;
        return FALSE;
    }
    s = *this;
    s.mUnroundedRadius = s.mUnroundedRadius + 0x400;
    s.mRadius = AdjustProbeRadius(s, s.mUnroundedRadius);
    s.mCollisionMask.mCollision = 246;
    for (j = 0; j < 20; j++) {
        if (IsProbeAreaFree(s, &q) != 0) {
            break;
        }
        q.z = q.z + 0x200;
    }
    mLandingPos.x = q.x;
    mLandingPos.y = q.y;
    mLandingPos.z = q.z;
    q.y = v.y + (mLandingPos.z - v.z);
    mPos.x = q.x;
    mPos.y = q.y;
    mPos.z = q.z;
    mJumpGravity = (mPlayerParams->mKnockbackGravity << 9) / 3600;
    return TRUE;
}

BOOL Player::StartFallPastCells() {
    s32 r = SetupFallPastCells();
    SetCharacterTurnEnabled(this, 0);
    return r;
}

BOOL Player::SetupJump(s32 cellsX, s32 cellsZ, s32 jumpKind) {
    mJumpKind = jumpKind;
    s32 stepX = (cellsX << 12) / 2;
    s32 stepZ = (cellsZ << 12) / 2;
    Vec3 step;
    SetVec(&step, stepX, 0, stepZ);
    Vec3 *p = GetPosition();
    mJumpStartX = p->x;
    mJumpStartY = p->y;
    mJumpStartZ = p->z;
    Vec3 target;
    Vec3 spot;
    target.x = mJumpStartX;
    target.y = mJumpStartY;
    target.z = mJumpStartZ;
    target.x += (cellsX * mPlayerParams->mJumpData[mJumpKind].mDistanceCells) << 12;
    target.z += (cellsZ * mPlayerParams->mJumpData[mJumpKind].mDistanceCells) << 12;
    spot.x = spot.y = spot.z = 0;
    s32 i;
    for (i = 0; i < 24; i++) {
        CopyVec(&spot, &target);
        if (IsProbeAreaFree(*this, &spot) != 0) {
            break;
        }
        spot.z += mPlayerParams->mJumpData[mJumpKind].mShiftCellsZ << 12;
        if (IsProbeAreaFree(*this, &spot) != 0) {
            break;
        }
        spot.z += mPlayerParams->mJumpData[mJumpKind].mShiftCellsZ << 13;
        if (IsProbeAreaFree(*this, &spot) != 0) {
            break;
        }
        AddToVec(&target, step);
    }
    if (i == 24) {
        return FALSE;
    }
    mLandingPos.x = spot.x;
    mLandingPos.y = spot.y;
    mLandingPos.z = spot.z;
    mJumpRiseSpeed = (mPlayerParams->mJumpData[mJumpKind].mRiseSpeed << 9) / 60;
    mJumpGravity = (mPlayerParams->mJumpData[mJumpKind].mGravity << 9) / 3600;
    mJumpFrameCount = DivideFixed(mJumpRiseSpeed, mJumpGravity) << 1;
    mJumpHeight = 0;
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

BOOL Player::SetupJumpDown() {
    Vec3 v0;
    SetVec(&v0, 0, 0, 0x800);
    Vec3 v1 = *GetPosition();
    Vec3 v2;
    Vec3 v3;
    v2 = v1;
    v2.z += 0x1000;
    v3.x = v3.y = v3.z = 0;
    s32 i;
    for (i = 0; i < 72; i++) {
        CopyVec(&v3, &v2);
        if (IsProbeAreaFree(*this, &v3) != 0) {
            break;
        }
        AddToVec(&v2, v0);
    }
    if (i == 72) {
        return FALSE;
    }
    mLandingPos.x = v3.x;
    mLandingPos.y = v3.y;
    mLandingPos.z = v3.z;
    v3.y = mLandingPos.z - v1.z;
    mPos.x = v3.x;
    mPos.y = v3.y;
    mPos.z = v3.z;
    mJumpRiseSpeed = 0;
    mJumpGravity = (mPlayerParams->mGravity << 9) / 3600;
    mJumpHeight = 0;
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

BOOL Player::SetupJumpTo(Vec3 *goal) {
    Vec3 *p = GetPosition();
    mJumpStartX = p->x;
    mJumpStartY = p->y;
    mJumpStartZ = p->z;
    mLandingPos.x = goal->x;
    mLandingPos.y = goal->y;
    mLandingPos.z = goal->z;
    mJumpRiseSpeed = 0;
    mJumpRiseSpeed = (mPlayerParams->mJumpData[1].mRiseSpeed << 9) / 60;
    mJumpGravity = (mPlayerParams->mJumpData[1].mGravity << 9) / 3600;
    mJumpFrameCount = DivideFixed(mJumpRiseSpeed, mJumpGravity) << 1;
    mJumpHeight = 0;
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

BOOL Player::UpdateJump() {
    if (mStateFrames < (mJumpFrameCount >> 12)) {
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
        toGoal.x = mLandingPos.x;
        toGoal.y = mLandingPos.y;
        toGoal.z = mLandingPos.z;
        start.x = mJumpStartX;
        start.y = mJumpStartY;
        start.z = mJumpStartZ;
        SubtractFromVec(&toGoal, start);
        if (GetVecLengthXZ(&toGoal) > 0) {
            SetCharacterHeading(this, FX_Atan2(-toGoal.x, -toGoal.z));
        }
        *(Unk02040480A *) &flatPosition = *(Unk02040480A *) GetPosition();
        flatPosition.y = 0;
        remaining.x = remaining.y = remaining.z = 0;
        v10.x = mLandingPos.x;
        v10.y = mLandingPos.y;
        v10.z = mLandingPos.z;
        CopyVec(&remaining, &v10);
        v11 = flatPosition;
        SubtractFromVec(&remaining, v11);
        speed = DivideFixed(VEC_Mag(&remaining), mJumpFrameCount - (mStateFrames << 12));
        angle = GetHeading();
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
        CopyVec(&mVelocity, &v14);
        ScaleVec(&mVelocity, speed);
        mJumpRiseSpeed = mJumpRiseSpeed - mJumpGravity;
        mJumpHeight = mJumpHeight + mJumpRiseSpeed;
        mVerticalVelocity = mJumpHeight - GetPosition()->y;
        return FALSE;
    }
    mVerticalVelocity = 0;
    ClearVelocity();
    mPos.x = mLandingPos.x;
    mPos.y = mLandingPos.y;
    mPos.z = mLandingPos.z;
    return TRUE;
}

BOOL Player::SetupFall() {
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 *p = GetPosition();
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
        if (GetProbeNonFlowCollisionBitsAt(*this, &v1, 64) == 0) {
            v1.x += 0x600;
            break;
        }
    }

    v2.x = v0.x;
    v2.y = v0.y;
    v2.z = v0.z;
    for (i = 1; i < 8; i++) {
        v2.x += 0x600;
        if (GetProbeNonFlowCollisionBitsAt(*this, &v2, 64) == 0) {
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
        if (GetProbeNonFlowCollisionBitsAt(*this, &v3, 64) == 0) {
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
            if (GetProbeNonFlowCollisionBitsAt(*this, &v5, 64) == 0 ||
                GetProbeNonFlowCollisionBitsAt(*this, &v6, 64) == 0 ||
                GetProbeNonFlowCollisionBitsAt(*this, &v7, 64) == 0) {
                v5.z -= 0x1000;
            }
        }

        v5.z -= 0x1000;
        if (v5.z < v4.z) {
            v5.z = v4.z;
        }
        Vec3 *r = CopyVec(&v0, &v5);
        mLandingPos.x = r->x;
        mLandingPos.y = r->y;
        mLandingPos.z = r->z;
    } else {
        b = (Vec3 *) (&v4);
        mLandingPos.x = b->x;
        mLandingPos.y = v4.y;
        mLandingPos.z = v4.z;
    }
    v0.y = mLandingPos.z - v4.z;
    mPos.x = v0.x;
    mPos.y = v0.y;
    mPos.z = v0.z;
    mJumpRiseSpeed = 0;
    mJumpGravity = (mPlayerParams->mGravity << 9) / 3600;
    mJumpHeight = 0;
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

BOOL Player::FindFreeSpotBelow(Vec3 *spot) {
    s32 i;
    s32 mask = mCollisionMask.mCollision | 0x10000010;
    Vec3 step;
    SetVec(&step, 0, 0, 0x400);
    Vec3 *p = GetPosition();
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
        if (GetProbeNonFlowCollisionBitsAt(*this, &probeSpot, mask) == 0) {
            break;
        }
        CopyVec(&clearSpot, &probeSpot);
        probeSpot.z += 0x1000;
    }
    if (i == 72) {
        return FALSE;
    }
    while (clearSpot.z < probeSpot.z) {
        if (GetProbeNonFlowCollisionBitsAt(*this, &clearSpot, mask) == 0) {
            break;
        }
        clearSpot.z += 0x80;
    }
    spot->x = clearSpot.x;
    spot->y = clearSpot.y;
    spot->z = clearSpot.z;
    return TRUE;
}

// Faces down the screen and stops the move input from turning the player, for a ladder.
s32 Player::FaceDownAndDisableTurn() {
    SetHeading(0x3244);
    SetCharacterTurnEnabled(this, 0);
    return TRUE;
}

s32 Player::FaceDownAndEnableTurn() {
    SetHeading(0x3244);
    SetCharacterTurnEnabled(this, 1);
    mState63VelocityZ = 0;
    return TRUE;
}

BOOL Player::TryStartJump() {
    s32 angleDiff;
    s32 cellFlags;
    if (mTerrainEnabled != 0 && mState != 0x26 && mState != 0x28) {
        cellFlags = mCollisionBits;
        if (cellFlags & 0x100) {
            angleDiff = 0x3244 - GetHeading();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[0].mAngleLimit * 7 && GetCharacterMoveY(this) < -0x2aa &&
                SetupJump(0, 1, 0) != 0) {
                SetHeading(0x3244);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x400) {
            angleDiff = -0x1922 - GetHeading();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[0].mAngleLimit * 7 && GetCharacterMoveX(this) > 0x2aa &&
                SetupJump(1, 0, 0) != 0) {
                SetHeading(-0x1922);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x200) {
            angleDiff = 0x1922 - GetHeading();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[0].mAngleLimit * 7 && GetCharacterMoveX(this) < -0x2aa &&
                SetupJump(-1, 0, 0) != 0) {
                SetHeading(0x1922);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x800) {
            angleDiff = 0x3244 - GetHeading();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[1].mAngleLimit * 7 && GetCharacterMoveY(this) < -0x2aa &&
                SetupJump(0, 1, 1) != 0) {
                SetHeading(0x3244);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x2000) {
            angleDiff = -0x1922 - GetHeading();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[1].mAngleLimit * 7 && GetCharacterMoveX(this) > 0x2aa &&
                SetupJump(1, 0, 1) != 0) {
                SetHeading(-0x1922);
                EnterState38();
                return TRUE;
            }
        } else if (cellFlags & 0x1000) {
            angleDiff = 0x1922 - GetHeading();
            if (angleDiff > 0x3244) {
                angleDiff = angleDiff - ((angleDiff + 0x3244) / 0x6488) * 0x6488;
            } else if (angleDiff < -0x3244) {
                angleDiff = angleDiff + (((angleDiff < 0) ? -angleDiff : angleDiff) + 0x3244) / 0x6488 * 0x6488;
            }
            if (angleDiff < 0) {
                angleDiff = -angleDiff;
            }
            if (angleDiff < mPlayerParams->mJumpData[1].mAngleLimit * 7 && GetCharacterMoveX(this) < -0x2aa &&
                SetupJump(-1, 0, 1) != 0) {
                SetHeading(0x1922);
                EnterState38();
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL Player::TryJumpDown() {
    if (mTerrainEnabled != 0 && mState != 40 && (mCollisionBits & 0x20)) {
        s32 b = 0x3244 - GetHeading();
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
        if (b < 210 && GetCharacterMoveY(this) < -682 && SetupJumpDown() != 0) {
            SetHeading(0x3244);
            EnterState41();
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Player::TryStartFall() {
    if (mKind != 1) {
        return FALSE;
    }
    if (mFallDisabled != 0) {
        return FALSE;
    }
    if (mTerrainEnabled != 0 && mState != 40 && (mCollisionBits & 0x40) && SetupFall() != 0) {
        EnterState45();
        return TRUE;
    }
    return FALSE;
}

BOOL Player::IsAtLadderTop() {
    Vec3 v = *GetPosition();
    v.z -= 0x4000;
    if ((GetProbeNonFlowCollisionAt(*this, &v) & 0x90) == 0) {
        if (IsProbeAreaFree(*this, &v) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsOffLadder(Player *character) {
    return (character->mCollisionBits & 0x90) == 0;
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

void ModeBase::RequestRecall(s32 b) {}

void ModeMgr::RequestRecall(s32 value) {
    if (mCurrentMode != NULL) {
        mCurrentMode->RequestRecall(value);
    }
}

BOOL ModeBase::IsDraggingOrHelping() {
    return FALSE;
}

BOOL ModeMgr::IsDraggingOrHelping() {
    if (mCurrentMode == NULL) {
        return FALSE;
    }
    return mCurrentMode->IsDraggingOrHelping();
}

BOOL Player::TryUseLadder() {
    if (mTerrainEnabled != 0 && mState != 7 && mState != 34 && mState != 35 && mState != 30 && mState != 31) {
        if (mCollisionBits & 4) {
            return FALSE;
        }
        if (IsOffLadder(this) == 0) {
            if (mSpawnedOnLadder != 0) {
                FaceDownAndDisableTurn();
                EnterLadderState();
                return TRUE;
            }
            Vec3 v;
            Vec3 w;
            Vec3 *p = GetPosition();
            v.x = p->x;
            v.y = p->y;
            v.z = p->z;
            Vec3 *q = &mPrevPos;
            w.x = q->x;
            w.y = q->y;
            w.z = q->z;
            SubtractFromVec(&v, w);
            v.y = 0;
            if (mKind == 1 && (mCollisionBits & 0x80)) {
                if (v.z > 0) {
                    gModeMgr->RequestRecall(mPartyIndex);
                    EnterState31();
                } else {
                    if (gModeMgr->IsDraggingOrHelping() != 0) {
                        return FALSE;
                    }
                    gModeMgr->RequestRecall(mPartyIndex);
                    EnterState30();
                }
                return TRUE;
            }
            if (v.z > 0) {
                FaceDownAndDisableTurn();
                EnterLadderDownState();
            } else {
                FaceDownAndDisableTurn();
                EnterLadderState();
                s32 r = GetProbeTerrainAt(*this, GetPosition());
                mFgmHandles[0].Play(GetLadderStepFgm(r));
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Player::TryEnterState63() {
    if (mAccessMap != NULL && mAccessMap->mMapId == 61 && mTerrainEnabled != 0 &&
        (mState == 1 || ((u32) (mState - 3) <= 3)) && FaceDownAndEnableTurn() != 0) {
        EnterState63();
        return TRUE;
    }
    return FALSE;
}

s32 Player::IsFreeAtOffset(Vec3 *position, s32 offsetX, s32 offsetZ) {
    Vec3 spot;
    spot.x = position->x + (offsetX << 9);
    spot.y = position->y;
    spot.z = position->z + (offsetZ << 9);
    return IsProbeAreaFree(*this, &spot);
}

s32 FindFreeSide(Player *character, Vec3 *position, Vec3 *direction) {
    s32 i = 1;
    s32 j = 1;
    s32 k = 1;
    while (i < 32) {
        s32 isPlusFree = character->IsFreeAtOffset(position, i, j);
        s32 isMinusFree = character->IsFreeAtOffset(position, -i, k);
        if (isPlusFree != 0) {
            return 0x1000;
        }
        if (isMinusFree != 0) {
            return -0x1000;
        }
        i += 4;
    }
    return 0;
}

void Player::SetStatusValues(StatusValues status) {
    u16 prevFlags = mStatusValues.mStatusFlags;
    mStatusValues.mSleepStatus = status.mSleepStatus;
    mStatusValues.mConditionFlag20Status = status.mConditionFlag20Status;
    mStatusValues.mConditionFlag80Status = status.mConditionFlag80Status;
    mStatusValues.mCondition4Timer = status.mCondition4Timer;
    mStatusValues.mSlowTimer = status.mSlowTimer;
    mStatusValues.mStatusFlags = status.mStatusFlags;
    if ((prevFlags & 1) == 0 && (mStatusValues.mStatusFlags & 1) != 0) {
        StartHover(0);
    }
}

void Player::StartCondition4Timer() {
    u16 frames = RandomBelow(&gMapMgr->mRandom, 360) + 600;
    if (mStatusValues.mCondition4Timer < frames) {
        mStatusValues.mCondition4Timer = frames;
    }
    SetRandomInputRotation();
}

// Picks a quarter, half or three quarter turn for the move input, and when to pick again.
void Player::SetRandomInputRotation() {
    mInputRotationTimer = RandomBelow(&gMapMgr->mRandom, 360) + 120;
    mInputRotation = RandomBelow(&gMapMgr->mRandom, 3);
}

void Player::StartSlowTimer() {
    u16 b = RandomBelow(&gMapMgr->mRandom, 1200) + 1200;
    if (mStatusValues.mSlowTimer < b) {
        mStatusValues.mSlowTimer = b;
    }
}

void Player::ApplyHitArea(HitArea *area) {
    s32 knockedBack;
    s32 statused;
    s32 pushedBack;
    s32 typeBits = area->mKindBits;
    if (mInvincible != 0) {
        return;
    }
    if (mHitDisabled != 0) {
        return;
    }
    if (mNoHitTimer != 0) {
        return;
    }
    pushedBack = statused = knockedBack = 0;
    if (typeBits & 0x100000) {
        knockedBack = 1;
    }
    if (typeBits & 0x400000) {
        StartCondition4Timer();
        SetCondition4Effect(this, 1);
        statused = 1;
    }
    if (typeBits & 0x80) {
        StartSlowTimer();
        SetCondition8Effect(this, 1);
        statused = 1;
    }
    if (typeBits & 0x80000) {
        pushedBack = 1;
    }
    Vec3 v;
    Vec3 w;
    Vec3 *p = GetPosition();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    w.x = area->mPos.x;
    w.y = area->mPos.y;
    w.z = area->mPos.z;
    SubtractFromVec(&v, w);
    if (knockedBack != 0) {
        if (IsZeroVec(&v) == 0) {
            ResizeVec(&v, (mPlayerParams->mKnockbackSpeed << 12) / 100);
        }
        v.y = (mPlayerParams->mKnockbackRiseSpeed << 9) / 60;
        if (mRideKind != 0) {
            EnterRideDamageState(&v, (mPlayerParams->mKnockbackGravity << 9) / 3600);
        } else {
            EnterDamageState(&v, (mPlayerParams->mKnockbackGravity << 9) / 3600);
        }
        SetDamageFlash(1);
        mUpdateHoldTimer = mPlayerParams->mKnockbackHoldFrameCount;
        s32 g = mPlayerParams->mKnockbackInvincibleFrameCount;
        mInvincibleTimer = g;
        if (g > 0) {
            mInvincible = 1;
        } else {
            mInvincible = 0;
        }
    } else if (statused != 0) {
        if (IsZeroVec(&v) == 0) {
            ResizeVec(&v, (mPlayerParams->mStatusHitSpeed << 12) / 100);
        }
        v.y = (mPlayerParams->mStatusHitRiseSpeed << 9) / 60;
        if (mRideKind != 0) {
            EnterRideDamageState(&v, (mPlayerParams->mStatusHitGravity << 9) / 3600);
        } else {
            EnterDamageState(&v, (mPlayerParams->mStatusHitGravity << 9) / 3600);
        }
        mUpdateHoldTimer = mPlayerParams->mStatusHitHoldFrameCount;
        s32 g = mPlayerParams->mStatusHitInvincibleFrameCount;
        mInvincibleTimer = g;
        if (g > 0) {
            mInvincible = 1;
        } else {
            mInvincible = 0;
        }
    } else if (pushedBack != 0) {
        if (IsZeroVec(&v) == 0) {
            ResizeVec(&v, 0x199);
        }
        v.y = 0x300;
        EnterState50(&v);
    }
}

void Player::func_020024b0(HitArea *a, Character *b) {}

Vec3 Player::func_02002434() {
    Vec3 offset;
    Vec3 drawOffset;
    SetVec(&offset, mCharacterData->mEffectOffsetX << 9, mCharacterData->mEffectOffsetY << 9, 0);
    drawOffset.x = mDrawOffsetX;
    drawOffset.y = mDrawOffsetY;
    drawOffset.z = mDrawOffsetZ;
    AddToVec(&offset, drawOffset);
    return offset;
}

void Player::StartCaptureReaction() {
    mNoHitTimer = 60;
}

void Player::StopCaptureReaction(s32 captureResult) {
    KeepPlayerHeldInput(this);
    if (captureResult == CAPTURE_END_REQUESTED || captureResult == CAPTURE_END_ONLY_KIND3 ||
        captureResult == CAPTURE_END_TIME_UP) {
        s32 frames = mPlayerParams->mState48InvincibleFrameCount;
        mInvincibleTimer = frames;
        if (frames > 0) {
            mInvincible = 1;
        } else {
            mInvincible = 0;
        }
        KeepPlayerHeldInput(this);
    } else if (captureResult == CAPTURE_END_NO_HP) {
        s32 frames = mPlayerParams->mState49InvincibleFrameCount;
        mInvincibleTimer = frames;
        if (frames > 0) {
            mInvincible = 1;
        } else {
            mInvincible = 0;
        }
        KeepPlayerHeldInput(this);
    }
}

BOOL Player::TryTouch(s32 b, s32 c) {
    Character::TryTouch(b, c);
    return TRUE;
}

BOOL Player::TryStartTalkOrScript(s32 playerIndex) {
    MapSpawnMgr *spawnMgr;
    s32 scriptId;
    s32 talkId;
    if (mKind == 2) {
        if (IsCharacterOnScreen(this) == 0) {
            return FALSE;
        }
    }
    if ((this)->Character::TryStartTalkOrScript(playerIndex) != 0) {
        return TRUE;
    }
    if (mKind != 1 && mKind == 2) {
        if (mSpawnId != -1) {
            spawnMgr = mAccessMap->mSpawnMgr;
            if (spawnMgr != NULL) {
                scriptId = GetSpawnTalkScriptId(spawnMgr, mSpawnId);
                talkId = GetSpawnTalkMessageId(spawnMgr, mSpawnId);
                if (scriptId != 0) {
                    gModeMgr->func_v112(playerIndex, scriptId, this, 0);
                    return TRUE;
                }
                if (talkId != 0) {
                    gModeMgr->StartTalk(playerIndex, talkId, this);
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

void Player::UpdateTouchArea() {
    Player *a = this;
    if (a->mAccessMap != NULL) {
        ScreenPoint q = GetMapScreenPosition(&a->mAccessMap, a->GetPosition());
        s32 x = q.mX;
        s32 y = q.mY;
        if (a->mKind == 1) {
            a->mScreenX = x;
            a->mScreenY = *(s32 *) &q.mY - 20;
        } else {
            s32 t = a->mCharacterData->mTouchOffsetY;
            a->mScreenX = x;
            a->mScreenY = y - t;
        }
        a->mTouchDepth = a->GetPosition()->z;
    }
}

s32 Player::GetPartyIndex() {
    return mPartyIndex;
}

void Player::NopPlayerUpdate() {}

void StartJumpFgm(MapFgmHandle *handles) {
    handles->Play(47);
}

void StartFallFgm(MapFgmHandle *handles) {
    (handles + 1)->Play(46);
}

void StartLandingFgm(MapFgmHandle *handles) {
    handles->Play(11);
    (handles + 1)->Stop(0);
}

void Player::ReleaseRide() {
    if (mRideKind != 0) {
        if (mRideDataFile != NULL) {
            ReleaseDataFileRef(mRideDataFile);
            mRideDataFile = NULL;
        }
        if (mExtraBillboard != NULL) {
            FreeBillboard(gBillboardPool, mExtraBillboard);
            mExtraBillboard = NULL;
        }
        ResetBillboardAnimator(&mRideAnimator);
        if (mCharacterData->mDrawsPartsReversed != 0) {
            mDrawFlags |= 4;
        } else {
            mDrawFlags &= ~4;
        }
    }
    mRideKind = 0;
    SetupMoveParams();
}

void Player::SetupRide(s32 rideKind, s32 loadFile) {
    Vec3 v;
    if (loadFile != 0) {
        if (mRideKind != 0) {
            ReleaseRide();
        }
        if (rideKind != 0) {
            mExtraBillboard = AllocBillboard(gBillboardPool);
            if (mExtraBillboard != NULL) {
                const RideData *e = &gRideData[rideKind];
                const char *d = e->mPath;
                if (mRideDataFile == NULL) {
                    mRideDataFile = new (&mRideDataFileStorage) CachedDataFileRef;
                }
                LoadBillboardObjDescs(mRideDataFile, mExtraBillboard, d, gPlayerObjDescNames, 31, mRideObjDescs, 1);
                SetVec(&v, 0x10000, 0x10000, 0x1000);
                Billboard *q = mExtraBillboard;
                q->mScale.x = v.x;
                q->mScale.y = v.y;
                q->mScale.z = v.z;
                SetZSortPolygonAttr(*mExtraBillboard, 0, 0, 3, 21, 30, 0);
                Billboard *p = mExtraBillboard;
                ResetBillboardAnimator(&mRideAnimator);
                mRideAnimator.mBillboard = p;
                mRideAnimator.mDataTable = mRideObjDescs;
            }
        }
    }
    mRideKind = rideKind;
    mDrawFlags |= 4;
    SetupMoveParams();
}

void Player::ReleaseExtraBillboard() {
    if (mExtraBillboard != NULL) {
        FreeBillboard(gBillboardPool, mExtraBillboard);
        mExtraBillboard = NULL;
    }
    ResetBillboardAnimator(&mRideAnimator);
}

void Player::CreatePoseKoBillboard() {
    Vec3 v;
    if (mExtraBillboard != NULL) {
        ReleaseExtraBillboard();
    }
    if (mObjDescs[19] != 0) {
        mExtraBillboard = AllocBillboard(gBillboardPool);
        if (mExtraBillboard != NULL) {
            AllocBillboardDescTexture(mExtraBillboard, mObjDescs, 31, 1);
            SetVec(&v, 0x10000, 0x10000, 0x1000);
            Billboard *q = mExtraBillboard;
            q->mScale.x = v.x;
            q->mScale.y = v.y;
            q->mScale.z = v.z;
            SetZSortPolygonAttr(*mExtraBillboard, 0, 0, 3, 21, 30, 0);
            Billboard *p = mExtraBillboard;
            ResetBillboardAnimator(&mRideAnimator);
            mRideAnimator.mBillboard = p;
            mRideAnimator.mDataTable = mObjDescs;
            if (mRideAnimator.mBillboard != 0) {
                ObjDescEntry *r = mRideAnimator.mDataTable[19];
                if (r != NULL) {
                    SetBillboardDataAndRestart(*mRideAnimator.mBillboard, r);
                    mRideAnimator.mAnimId = 19;
                    mRideAnimator.mPrevFrameIndex = -1;
                    mRideAnimator.mFrameIndex = 0;
                    mRideAnimator.mFrameFraction = 0;
                    UpdateBillboardDirection(&mRideAnimator);
                }
            }
        }
    }
}

void Player::ResetStateFields() {
    mTerrainEnabled = 0;
    mInvincibleTimerPaused = 0;
    mDrawOffsetX = mDrawOffsetY = mDrawOffsetZ = 0;
    mColorBlend = 0;
    mAlpha = 30;
    mCharacterSpeed = mWalkSpeedMax;
}

void Player::EnterRestState() {
    mState = 1;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterState2() {
    mState = 2;
    mStateFrames = 0;
    SetMotion(20);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterState3() {
    mState = 3;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterWalkState() {
    mState = 4;
    mStateFrames = 0;
    SetMotion(3);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterState5() {
    mState = 5;
    mStateFrames = 0;
    SetMotion(3);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    mCharacterSpeed = mRunSpeedMax;
}

void Player::EnterState6() {
    mState = 6;
    mStateFrames = 0;
    SetMotion(3);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    mCharacterSpeed = mRunSpeedMax;
}

void Player::EnterLadderState() {
    mState = 7;
    mStateFrames = 0;
    SetMotion(8);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
}

void Player::EnterLadderUpState() {
    Unk0200fe80A v;
    Vec3 w;
    Vec3 x;
    mState = 34;
    mStateFrames = 0;
    SetMotion(9);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    w = *GetPosition();
    CopyVec(&mLadderEndPos, &w);
    mLadderEndPos.z = mLadderEndPos.z - 0x4000;
    x = *GetPosition();
    CopyVec(&mLadderCameraOffset, &x);
    SubtractFromVec(&mLadderCameraOffset, mLadderEndPos);
    v = *(Unk0200fe80A *) GetPosition();
    v.m.z = v.m.z - 0x3000;
    mPos.x = v.m.x;
    mPos.y = v.m.y;
    mPos.z = v.m.z;
}

void Player::EnterLadderDownState() {
    Vec3 v;
    Vec3 w;
    mState = 35;
    mStateFrames = 0;
    SetMotion(10);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    v = *GetPosition();
    CopyVec(&mLadderEndPos, &v);
    mLadderEndPos.z = mLadderEndPos.z + 0x4000;
    w = *GetPosition();
    CopyVec(&mLadderCameraOffset, &w);
    SubtractFromVec(&mLadderCameraOffset, mLadderEndPos);
}

void Player::EnterState30() {
    mState = 30;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    SetCharacterHeading(this, 0);
    SetCharacterTurnEnabled(this, 0);
}

void Player::EnterState31() {
    mState = 31;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    SetCharacterHeading(this, 0x3244);
    SetCharacterTurnEnabled(this, 0);
}

void Player::EnterState38() {
    mState = 38;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
}

void Player::EnterState39() {
    mState = 39;
    mStateFrames = 0;
    SetMotion(3);
    ResetStateFields();
    mHitAreaEnabled = 0;
}

void Player::EnterState41() {
    mState = 41;
    mStateFrames = 0;
    SetMotion(7);
    ResetStateFields();
    mHitAreaEnabled = 0;
}

void Player::EnterState42() {
    mState = 42;
    mStateFrames = 0;
    SetMotion(7);
    ResetStateFields();
    mHitAreaEnabled = 0;
}

void Player::EnterState43() {
    mState = 43;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
    mHitAreaEnabled = 0;
}

void Player::EnterState44() {
    mState = 44;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
}

void Player::EnterState45() {
    mState = 45;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
    mHitAreaEnabled = 0;
    StartFallFgm(mFgmHandles);
}

void Player::EnterLandingState(u32 frames) {
    mState = 40;
    mStateFrames = 0;
    SetMotion(11);
    ResetStateFields();
    mTerrainEnabled = 1;
    mLandingFrameCount = frames;
}

void Player::EnterStandLandingState(u32 frames) {
    mState = 40;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 1;
    mTerrainEnabled = 1;
    mLandingFrameCount = frames;
}

void Player::EnterDamageStateStill() {
    mState = 46;
    mStateFrames = 0;
    SetMotion(5);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mInvincibleTimerPaused = 1;
    mPushVelocityX = mPushVelocityY = mPushVelocityZ = 0;
    mPushGravity = 0;
}

void Player::EnterDamageState(Vec3 *push, s32 gravity) {
    mState = 46;
    mStateFrames = 0;
    SetMotion(5);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = gravity;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    SetCharacterTurnEnabled(this, 0);
    mInvincibleTimerPaused = 1;
}

void Player::EnterRideDamageStateStill() {
    mState = 23;
    mStateFrames = 0;
    SetMotion(16);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mInvincibleTimerPaused = 1;
    mPushVelocityX = mPushVelocityY = mPushVelocityZ = 0;
    mPushGravity = 0;
}

void Player::EnterRideDamageState(Vec3 *push, s32 gravity) {
    mState = 23;
    mStateFrames = 0;
    SetMotion(16);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = gravity;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    mInvincibleTimerPaused = 1;
}

void Player::EnterState47() {
    mState = 47;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mInvincibleTimerPaused = 1;
}

void Player::EnterState48(Vec3 *push) {
    mState = 48;
    mStateFrames = 0;
    SetMotion(7);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = (mPlayerParams->mKnockbackGravity << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    SetCharacterTurnEnabled(this, 0);
    mUpdateHoldTimer = mPlayerParams->mState48HoldFrameCount;
    s32 c = mPlayerParams->mState48InvincibleFrameCount;
    mInvincibleTimer = c;
    if (c > 0) {
        mInvincible = 1;
    } else {
        mInvincible = 0;
    }
}

void Player::EnterState49(Vec3 *push) {
    mState = 49;
    mStateFrames = 0;
    SetMotion(5);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = (mPlayerParams->mKnockbackGravity << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    SetCharacterTurnEnabled(this, 0);
    SetDamageFlash(1);
    mUpdateHoldTimer = mPlayerParams->mState49HoldFrameCount;
    s32 c = mPlayerParams->mState49InvincibleFrameCount;
    mInvincibleTimer = c;
    if (c > 0) {
        mInvincible = 1;
    } else {
        mInvincible = 0;
    }
}

void Player::EnterState50(Vec3 *push) {
    mState = 50;
    mStateFrames = 0;
    SetMotion(6);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mPushVelocityX = push->x;
    mPushVelocityY = push->y;
    mPushVelocityZ = push->z;
    mPushGravity = (mPlayerParams->mKnockbackGravity << 9) / 3600;
    if (VEC_Mag(push) > 0) {
        SetCharacterHeading(this, FX_Atan2(push->x, push->z));
    }
    SetCharacterTurnEnabled(this, 0);
    SetDamageFlash(1);
    mUpdateHoldTimer = 0;
    mInvincibleTimer = 60;
    mInvincible = 1;
    mInvincibleTimerPaused = 1;
}

void Player::EnterState51() {
    mState = 51;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
    SetCharacterTurnEnabled(this, 0);
    SetDamageFlash(1);
}

void Player::EnterState20() {
    mState = 20;
    mStateFrames = 0;
    SetMotion(14);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
}

void Player::EnterState21() {
    mState = 21;
    mStateFrames = 0;
    SetMotion(15);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
    mCharacterSpeed = mRunSpeedMax;
}

void Player::EnterState18() {
    mState = 18;
    mStateFrames = 0;
    SetMotion(1);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
}

void Player::EnterState19() {
    mState = 19;
    mStateFrames = 0;
    SetMotion(12);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
}

void Player::EnterState22() {
    ReleaseRide();
    mState = 22;
    mStateFrames = 0;
    SetMotion(7);
    ResetStateFields();
    mHitAreaEnabled = 0;
    mTerrainEnabled = 1;
    Character *b = PlaceRidePokemon();
    if (b != NULL) {
        if (mRidePokemonLeaves != 0) {
            b->func_0200232c();
        } else {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], b);
        }
    }
    SetupJumpTo(GetPosition());
}
