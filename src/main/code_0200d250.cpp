#include "main/code_0200d250.h"
#include "main/code_0200f410.h"
#include "fixed_vector_math_4.h"
#include "main/code_02002e6c.h"
#include "main/code_020567c4.h"
#include "main/code_020b7ce0.h"
#include "main/sin_cos.h"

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

// Sets the player's sound volume by distance from the screen centre and plays step and loop sounds.
void Player::UpdateSounds() {
    ScreenPoint screenPos = GetMapScreenPosition(&mAccessMap, GetPosition());
    s32 dist = screenPos.mX - 128;
    if (dist < 0) {
        dist = -dist;
    }
    s32 distY = screenPos.mY - 96;
    if (distY < 0) {
        distY = -distY;
    }
    if (dist <= distY) {
        dist = distY;
    }
    s32 volume;
    // Full volume near the centre, fading to silent farther out.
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
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        return;
    }
    if (mKind != 1) {
        if (mKind != 2) {
            return;
        }
        if (mControl == NULL) {
            return;
        }
    }
    if (mTerrainEnabled == 0) {
        return;
    }
    s32 ground = GetProbeTerrainAt(*this, GetPosition());
    if (mRideKind == PLAYER_RIDE_KIND_NONE || mRideAnimator.mBillboard == 0) {
        s32 soundId;
        BOOL playStep;
        soundId = playStep = 0;
        if (mState != PLAYER_STATE_EXIT_WAIT) {
            // Steps sound when the animation passes set frames, which differ per motion.
            s32 prevFrame = mAnimator.mPrevFrameIndex << 12;
            s32 frame = mAnimator.mFrameIndex << 12;
            s32 motion = mMotion;
            s32 playRate = mAnimator.mPlayRate;
            if (motion == PLAYER_MOTION_WALK) {
                if (PassesFrame(prevFrame, frame, playRate, 0x9000) != FALSE ||
                    PassesFrame(prevFrame, frame, playRate, 0x1d000) != FALSE) {
                    playStep = TRUE;
                }
            } else if (motion == PLAYER_MOTION_RUN) {
                if (PassesFrame(prevFrame, frame, playRate, 0xc000) != FALSE ||
                    PassesFrame(prevFrame, frame, playRate, 0x20000) != FALSE) {
                    playStep = TRUE;
                }
            } else if (motion == PLAYER_MOTION_RIDE_WALK) {
                switch (*(s32 *) &mRideKind) {
                    case PLAYER_RIDE_KIND_DODO:
                    case PLAYER_RIDE_KIND_DODORIO:
                        if (PassesFrame(prevFrame, frame, playRate, 0xa000) != FALSE ||
                            PassesFrame(prevFrame, frame, playRate, 0x18000) != FALSE) {
                            playStep = TRUE;
                            soundId = GetStepFgm(ground);
                        }
                }
            } else if (motion == PLAYER_MOTION_LADDER) {
                if (PassesFrame(prevFrame, frame, playRate, 0x8000) != FALSE ||
                    PassesFrame(prevFrame, frame, playRate, 0x19000) != FALSE) {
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
    // A second channel holds the sound that goes with the current state.
    if (mState == PLAYER_STATE_AUTO_RUN) {
        if (stateFgmHandle->IsNotPlayingNumber(SE_SKATE) != FALSE) {
            stateFgmHandle->Stop(0);
            stateFgmHandle->Play(SE_SKATE);
            mStateFgmId = SE_SKATE;
        }
    } else if ((u32) (mState - PLAYER_STATE_TURN) <= 3) {
        // While moving on some terrain, a sound plays only when the movement is against the facing direction.
        if ((ground & 0x3800) != 0) {
            Vec3 facing;
            Vec3 move;
            angle = GetHeading();
            facing = GetFacingVector(angle);
            move = mVelocity;
            if (GetVecLengthXZ(&move) > 0) {
                move.y = 0;
                NormalizeVec(&move);
                if (VEC_DotProduct(&facing, &move) < 0) {
                    if (stateFgmHandle->IsNotPlayingNumber(SE_SLIPTURN) != FALSE) {
                        stateFgmHandle->Stop(0);
                        stateFgmHandle->Play(SE_SLIPTURN);
                        mStateFgmId = SE_SLIPTURN;
                    }
                } else if (stateFgmHandle->IsPlaying() != FALSE) {
                    stateFgmHandle->Stop(0);
                    mStateFgmId = 0;
                }
            }
        }
    } else if (stateFgmHandle->IsPlaying() != FALSE) {
        stateFgmHandle->Stop(0);
        mStateFgmId = 0;
    }
    // This kind of ride has its own looping sound, plus another sound every five seconds.
    if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
        MapFgmHandle *loopSound = &mFgmHandles[1];
        if (mStateFgmId == 0) {
            mStateFgmId = SE_SUBMARINE;
            loopSound->Play(mStateFgmId);
            mRideFgmFrames = 0;
        } else if (loopSound->IsPlayingNumber(mStateFgmId) == FALSE) {
            loopSound->Play(mStateFgmId);
            mRideFgmFrames = 0;
        }
        if (mRideFgmFrames++ == 300) {
            mFgmHandles[0].Play(SE_SONAR);
            mRideFgmFrames = 0;
        }
    }
}
