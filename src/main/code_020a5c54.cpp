#include "main/code_020a5c54.h"
#include "main/code_020148d4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b44a0.h"
#include "main/code_020346f0.h"
#include "code_020cbe2c.h"
#include "code_020be190.h"
#include "code_020be510.h"
#include "code_020bd28c.h"
#include "code_020bd20c.h"
#include "code_020bf474.h"
#include "code_020bfaf0.h"
#include "code_020bdf8c.h"
#include "main/code_020b7ccc.h"
#include "main/code_020a604c.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02001184.h"
#include "code_020bdd10.h"
#include "code_020be1a8.h"
#include "code_020bf404.h"
#include "code_020bd298.h"
#include "code_020bf3cc.h"
#include "main/code_0203f27c.h"

#pragma thumb on

WazaSound *gWazaSound;

BOOL IsSpeciesTableLoaded() {
    if (gPokemonDataTable != NULL) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

// unless the last argument is set, the number names a species and its stream is played
void PlayStream(StreamSound *stream, s32 number, s32 isStreamNo) {
    if (IsSpeciesTableLoaded() != 0) {
        if (stream->mSetupStatus == -1) {
            InitStreamHeap(stream);
        }
        if (isStreamNo == 0) {
            number = gPokemonDataTable->mEntries[number].mRecord->mSpeciesNo - 1;
        }
        SetCurrentSoundArchiveWrapper(&gSound->mUnk_00);
        if (GetStrmInfo(number)->mPlayerNo == 2) {
            StartStrm(&stream->mStrmPlayer, -1, -1, number, 0);
        } else {
            StartStrm(&stream->mStrmPlayer, stream->mNextPlayerIndex, -1, number, 0);
            if (stream->mNextPlayerIndex == 0) {
                stream->mNextPlayerIndex = 1;
            } else {
                stream->mNextPlayerIndex = 0;
            }
            MoveStrmVolume(&stream->mStrmPlayer, stream->mVolume, 0);
        }
    }
}

BOOL IsStreamPlaying(StreamSound *stream) {
    if (stream->mSetupStatus != -1) {
        SetCurrentSoundArchiveWrapper(&gSound->mUnk_00);
        if (GetStrmPlayPositionMs(&stream->mStrmPlayer) != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

void StopStream(StreamSound *stream, s32 fadeFrames) {
    if (stream->mSetupStatus != -1) {
        SetCurrentSoundArchiveWrapper(&gSound->mUnk_00);
        StopAllStrm(fadeFrames);
    }
}

void SetStreamVolume(StreamSound *stream, s32 volume) {
    if (volume < 0) {
        volume = 0;
    }
    if (volume > 127) {
        volume = 127;
    }
    stream->mVolume = volume;
    MoveStrmVolume(&stream->mStrmPlayer, stream->mVolume, 0);
}

static inline s32 func_020a5ec8_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020a5ec8_inline2(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

WazaSound *InitWazaSound(WazaSound *waza) {
    CompressibleFile file;
    InitFile(&file);
    OpenCompressibleFile(&file, "snd_waza.sad");
    waza->mBankNos = (u8 *) AllocBlock(func_020a5ec8_inline2(&file, 1));
    ReadFileData(&file, waza->mBankNos, 0);
    waza->mVolume = 0x7f;
    waza->mUseFullVolume = FALSE;
    gWazaSound = waza;
    InitWazaSoundPlayers(waza);
    if (func_020a5ec8_inline(&file) != 0) {
        FS_CloseFile(&file);
    }
    return waza;
}

WazaSound *ReleaseWazaSound(WazaSound *waza) {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndHandleReleaseSeq(&waza->mSeqPlayers[i]);
        FreeBlock(waza->mHeapBuffers[i]);
    }
    FreeBlock(waza->mBankNos);
    gWazaSound = NULL;
    return waza;
}

void InitWazaSoundPlayers(WazaSound *sounds) {
    s32 i;
    s32 zeroGroup = 0;
    s32 zeroFlag = 0;
    s32 zeroPlayer = 0;
    for (i = 0; i < 2; i++) {
        NNSSndArc *arc;
        sounds->mHeapBuffers[i] = AllocBlock(0x6f00);
        sounds->mSoundHeaps[i] = NNS_SndHeapCreate((void *) (((u32) sounds->mHeapBuffers[i] + 31) & ~31), 0x6ee0);
        arc = &sounds->mSoundArcs[i];
        ArcInit(arc, (const u8 *) "waza.sad", sounds->mSoundHeaps[i], zeroGroup);
        NNS_SndArcSetCurrent(arc);
        NNS_SndArcPlayerSetup(sounds->mSoundHeaps[i]);
        ArcSetup(arc, sounds->mSoundHeaps[i], zeroFlag);
        ArcLoadSeqArc(zeroPlayer, sounds->mSoundHeaps[i]);
        HandleInit(&sounds->mSeqPlayers[i]);
        sounds->mHeapStates[i] = NNS_SndHeapSaveState(sounds->mSoundHeaps[i]);
    }
    sounds->mNextPlayerIndex = 0;
    sounds->mLastSerial = 0;
}

#pragma thumb on

s32 PlayWazaSoundEx(WazaSound *waza, u32 soundId, s32 volume) {
    s32 i = waza->mNextPlayerIndex;
    waza->mNextPlayerIndex = i + 1;
    if (waza->mNextPlayerIndex == 2) {
        waza->mNextPlayerIndex = 0;
    }
    waza->mLastSerial++;
    if (waza->mLastSerial == 0) {
        waza->mLastSerial = 1;
    }
    NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
    NNSSndSeqPlayer **seqPlayer = &waza->mSeqPlayers[i];
    NNS_SndPlayerStopSeq(seqPlayer, 0);
    NNS_SndHeapLoadState(waza->mSoundHeaps[i], waza->mHeapStates[i]);
    soundId &= 0xff;
    ArcLoadBank(waza->mBankNos[soundId], waza->mSoundHeaps[i]);
    NNS_SndArcPlayerStartSeqArcEx(seqPlayer, i + 10, -1, -1, 0, soundId);
    NNS_SndPlayerSetVolume(seqPlayer, volume);
    waza->mPlayingSerials[i] = waza->mLastSerial;
    return waza->mLastSerial;
}

#pragma thumb on

s32 PlayWazaSound(WazaSound *waza, s32 soundId) {
    if (waza->mUseFullVolume != 0) {
        return PlayWazaSoundEx(waza, soundId, 0x7f);
    } else {
        return PlayWazaSoundEx(waza, soundId, waza->mVolume);
    }
}

#pragma thumb on

void StopWazaSound(WazaSound *waza, s32 serial) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (serial == waza->mPlayingSerials[i]) {
            waza->mPlayingSerials[i] = 0;
            NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
            NNS_SndPlayerStopSeq(&waza->mSeqPlayers[i], 0);
            return;
        }
    }
}

#pragma thumb on

void StopAllWazaSounds(WazaSound *waza, s32 fadeFrames) {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
        NNS_SndPlayerStopSeq(&waza->mSeqPlayers[i], fadeFrames);
    }
}

#pragma thumb on

s32 HasFreeWazaPlayer(WazaSound *waza) {
    s32 i;
    s32 zero = 0;
    for (i = 0; i < 2; i++) {
        if (waza->mPlayingSerials[i] == 0) {
            return TRUE;
        }
        NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
        s32 playing = (waza->mSeqPlayers[i] != 0) ? 1 : zero;
        if (playing == 0) {
            return TRUE;
        }
    }
    return FALSE;
}
