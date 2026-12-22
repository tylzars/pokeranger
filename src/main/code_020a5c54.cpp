#include "main/code_020a5c54.h"
#include "main/code_02016f20.h"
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

#pragma thumb on

Unk020a5c54 *data_020f4fb8;

BOOL IsSpeciesTableLoaded() {
    if (data_020f398c != NULL) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

// unless the last argument is set, the number names a species and its stream is played
void func_020a5fa8(Unk020f4fb4 *stream, s32 number, s32 isStreamNo) {
    if (IsSpeciesTableLoaded() != 0) {
        if (stream->mUnk_0c == -1) {
            InitStreamHeap(stream);
        }
        if (isStreamNo == 0) {
            number = data_020f398c->mUnk_00[number].mUnk_00->mUnk_22 - 1;
        }
        SetCurrentSoundArchiveWrapper((s32) data_020f500c);
        if (((u8 *) func_020bdf8c(number))[6] == 2) {
            func_020c104c((NNSSndStrmPlayer **) stream, -1, -1, number, 0);
        } else {
            func_020c104c((NNSSndStrmPlayer **) stream, stream->mUnk_10, -1, number, 0);
            if (stream->mUnk_10 == 0) {
                stream->mUnk_10 = 1;
            } else {
                stream->mUnk_10 = 0;
            }
            func_020c0fb8((NNSSndStrmPlayer **) stream, stream->mUnk_14, 0);
        }
    }
}

BOOL IsStreamPlaying(Unk020f4fb4 *stream) {
    if (stream->mUnk_0c != -1) {
        SetCurrentSoundArchiveWrapper((s32) data_020f500c);
        if (func_020c0f48((NNSSndStrmPlayer **) stream) != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

void func_020a5f58(Unk020f4fb4 *stream, s32 fadeFrames) {
    if (stream->mUnk_0c != -1) {
        SetCurrentSoundArchiveWrapper((s32) data_020f500c);
        func_020c1004(fadeFrames);
    }
}

void func_020a5f3c(Unk020f4fb4 *stream, s32 volume) {
    if (volume < 0) {
        volume = 0;
    }
    if (volume > 127) {
        volume = 127;
    }
    stream->mUnk_14 = volume;
    func_020c0fb8((NNSSndStrmPlayer **) stream, stream->mUnk_14, 0);
}

static inline s32 func_020a5ec8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020a5ec8_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

Unk020a5c54 *func_020a5ec8(Unk020a5c54 *waza) {
    FSFile file;
    func_020cbe2c(&file);
    func_020b45b8(&file, "snd_waza.sad");
    waza->mUnk_08 = (u8 *) func_020b20e8(func_020a5ec8_inline2(&file, 1));
    func_020b44a0(&file, waza->mUnk_08, 0);
    waza->mUnk_14c = 0x7f;
    waza->mUnk_150 = FALSE;
    data_020f4fb8 = waza;
    InitWazaSoundPlayers(waza);
    if (func_020a5ec8_inline(&file) != 0) {
        FS_CloseFile(&file);
    }
    return waza;
}

Unk020a5c54 *func_020a5e8c(Unk020a5c54 *waza) {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndHandleReleaseSeq(&waza->mUnk_134[i]);
        func_020b20b0(waza->mUnk_0c[i]);
    }
    func_020b20b0(waza->mUnk_08);
    data_020f4fb8 = NULL;
    return waza;
}

void InitWazaSoundPlayers(Unk020a5c54 *sounds) {
    s32 i;
    s32 zeroGroup = 0;
    s32 zeroFlag = 0;
    s32 zeroPlayer = 0;
    for (i = 0; i < 2; i++) {
        NNSSndArc *arc;
        sounds->mUnk_0c[i] = func_020b20e8(0x6f00);
        sounds->mUnk_14[i] = NNS_SndHeapCreate((void *) (((u32) sounds->mUnk_0c[i] + 31) & ~31), 0x6ee0);
        arc = (NNSSndArc *) sounds->mUnk_1c[i];
        func_020be3c4((Unk020f5a6c *) arc, (const u8 *) "waza.sad", sounds->mUnk_14[i], zeroGroup);
        NNS_SndArcSetCurrent(arc);
        NNS_SndArcPlayerSetup(sounds->mUnk_14[i]);
        func_020be1a8((Unk020f5a6c *) arc, sounds->mUnk_14[i], zeroFlag);
        func_020bf404(zeroPlayer, sounds->mUnk_14[i]);
        func_020bd28c(&sounds->mUnk_134[i]);
        sounds->mUnk_13c[i] = NNS_SndHeapSaveState(sounds->mUnk_14[i]);
    }
    sounds->mUnk_04 = 0;
    sounds->mUnk_00 = 0;
}

#pragma thumb on

s32 PlayWazaSoundEx(Unk020a5c54 *waza, u32 soundId, s32 volume) {
    s32 i = waza->mUnk_04;
    waza->mUnk_04 = i + 1;
    if (waza->mUnk_04 == 2) {
        waza->mUnk_04 = 0;
    }
    waza->mUnk_00++;
    if (waza->mUnk_00 == 0) {
        waza->mUnk_00 = 1;
    }
    NNS_SndArcSetCurrent((NNSSndArc *) waza->mUnk_1c[i]);
    NNSSndSeqPlayer **seqPlayer = &waza->mUnk_134[i];
    NNS_SndPlayerStopSeq(seqPlayer, 0);
    NNS_SndHeapLoadState(waza->mUnk_14[i], waza->mUnk_13c[i]);
    soundId &= 0xff;
    func_020bf3cc(waza->mUnk_08[soundId], waza->mUnk_14[i]);
    NNS_SndArcPlayerStartSeqArcEx(seqPlayer, i + 10, -1, -1, 0, soundId);
    NNS_SndPlayerSetVolume(seqPlayer, volume);
    waza->mUnk_144[i] = waza->mUnk_00;
    return waza->mUnk_00;
}

#pragma thumb on

s32 func_020a5d28(Unk020a5c54 *waza, s32 soundId) {
    if (waza->mUnk_150 != 0) {
        return PlayWazaSoundEx(waza, soundId, 0x7f);
    } else {
        return PlayWazaSoundEx(waza, soundId, waza->mUnk_14c);
    }
}

#pragma thumb on

void func_020a5ce0(Unk020a5c54 *waza, s32 serial) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (serial == waza->mUnk_144[i]) {
            waza->mUnk_144[i] = 0;
            NNS_SndArcSetCurrent((NNSSndArc *) waza->mUnk_1c[i]);
            NNS_SndPlayerStopSeq(&waza->mUnk_134[i], 0);
            return;
        }
    }
}

#pragma thumb on

void func_020a5cac(Unk020a5c54 *waza, s32 fadeFrames) {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndArcSetCurrent((NNSSndArc *) waza->mUnk_1c[i]);
        NNS_SndPlayerStopSeq(&waza->mUnk_134[i], fadeFrames);
    }
}

#pragma thumb on

s32 func_020a5c54(Unk020a5c54 *waza) {
    s32 i;
    s32 z = 0;
    for (i = 0; i < 2; i++) {
        if (waza->mUnk_144[i] == 0) {
            return TRUE;
        }
        NNS_SndArcSetCurrent((NNSSndArc *) waza->mUnk_1c[i]);
        s32 playing = (waza->mUnk_134[i] != 0) ? 1 : z;
        if (playing == 0) {
            return TRUE;
        }
    }
    return FALSE;
}
