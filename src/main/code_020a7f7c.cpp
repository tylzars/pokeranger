#include "main/code_020a7f7c.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02007010.h"
#include "main/code_01ff8000.h"
#include "main/code_020147d4.h"
#include "main/code_0206fd84.h"
#include "main/code_0201dba4.h"
#include "main/code_02001afc.h"

#pragma thumb on

Unk020a7828C *ExecTrialMapCommands(UnkStruct_020a7828 *trial, Unk020a7828C *command) {
    Unk020a7828B params;
    Unk020a7828D picks[32];
    s32 running;
    s32 pickCount;
    s32 j;
    s32 effect;
    s32 secondCount;
    s32 maxLineLength;

    running = TRUE;
    params.mUnk_02e = 0;
    params.mUnk_030 = 0;
    params.mUnk_020[0] = running;
    params.mUnk_020[4] = 0;
    params.mUnk_020[8] = 0;
    params.mUnk_020[7] = 0;
    params.mUnk_020[9] = 0;
    params.mUnk_020[10] = 0;
    params.mUnk_018 = 0;
    params.mUnk_020[12] = 0;
    while (running) {
        switch (command->mUnk_00) {
            case 12:
                if (command->mUnk_02 == 2 || command->mUnk_02 == 35) {
                    pickCount = PickTrialSpawns(trial, command->mUnk_02, command->mUnk_04, picks, command->mUnk_0c);
                    for (j = 0; j < pickCount; j++) {
                        if (params.mUnk_02e < 8) {
                            params.mUnk_034[params.mUnk_02e].mUnk_00 = picks[j].mUnk_00;
                            params.mUnk_034[params.mUnk_02e].mUnk_18 = picks[j].mUnk_04;
                            params.mUnk_034[params.mUnk_02e].mUnk_1a = picks[j].mUnk_08 * 60;
                            params.mUnk_034[params.mUnk_02e].mUnk_04 = 0;
                            params.mUnk_034[params.mUnk_02e].mUnk_08 = func_020b2bb8(&trial->mUnk_004, 96) << 9;
                            params.mUnk_034[params.mUnk_02e].mUnk_0c = 0;
                            params.mUnk_034[params.mUnk_02e].mUnk_10 = func_020b2bb8(&trial->mUnk_004, 64) << 9;
                            params.mUnk_034[params.mUnk_02e].mUnk_14 = 0x3244;
                            params.mUnk_034[params.mUnk_02e].mUnk_1c = 0;
                            params.mUnk_02e++;
                        }
                    }
                } else if (command->mUnk_02 == 52) {
                    if (command->mUnk_08 > 0) {
                        trial->mUnk_33c = data_020f4fbc->mUnk_14 + (command->mUnk_04 - 1000);
                        trial->mUnk_340 = 0;
                        trial->mUnk_342 = command->mUnk_08;
                    } else {
                        trial->mUnk_33c = NULL;
                    }
                } else if (command->mUnk_02 == 37) {
                    if (command->mUnk_08 > 0) {
                        trial->mUnk_360 = data_020f4fbc->mUnk_14 + (command->mUnk_04 - 1000);
                        trial->mUnk_364 = command->mUnk_08;
                        trial->mUnk_366 = command->mUnk_0c;
                    } else {
                        trial->mUnk_360 = NULL;
                    }
                } else if (command->mUnk_02 == 30) {
                    secondCount = PickTrialSpawns(trial, command->mUnk_02, command->mUnk_04, picks, command->mUnk_0c);
                    for (j = 0; j < secondCount; j++) {
                        if (params.mUnk_02e < 32) {
                            params.mUnk_134[params.mUnk_030].mUnk_00 = picks[j].mUnk_00;
                            params.mUnk_134[params.mUnk_030].mUnk_04 = command->mUnk_04 == 236 ? 1 : 0;
                            params.mUnk_134[params.mUnk_030].mUnk_06 = -1;
                            params.mUnk_030++;
                        }
                    }
                } else if (command->mUnk_02 == 31) {
                    if (params.mUnk_02e != 0) {
                        params.mUnk_034[params.mUnk_02e - 1].mUnk_08 = command->mUnk_04 << 9;
                        params.mUnk_034[params.mUnk_02e - 1].mUnk_0c = command->mUnk_08 << 9;
                        params.mUnk_034[params.mUnk_02e - 1].mUnk_10 = -command->mUnk_0c << 9;
                    }
                } else if (command->mUnk_02 == 32) {
                } else if (command->mUnk_02 == 33) {
                    trial->mUnk_344 = command->mUnk_04;
                    trial->mUnk_346 = command->mUnk_08;
                    trial->mUnk_348 = command->mUnk_0c;
                    trial->mUnk_370 = 0;
                } else if (command->mUnk_02 == 34) {
                    if (command->mUnk_04 == 0) {
                        trial->mUnk_318->func_v20();
                    } else {
                        trial->mUnk_318->func_v19(command->mUnk_04);
                    }
                } else if (command->mUnk_02 == 38) {
                    trial->mUnk_338 = command->mUnk_04;
                }
                command++;
                break;
            case 22:
                if (command->mUnk_02 == 62) {
                    Vec3 upPos = trial->mUnk_318->mUnk_19ec;
                    upPos.x += (command->mUnk_04 + 128) << 9;
                    upPos.z += (96 - command->mUnk_08) << 9;
                    SetBillboardPosition(&trial->mUnk_01c, &upPos);
                    trial->mUnk_01c.mUnk_80 = 0;
                    trial->mUnk_01c.mUnk_84 &= ~1;
                    RestartBillboardAnim(&trial->mUnk_01c);
                    func_01ff8b04(&trial->mUnk_01c);
                    trial->mUnk_01c.mUnk_2a0.mUnk_0f &= ~1;
                    trial->mUnk_2d8 = 60;
                } else if (command->mUnk_02 == 63) {
                    Vec3 downPos = trial->mUnk_318->mUnk_19ec;
                    downPos.x += (command->mUnk_04 + 128) << 9;
                    downPos.z += (96 - command->mUnk_08) << 9;
                    SetBillboardPosition(&trial->mUnk_01c, &downPos);
                    trial->mUnk_01c.mUnk_80 = -0x8000;
                    trial->mUnk_01c.mUnk_84 &= ~1;
                    RestartBillboardAnim(&trial->mUnk_01c);
                    func_01ff8b04(&trial->mUnk_01c);
                    trial->mUnk_01c.mUnk_2a0.mUnk_0f &= ~1;
                    trial->mUnk_2d8 = 60;
                } else if (command->mUnk_02 == 64) {
                    Vec3 rightPos = trial->mUnk_318->mUnk_19ec;
                    rightPos.x += (command->mUnk_04 + 128) << 9;
                    rightPos.z += (96 - command->mUnk_08) << 9;
                    SetBillboardPosition(&trial->mUnk_01c, &rightPos);
                    trial->mUnk_01c.mUnk_80 = 0x4000;
                    trial->mUnk_01c.mUnk_84 &= ~1;
                    RestartBillboardAnim(&trial->mUnk_01c);
                    func_01ff8b04(&trial->mUnk_01c);
                    trial->mUnk_01c.mUnk_2a0.mUnk_0f &= ~1;
                    trial->mUnk_2d8 = 60;
                } else if (command->mUnk_02 == 65) {
                    Vec3 leftPos = trial->mUnk_318->mUnk_19ec;
                    leftPos.x += (command->mUnk_04 + 128) << 9;
                    leftPos.z += (96 - command->mUnk_08) << 9;
                    SetBillboardPosition(&trial->mUnk_01c, &leftPos);
                    trial->mUnk_01c.mUnk_80 = -0x4000;
                    trial->mUnk_01c.mUnk_84 &= ~1;
                    RestartBillboardAnim(&trial->mUnk_01c);
                    func_01ff8b04(&trial->mUnk_01c);
                    trial->mUnk_01c.mUnk_2a0.mUnk_0f &= ~1;
                    trial->mUnk_2d8 = 60;
                } else if (command->mUnk_02 == 17) {
                    trial->mUnk_01c.mUnk_84 |= 1;
                }
                command++;
                break;
            case 17:
                if (command->mUnk_02 == 16) {
                    trial->mUnk_318->func_v45(1);
                    trial->mUnk_318->func_v54(0);
                } else if (command->mUnk_02 == 17) {
                    trial->mUnk_318->func_v45(0);
                    trial->mUnk_318->func_v54(1);
                }
                command++;
                break;
            case 25:
                if (command->mUnk_02 == 70) {
                    maxLineLength = command->mUnk_04;
                    if (maxLineLength == 0) {
                        maxLineLength = *(u16 *) ((u8 *) data_020f18ac +
                                                  data_020f18ac->mUnk_56e6[trial->mUnk_000] * 0x9f0 + 0x60d4);
                    }
                    trial->mUnk_318->func_v46(maxLineLength);
                } else if (command->mUnk_02 == 74) {
                    trial->mUnk_318->func_v49(1);
                } else if (command->mUnk_02 == 75) {
                    trial->mUnk_318->func_v49(0);
                } else if (command->mUnk_02 == 71) {
                    func_0207082c(data_020f4724, command->mUnk_04);
                    func_02070820(data_020f4724, command->mUnk_08);
                } else if (command->mUnk_02 == 72) {
                    func_02070814(data_020f4724, command->mUnk_04);
                }
                command++;
                break;
            case 26:
                if (command->mUnk_02 == 53) {
                    trial->mUnk_318->func_v47(0);
                } else if (command->mUnk_02 == 52) {
                    trial->mUnk_318->func_v47(1);
                }
                command++;
                break;
            case 30:
                if (command->mUnk_02 == 81) {
                    if (trial->mUnk_2f2 == 0) {
                        trial->mUnk_318->func_v65();
                        trial->mUnk_2f2 = TRUE;
                        running = FALSE;
                    } else if (trial->mUnk_318->func_v66() != 0) {
                        trial->mUnk_336 = 1;
                        running = FALSE;
                    } else {
                        trial->mUnk_2f2 = FALSE;
                        command++;
                    }
                } else if (command->mUnk_02 == 5 || command->mUnk_02 == 82) {
                    if (trial->mUnk_2f2 == 0) {
                        if (command->mUnk_02 == 5) {
                            effect = 13;
                        } else if (command->mUnk_02 == 82) {
                            effect = 14;
                        }
                        trial->mUnk_318->func_v67(effect);
                        trial->mUnk_2f2 = TRUE;
                        running = FALSE;
                    } else if (trial->mUnk_318->func_v68() != 0) {
                        trial->mUnk_336 = 1;
                        running = FALSE;
                    } else {
                        trial->mUnk_2f2 = FALSE;
                        command++;
                    }
                }
                break;
            default:
                running = FALSE;
                break;
        }
    }
    if (params.mUnk_02e != 0 || params.mUnk_030 != 0) {
        trial->mUnk_318->func_v43(&params);
        trial->mUnk_368 += params.mUnk_02e;
    }
    return command;
}

#pragma thumb off
