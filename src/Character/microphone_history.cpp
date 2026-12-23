#include "Capture/flash_palette_numbers.h"
#include "File/file_system.h"
#include "Mode/mode_mgr.h"

#pragma thumb on

MicrophoneHistory *gMicrophoneHistory;
StreamSound *gStreamSound;

MicrophoneHistory::MicrophoneHistory() {
    s32 i;
    mWriteIndex = 0;
    mLevelSum = 0;
    mPeakLevel = 0;
    mSumsValid = FALSE;
    mMicrophoneDisabled = FALSE;
    gMicrophoneHistory = this;
    mLastQueryVBlank = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    for (i = 0; i < 30; i++) {
        mLevels[i] = 0;
        mLevelChanges[i] = 0;
    }
    SetMicrophoneEnabled(gMicrophone, TRUE);
}

MicrophoneHistory::~MicrophoneHistory() {
    SetMicrophoneEnabled(gMicrophone, FALSE);
    gMicrophoneHistory = NULL;
}

// Sample the microphone into the level and change rings.
void UpdateMicrophoneHistory(MicrophoneHistory *history) {
    u32 sample;
    if (((OSSystemWork *) 0x027ffc00)->mVblankCount - history->mLastQueryVBlank > 600) {
        if (history->mMicrophoneDisabled == 0) {
            SetMicrophoneEnabled(gMicrophone, FALSE);
            history->mMicrophoneDisabled = TRUE;
        }
    } else if (history->mMicrophoneDisabled == 1) {
        SetMicrophoneEnabled(gMicrophone, TRUE);
        history->mMicrophoneDisabled = FALSE;
    }
    if (history->mMicrophoneDisabled != 0) {
        history->mLevels[history->mWriteIndex] = 0;
        history->mLevelChanges[history->mWriteIndex] = 0;
    } else {
        u8 previousLevel;
        u32 threshold;
        u8 level;
        s32 change;
        s32 amplitude;
        sample = SampleMicrophone(gMicrophone);
        previousLevel = GetMicrophoneHistoryValue(history, history->mLevels, -1);
        if (previousLevel > 2) {
            threshold = 1;
        } else {
            threshold = 2;
        }
        amplitude = ((s8 *) &sample)[0];
        if (amplitude < 0) {
            amplitude = -amplitude;
        }
        level = amplitude;
        if (level < threshold) {
            level = 0;
        }
        history->mLevels[history->mWriteIndex] = level;
        change = level - previousLevel;
        if (change < 0) {
            change = -change;
        }
        history->mLevelChanges[history->mWriteIndex] = change;
    }
    history->mWriteIndex = history->mWriteIndex + 1;
    if (history->mWriteIndex >= 30) {
        history->mWriteIndex = 0;
    }
    history->mSumsValid = FALSE;
}

// Peak level and level total both pass limits that grow with strength.
BOOL IsMicrophoneLoud(MicrophoneHistory *history, u32 strength) {
    history->mLastQueryVBlank = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    RefreshMicrophoneStats(history);
    if (strength > 100) {
        strength = 100;
    }
    if ((strength >> 2) + 4 <= history->mPeakLevel && ((strength >> 1) + 1) * 15 <= history->mLevelSum) {
        return TRUE;
    }
    return FALSE;
}

void RefreshMicrophoneStats(MicrophoneHistory *history) {
    if (history->mSumsValid == 0) {
        u32 i;
        history->mPeakLevel = 0;
        history->mLevelSum = 0;
        for (i = 0; i < 30; i++) {
            if (history->mPeakLevel < history->mLevels[i]) {
                history->mPeakLevel = history->mLevels[i];
            }
            history->mLevelSum += history->mLevels[i];
        }
        history->mSumsValid = TRUE;
    }
}

// Ring entry at an offset from the write index.
u8 GetMicrophoneHistoryValue(MicrophoneHistory *history, u8 *values, s32 offset) {
    s32 index = history->mWriteIndex + offset;
    if (index > 30) {
        while (index > 30) {
            index -= 30;
        }
    } else if (index < 0) {
        while (index < -30) {
            index += 30;
        }
        index += 30;
    }
    return values[index];
}

#pragma thumb off
