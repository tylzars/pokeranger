#include "Sprite/anim_command_runner.h"

#pragma thumb off

AnimCommand *StartAnimLoop(AnimPlayer *player, ObjDescEntry *data, AnimCommand *command) {
    s16 *commandPos;
    commandPos = &player->mCommandPos;
    player->mLoopRemaining = command->mValue;
    while (command != data->mAnimList->mLists[player->mAnimIndex][player->mCommandPos]) {
        *commandPos = *commandPos + 1;
    }

    player->mCommandPos += 1;
    player->mLoopStartPos = player->mCommandPos;
    return command + 1;
}

AnimCommand *RepeatAnimLoop(AnimPlayer *player, ObjDescEntry *data) {
    AnimCommand *command;

    player->mLoopRemaining = player->mLoopRemaining - 1;
    if (player->mLoopRemaining <= 0) {
        player->mCommandPos = player->mCommandPos + 1;
        command = data->mAnimList->mLists[player->mAnimIndex][player->mCommandPos];
        if (command == NULL) {
            player->mOffsetY = 0;
            player->mOffsetX = player->mOffsetY;
            player->mCommandPos = player->mOffsetX;
            command = data->mAnimList->mLists[player->mAnimIndex][player->mCommandPos];
        }
    } else {
        player->mCommandPos = player->mLoopStartPos;
        command = data->mAnimList->mLists[player->mAnimIndex][player->mCommandPos];
    }
    return command;
}

// Runs an animation's commands up to the next frame wait; a missing command or a stop pauses it.
void ExecAnimCommands(AnimPlayer *player, ObjDescEntry *data, u32 *velocity, u32 *accel) {
    AnimCommand *command;
    BOOL running;

    command = data->mAnimList->mLists[player->mAnimIndex][player->mCommandPos];
    if (command == NULL) {
        player->mFlags = player->mFlags | ANIM_FLAG_PAUSED;
        return;
    }
    running = TRUE;
    while (running != 0) {
        switch (command->mCode) {
            case ANIM_CMD_FRAME:
                player->mFrameTimer = command->mValue;
                running = FALSE;
                break;
            case ANIM_CMD_CELL:
                player->mCellIndex = command->mValue;
                command++;
                break;
            case ANIM_CMD_VELOCITY_X:
                velocity[0] = command->mValue;
                command++;
                break;
            case ANIM_CMD_VELOCITY_Y:
                velocity[1] = command->mValue;
                command++;
                break;
            case ANIM_CMD_ACCEL_X:
                accel[0] = command->mValue;
                command++;
                break;
            case ANIM_CMD_ACCEL_Y:
                accel[1] = command->mValue;
                command++;
                break;
            case ANIM_CMD_LOOP_START:
                command = StartAnimLoop(player, data, command);
                break;
            case ANIM_CMD_LOOP_END:
                command = RepeatAnimLoop(player, data);
                break;
            case ANIM_CMD_STOP:
                player->mFlags = player->mFlags | ANIM_FLAG_PAUSED;
                return;
            default:
                player->mFlags = player->mFlags | ANIM_FLAG_PAUSED;
                return;
        }
    }
}

void AdvanceAnim(AnimPlayer *player, ObjDescEntry *data, u32 *velocity, u32 *accel, BOOL stopAtEnd) {
    s32 i;
    s16 *commandPos;

    if (player->mFlags & ANIM_FLAG_PAUSED) {
        return;
    }
    if (data->mAnimList->mCount != 0) {
        if (data->mAnimList->mCount < player->mAnimIndex) {
            player->mAnimIndex = 0;
        }
    }
    commandPos = &player->mCommandPos;
    for (i = 0; i < player->mStepsPerCall; i++) {
        player->mFrameTimer = player->mFrameTimer - 1;
        if (player->mFrameTimer <= 0) {
            *commandPos = *commandPos + 1;
            if (data->mAnimList->mLists[player->mAnimIndex][player->mCommandPos] == NULL) {
                if (stopAtEnd == 0) {
                    player->mCommandPos = 0;
                    player->mOffsetY = 0;
                    player->mOffsetX = player->mOffsetY;
                }
            }
            ExecAnimCommands(player, data, velocity, accel);
        }
        velocity[0] = velocity[0] + accel[0];
        velocity[1] = velocity[1] + accel[1];
        player->mOffsetX = player->mOffsetX + velocity[0];
        player->mOffsetY = player->mOffsetY + velocity[1];
    }
}
