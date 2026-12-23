#pragma once

#include "types.h"

struct LoadedSoundGroup {
    /* 00 */ s32 mKind;
    /* 04 */ s32 mGroupNo;
};

class ModeSoundLoad {
public:
    virtual ~ModeSoundLoad();
    BOOL IsModeSoundSeqPlaying();
    s32 StopModeSoundSeq(s32 b);
    void StartSoundSeqWithGroup(s32 b, s32 c, s32 d);
    void LoadKind3SoundGroup(s32 b);
    void LoadKind2SoundGroup(s32 b);
    void LoadKind1SoundGroup(s32 b);
    void LoadKind0SoundGroup(s32 b);
    BOOL SetSoundGroup(s32 b, s32 c);
    BOOL AddSoundGroup(s32 b, s32 c);
    void ReloadSoundGroupsBeforeKind(s32 b);
    void UnloadSoundGroupsFromKind2();
    void UnloadSoundGroupsFromKind1();
    void UnloadSoundGroupsFromKind(s32 b);
    void ResetSoundGroups();
    BOOL IsSoundGroupLoaded(s32 b);
    BOOL IsSoundGroupLoadedAsKind(s32 b, s32 c);
    BOOL IsSoundGroupLoadedBelowKind3(s32 b);

    /* 04 */ s32 mPendingHeapState;
    /* 08 */ s32 mGroupCount;
    /* 0c */ s32 mKindHeapStates[4];
    /* 1c */ LoadedSoundGroup mGroups[8];
};
