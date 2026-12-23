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
    s32 StopModeSoundSeq(s32 fadeFrames);
    void StartSoundSeqWithGroup(s32 groupNo, s32 seqNo, s32 fadeFrames);
    void LoadKind3SoundGroup(s32 groupNo);
    void LoadKind2SoundGroup(s32 groupNo);
    void LoadKind1SoundGroup(s32 groupNo);
    void LoadKind0SoundGroup(s32 groupNo);
    BOOL SetSoundGroup(s32 kind, s32 groupNo);
    BOOL AddSoundGroup(s32 kind, s32 groupNo);
    void ReloadSoundGroupsBeforeKind(s32 kind);
    void UnloadSoundGroupsFromKind2();
    void UnloadSoundGroupsFromKind1();
    void UnloadSoundGroupsFromKind(s32 kind);
    void ResetSoundGroups();
    BOOL IsSoundGroupLoaded(s32 groupNo);
    BOOL IsSoundGroupLoadedAsKind(s32 kind, s32 groupNo);
    BOOL IsSoundGroupLoadedBelowKind3(s32 groupNo);

    /* 04 */ s32 mPendingHeapState;
    /* 08 */ s32 mGroupCount;
    /* 0c */ s32 mKindHeapStates[4];
    /* 1c */ LoadedSoundGroup mGroups[8];
};
