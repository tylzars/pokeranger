#include "main/code_0200d250.h"
#include "main/code_0200f410.h"
#include "fixed_vector_math_4.h"
#include "main/code_02002e6c.h"
#include "main/code_020567c4.h"

#pragma thumb off

enum SoundVolumeScale { SOUND_VOLUME_SCALE = 10000 };

static inline s32 PassesFrame(s32 prevFrame, s32 frame, s32 playRate, s32 mark) {
    s32 passed;
    if (playRate == 0) {
        passed = 0;
    } else if (playRate > 0) {
        if (prevFrame <= frame) {
            passed = prevFrame < mark && frame + playRate > mark;
        } else {
            passed = 0;
        }
    } else {
        if (prevFrame >= frame) {
            passed = prevFrame > mark && frame + playRate < mark;
        } else {
            passed = 0;
        }
    }
    return passed;
}

static inline Vec3 GetFacingVector(s32 angle) {
    s32 sine;
    if (angle >= 0) {
        sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    if (angle < 0) {
        angle = -angle;
    }
    direction.z = -gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    return direction;
}

void UnkStruct_02007bc4::UpdateSounds() {
    Unk02040018F screenPos = GetMapScreenPosition(&mUnk_2f8, vfunc_130());
    s32 dist = screenPos.mUnk_00 - 128;
    if (dist < 0) {
        dist = -dist;
    }
    s32 distY = screenPos.mUnk_04 - 96;
    if (distY < 0) {
        distY = -distY;
    }
    if (dist <= distY) {
        dist = distY;
    }
    s32 volume;
    if (dist < 80) {
        volume = 127;
    } else if (dist > 200) {
        volume = 0;
    } else {
        SoundVolumeScale scale = SOUND_VOLUME_SCALE;
        volume = (dist - 200) * 127 * scale / -1200000;
    }
    s32 angle;
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_508[i].func_v8(volume);
    }
    if (volume == 0) {
        return;
    }
    if ((mUnk_418 & 0xe000) != 0) {
        return;
    }
    if (mUnk_48c != 1) {
        if (mUnk_48c != 2) {
            return;
        }
        if (mUnk_464 == 0) {
            return;
        }
    }
    if (mUnk_600 == 0) {
        return;
    }
    s32 ground = GetProbeTerrainAt(&mUnk_2fc, vfunc_130());
    if (mUnk_750 == 0 || mUnk_6b8.mBillboard == 0) {
        s32 soundId;
        s32 playStep;
        soundId = playStep = 0;
        if (mUnk_5f0 != 62) {
            s32 prevFrame = mUnk_68c.mPrevFrameIndex << 12;
            s32 frame = mUnk_68c.mFrameIndex << 12;
            s32 motion = mUnk_67c;
            s32 playRate = mUnk_68c.mPlayRate;
            if (motion == PLAYER_MOTION_WALK) {
                if (PassesFrame(prevFrame, frame, playRate, 0x9000) != 0 ||
                    PassesFrame(prevFrame, frame, playRate, 0x1d000) != 0) {
                    playStep = 1;
                }
            } else if (motion == PLAYER_MOTION_RUN) {
                if (PassesFrame(prevFrame, frame, playRate, 0xc000) != 0 ||
                    PassesFrame(prevFrame, frame, playRate, 0x20000) != 0) {
                    playStep = 1;
                }
            } else if (motion == PLAYER_MOTION_RIDE_WALK) {
                switch (*(s32 *) &mUnk_750) {
                    case 1:
                    case 2:
                        if (PassesFrame(prevFrame, frame, playRate, 0xa000) != 0 ||
                            PassesFrame(prevFrame, frame, playRate, 0x18000) != 0) {
                            playStep = 1;
                            soundId = GetStepFgm(ground);
                        }
                }
            } else if (motion == PLAYER_MOTION_LADDER) {
                if (PassesFrame(prevFrame, frame, playRate, 0x8000) != 0 ||
                    PassesFrame(prevFrame, frame, playRate, 0x19000) != 0) {
                    soundId = GetLadderStepFgm(ground);
                    if (soundId != 0) {
                        playStep = 1;
                    }
                }
            }
        }
        if (playStep != 0) {
            if (soundId == 0) {
                soundId = GetStepFgm(ground);
            }
            if (soundId != 0) {
                mUnk_508[0].func_v2(soundId);
            }
        }
    }
    MapFgmHandle *n = &mUnk_508[1];
    if (mUnk_5f0 == 63) {
        if (n->IsNotPlayingNumber(97) != 0) {
            n->func_v4(0);
            n->func_v2(97);
            mUnk_54c = 97;
        }
    } else if ((u32) (mUnk_5f0 - 3) <= 3) {
        if ((ground & 0x3800) != 0) {
            Vec3 facing;
            Vec3 move;
            angle = vfunc_138();
            facing = GetFacingVector(angle);
            move = mUnk_650;
            if (GetVecLengthXZ(&move) > 0) {
                move.y = 0;
                NormalizeVec(&move);
                if (VEC_DotProduct(&facing, &move) < 0) {
                    if (n->IsNotPlayingNumber(99) != 0) {
                        n->func_v4(0);
                        n->func_v2(99);
                        mUnk_54c = 99;
                    }
                } else if (n->func_v6() != 0) {
                    n->func_v4(0);
                    mUnk_54c = 0;
                }
            }
        }
    } else if (n->func_v6() != 0) {
        n->func_v4(0);
        mUnk_54c = 0;
    }
    if (mUnk_750 == 4) {
        MapFgmHandle *loopSound = &mUnk_508[1];
        if (mUnk_54c == 0) {
            mUnk_54c = 71;
            loopSound->func_v2(mUnk_54c);
            mUnk_548 = 0;
        } else if (loopSound->func_v5(mUnk_54c) == 0) {
            loopSound->func_v2(mUnk_54c);
            mUnk_548 = 0;
        }
        if (mUnk_548++ == 300) {
            mUnk_508[0].func_v2(72);
            mUnk_548 = 0;
        }
    }
}
