#include "main/code_0200d250.h"
#include "main/code_0200f410.h"
#include "fixed_vector_math_4.h"
#include "main/code_02002e6c.h"
#include "main/code_020567c4.h"

#pragma thumb off

enum SoundVolumeScale { SOUND_VOLUME_SCALE = 10000 };

static inline BOOL PassesFrame(s32 prevFrame, s32 frame, s32 playRate, s32 mark) {
    BOOL passed;
    if (playRate == 0) {
        passed = FALSE;
    } else if (playRate > 0) {
        if (prevFrame <= frame) {
            passed = prevFrame < mark && frame + playRate > mark;
        } else {
            passed = FALSE;
        }
    } else {
        if (prevFrame >= frame) {
            passed = prevFrame > mark && frame + playRate < mark;
        } else {
            passed = FALSE;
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
    Unk02040018F screenPos = GetMapScreenPosition(&mMap, vfunc_130());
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
        mFgmHandles[i].SetVolume(volume);
    }
    if (volume == 0) {
        return;
    }
    if ((mCharacterFlags & 0xe000) != 0) {
        return;
    }
    if (mKind != 1) {
        if (mKind != 2) {
            return;
        }
        if (mControl == 0) {
            return;
        }
    }
    if (mTerrainEnabled == 0) {
        return;
    }
    s32 ground = GetProbeTerrainAt(&mProbe, vfunc_130());
    if (mRideKind == 0 || mRideAnimator.mBillboard == 0) {
        s32 soundId;
        BOOL playStep;
        soundId = playStep = 0;
        if (mState != 62) {
            s32 prevFrame = mAnimator.mPrevFrameIndex << 12;
            s32 frame = mAnimator.mFrameIndex << 12;
            s32 motion = mMotion;
            s32 playRate = mAnimator.mPlayRate;
            if (motion == PLAYER_MOTION_WALK) {
                if (PassesFrame(prevFrame, frame, playRate, 0x9000) != 0 ||
                    PassesFrame(prevFrame, frame, playRate, 0x1d000) != 0) {
                    playStep = TRUE;
                }
            } else if (motion == PLAYER_MOTION_RUN) {
                if (PassesFrame(prevFrame, frame, playRate, 0xc000) != 0 ||
                    PassesFrame(prevFrame, frame, playRate, 0x20000) != 0) {
                    playStep = TRUE;
                }
            } else if (motion == PLAYER_MOTION_RIDE_WALK) {
                switch (*(s32 *) &mRideKind) {
                    case 1:
                    case 2:
                        if (PassesFrame(prevFrame, frame, playRate, 0xa000) != 0 ||
                            PassesFrame(prevFrame, frame, playRate, 0x18000) != 0) {
                            playStep = TRUE;
                            soundId = GetStepFgm(ground);
                        }
                }
            } else if (motion == PLAYER_MOTION_LADDER) {
                if (PassesFrame(prevFrame, frame, playRate, 0x8000) != 0 ||
                    PassesFrame(prevFrame, frame, playRate, 0x19000) != 0) {
                    soundId = GetLadderStepFgm(ground);
                    if (soundId != 0) {
                        playStep = TRUE;
                    }
                }
            }
        }
        if (playStep != 0) {
            if (soundId == 0) {
                soundId = GetStepFgm(ground);
            }
            if (soundId != 0) {
                mFgmHandles[0].Play(soundId);
            }
        }
    }
    MapFgmHandle *stateFgmHandle = &mFgmHandles[1];
    if (mState == 63) {
        if (stateFgmHandle->IsNotPlayingNumber(97) != 0) {
            stateFgmHandle->Stop(0);
            stateFgmHandle->Play(97);
            mStateFgmId = 97;
        }
    } else if ((u32) (mState - 3) <= 3) {
        if ((ground & 0x3800) != 0) {
            Vec3 facing;
            Vec3 move;
            angle = vfunc_138();
            facing = GetFacingVector(angle);
            move = mVelocity;
            if (GetVecLengthXZ(&move) > 0) {
                move.y = 0;
                NormalizeVec(&move);
                if (VEC_DotProduct(&facing, &move) < 0) {
                    if (stateFgmHandle->IsNotPlayingNumber(99) != 0) {
                        stateFgmHandle->Stop(0);
                        stateFgmHandle->Play(99);
                        mStateFgmId = 99;
                    }
                } else if (stateFgmHandle->IsPlaying() != 0) {
                    stateFgmHandle->Stop(0);
                    mStateFgmId = 0;
                }
            }
        }
    } else if (stateFgmHandle->IsPlaying() != 0) {
        stateFgmHandle->Stop(0);
        mStateFgmId = 0;
    }
    if (mRideKind == 4) {
        MapFgmHandle *loopSound = &mFgmHandles[1];
        if (mStateFgmId == 0) {
            mStateFgmId = 71;
            loopSound->Play(mStateFgmId);
            mRideFgmFrames = 0;
        } else if (loopSound->IsPlayingNumber(mStateFgmId) == 0) {
            loopSound->Play(mStateFgmId);
            mRideFgmFrames = 0;
        }
        if (mRideFgmFrames++ == 300) {
            mFgmHandles[0].Play(72);
            mRideFgmFrames = 0;
        }
    }
}
