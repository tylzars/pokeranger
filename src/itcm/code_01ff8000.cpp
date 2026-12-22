#include "itcm/code_01ff8000.h"

#pragma thumb off

Unk020021e8C *StartAnimLoop(Unk020020d4 *player, Unk02007048B *data, Unk020021e8C *command) {
    s16 *commandPos;
    commandPos = &player->mUnk_04;
    player->mUnk_06 = command->mUnk_02;
    while (command != data->mUnk_00->mUnk_00[player->mUnk_01][player->mUnk_04]) {
        *commandPos = *commandPos + 1;
    }

    player->mUnk_04 += 1;
    player->mUnk_08 = player->mUnk_04;
    return command + 1;
}

Unk020021e8C *RepeatAnimLoop(Unk020020d4 *player, Unk02007048B *data) {
    Unk020021e8C *command;

    player->mUnk_06 = player->mUnk_06 - 1;
    if (player->mUnk_06 <= 0) {
        player->mUnk_04 = player->mUnk_04 + 1;
        command = data->mUnk_00->mUnk_00[player->mUnk_01][player->mUnk_04];
        if (command == NULL) {
            player->mUnk_0c = 0;
            player->mUnk_0a = player->mUnk_0c;
            player->mUnk_04 = player->mUnk_0a;
            command = data->mUnk_00->mUnk_00[player->mUnk_01][player->mUnk_04];
        }
    } else {
        player->mUnk_04 = player->mUnk_08;
        command = data->mUnk_00->mUnk_00[player->mUnk_01][player->mUnk_04];
    }
    return command;
}

void ExecAnimCommands(Unk020020d4 *player, Unk02007048B *data, u32 *velocity, u32 *accel) {
    Unk020021e8C *command;
    s32 running;

    command = data->mUnk_00->mUnk_00[player->mUnk_01][player->mUnk_04];
    if (command == NULL) {
        player->mUnk_0f = player->mUnk_0f | 1;
        return;
    }
    running = TRUE;
    while (running != 0) {
        switch (command->mUnk_00) {
            case 0x101:
                player->mUnk_02 = command->mUnk_02;
                running = FALSE;
                break;
            case 0x102:
                player->mUnk_00 = command->mUnk_02;
                command++;
                break;
            case 0x103:
                velocity[0] = command->mUnk_02;
                command++;
                break;
            case 0x104:
                velocity[1] = command->mUnk_02;
                command++;
                break;
            case 0x105:
                accel[0] = command->mUnk_02;
                command++;
                break;
            case 0x106:
                accel[1] = command->mUnk_02;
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

void AdvanceAnim(Unk020020d4 *player, Unk02007048B *data, u32 *velocity, u32 *accel, s32 stopAtEnd) {
    s32 i;
    s16 *commandPos;

    if (player->mUnk_0f & 1) {
        return;
    }
    if (data->mUnk_00->mUnk_04 != 0) {
        if (data->mUnk_00->mUnk_04 < player->mUnk_01) {
            player->mUnk_01 = 0;
        }
    }
    commandPos = &player->mUnk_04;
    for (i = 0; i < player->mUnk_0e; i++) {
        player->mUnk_02 = player->mUnk_02 - 1;
        if (player->mUnk_02 <= 0) {
            *commandPos = *commandPos + 1;
            if (data->mUnk_00->mUnk_00[player->mUnk_01][player->mUnk_04] == NULL) {
                if (stopAtEnd == 0) {
                    player->mUnk_04 = 0;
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
