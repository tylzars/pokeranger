#pragma once

void SetStreamVolume(StreamSound *stream, s32 volume);
void StopStream(StreamSound *stream, s32 fadeFrames);
BOOL IsStreamPlaying(StreamSound *stream);
void PlayStream(StreamSound *stream, s32 number, BOOL isStreamNo);
BOOL IsSpeciesTableLoaded();
void InitStreamSound(StreamSound *stream);
void StopSharedStream(void *owner, s32 fadeFrames);
BOOL IsSharedStreamPlaying(void *owner);
void PlaySharedStream(void *owner, s32 number, BOOL isStreamNo);
