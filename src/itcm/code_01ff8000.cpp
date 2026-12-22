#include "itcm/code_01ff8000.h"

#pragma thumb off

AnimCommand *StartAnimLoop(AnimPlayer *player, Unk02007048B *data, AnimCommand *command) {
    s16 *commandPos;
    commandPos = &player->mCommandPos;
    player->mLoopRemaining = command->mValue;
    while (command != data->mUnk_00->mLists[player->mAnimIndex][player->mCommandPos]) {
        *commandPos = *commandPos + 1;
    }

    player->mCommandPos += 1;
    player->mLoopStartPos = player->mCommandPos;
    return command + 1;
}

AnimCommand *RepeatAnimLoop(AnimPlayer *player, Unk02007048B *data) {
    AnimCommand *command;

    player->mLoopRemaining = player->mLoopRemaining - 1;
    if (player->mLoopRemaining <= 0) {
        player->mCommandPos = player->mCommandPos + 1;
        command = data->mUnk_00->mLists[player->mAnimIndex][player->mCommandPos];
        if (command == NULL) {
            player->mUnk_0c = 0;
            player->mUnk_0a = player->mUnk_0c;
            player->mCommandPos = player->mUnk_0a;
            command = data->mUnk_00->mLists[player->mAnimIndex][player->mCommandPos];
        }
    } else {
        player->mCommandPos = player->mLoopStartPos;
        command = data->mUnk_00->mLists[player->mAnimIndex][player->mCommandPos];
    }
    return command;
}

void ExecAnimCommands(AnimPlayer *player, Unk02007048B *data, u32 *velocity, u32 *accel) {
    AnimCommand *command;
    s32 running;

    command = data->mUnk_00->mLists[player->mAnimIndex][player->mCommandPos];
    if (command == NULL) {
        player->mUnk_0f = player->mUnk_0f | 1;
        return;
    }
    running = TRUE;
    while (running != 0) {
        switch (command->mCode) {
            case 0x101:
                player->mFrameTimer = command->mValue;
                running = FALSE;
                break;
            case 0x102:
                player->mUnk_00 = command->mValue;
                command++;
                break;
            case 0x103:
                velocity[0] = command->mValue;
                command++;
                break;
            case 0x104:
                velocity[1] = command->mValue;
                command++;
                break;
            case 0x105:
                accel[0] = command->mValue;
                command++;
                break;
            case 0x106:
                accel[1] = command->mValue;
                command++;
                break;
            case 0x110:
                command = StartAnimLoop(player, data, command);
                break;
            case 0x20:
                command = RepeatAnimLoop(player, data);
                break;
            case 0x50:
                player->mUnk_0f = player->mUnk_0f | 1;
                return;
            default:
                player->mUnk_0f = player->mUnk_0f | 1;
                return;
        }
    }
}

void AdvanceAnim(AnimPlayer *player, Unk02007048B *data, u32 *velocity, u32 *accel, s32 stopAtEnd) {
    s32 i;
    s16 *commandPos;

    if (player->mUnk_0f & 1) {
        return;
    }
    if (data->mUnk_00->mCount != 0) {
        if (data->mUnk_00->mCount < player->mAnimIndex) {
            player->mAnimIndex = 0;
        }
    }
    commandPos = &player->mCommandPos;
    for (i = 0; i < player->mStepsPerCall; i++) {
        player->mFrameTimer = player->mFrameTimer - 1;
        if (player->mFrameTimer <= 0) {
            *commandPos = *commandPos + 1;
            if (data->mUnk_00->mLists[player->mAnimIndex][player->mCommandPos] == NULL) {
                if (stopAtEnd == 0) {
                    player->mCommandPos = 0;
                    player->mUnk_0c = 0;
                    player->mUnk_0a = player->mUnk_0c;
                }
            }
            ExecAnimCommands(player, data, velocity, accel);
        }
        velocity[0] = velocity[0] + accel[0];
        velocity[1] = velocity[1] + accel[1];
        player->mUnk_0a = player->mUnk_0a + velocity[0];
        player->mUnk_0c = player->mUnk_0c + velocity[1];
    }
}
