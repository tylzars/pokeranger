#include "main/code_020a604c.h"
#include "main/code_020a5c54.h"
#include "main/code_020a6d18.h"
#include "main/code_020a8bb4.h"
#include "main/code_020a86a0.h"
#include "main/code_020a7f7c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b7ccc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02007484.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201f8d4.h"
#include "main/code_0205f778.h"
#include "main/code_020621d8.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_0206fd84.h"
#include "main/code_0209abc0.h"
#include "main/code_02053f40.h"
#include "code_020cbe2c.h"
#include "code_020be510.h"
#include "code_020bfaf0.h"
#include "file_archive_access_7.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_020a2fb4.h"
#include "main/code_02019218.h"
#include "main/code_020147d4.h"

#pragma thumb on

BOOL ApplyTrialConditions(UnkStruct_020a7828 *trial) {
// one flag per met condition action: success, failure, skip, end
    s32 succeed = FALSE;
    s32 fail = FALSE;
    s32 skip = FALSE;
    s32 end = FALSE;
    Unk020a7828H *condition;
    s32 i;
    for (condition = trial->mUnk_42c, i = 0; i < 16; condition++, i++) {
        if (condition->mUnk_00 != 0 && condition->mUnk_01 != 0) {
            s32 action = condition->mUnk_04;
            if (action == 9) {
                succeed = TRUE;
            } else if (action == 10) {
                fail = TRUE;
            } else if (action == 11) {
                skip = TRUE;
            } else if (action == 12) {
                end = TRUE;
            }
        }
    }
    if (fail != 0) {
        trial->mUnk_2f0 = TRUE;
        return TRUE;
    }
    if (succeed != 0) {
        trial->mUnk_2ef = TRUE;
        return TRUE;
    }
    if (end != 0) {
        trial->mUnk_2f1 = TRUE;
        return TRUE;
    }
    if (skip != 0) {
        while (trial->mUnk_018->mUnk_00 != 9 && trial->mUnk_018->mUnk_00 != 6) {
            trial->mUnk_018++;
        }
        if (trial->mUnk_018->mUnk_00 == 9) {
            if (trial->mUnk_018->mUnk_02 == 14) {
                s32 j;
                Unk020a7828H *slot;
                for (slot = trial->mUnk_42c, j = 0; j < 16; slot++, j++) {
                    if (slot->mUnk_00 != 0) {
                        slot->mUnk_00 = FALSE;
                    }
                }
            } else if (trial->mUnk_018->mUnk_02 == 15) {
                s32 j;
                Unk020a7828H *slot;
                for (slot = trial->mUnk_42c, j = 0; j < 16; slot++, j++) {
                    if (slot->mUnk_00 != 0 && slot->mUnk_01 != 0) {
                        slot->mUnk_00 = FALSE;
                    }
                }
            }
            trial->mUnk_018++;
            trial->mUnk_336 = 0;
        }
        return FALSE;
    }
    return FALSE;
}

static inline s32 func_020a6084_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void UpdateTrialCommands(UnkStruct_020a7828 *trial) {
    Unk020a7828C *next;
    if (trial->mUnk_336 != 0) {
        trial->mUnk_336--;
    } else {
        while (trial->mUnk_336 == 0) {
            next = ExecTrialCommand(trial, trial->mUnk_018);
            if (trial->mUnk_018 == next) {
                next = ExecTrialMapCommands(trial, trial->mUnk_018);
            }
            if (trial->mUnk_018 == next) {
                return;
            }
            trial->mUnk_018 = next;
        }
    }
}

s32 GetMetConditionKind(UnkStruct_020a7828 *trial) {
    s32 i;
// which special condition has been met, 0 for none
    for (i = 0; i < 16; i++) {
        u8 *entry = (u8 *) trial + i * 24;
        if (entry[0x42c] != 0 && entry[0x42d] != 0) {
            u16 variant = *(u16 *) (entry + 0x436);
            if (variant == 0x34) {
                return 1;
            }
            if (variant == 0x35) {
                return 2;
            }
            if (variant == 0x27) {
                return 3;
            }
        }
    }
    return 0;
}

BOOL IsTrialQuitAllowed(UnkStruct_020a7828 *trial) {
    if (trial->mUnk_2e5 == 0) {
        return FALSE;
    }
    if (trial->mUnk_318 == NULL) {
        return FALSE;
    }
    if (trial->mUnk_318->func_v78() == 0) {
        return FALSE;
    }
    if (trial->mUnk_2f2 != 0) {
        return FALSE;
    }
    if (trial->mUnk_2f7 != 0) {
        return FALSE;
    }
    if (trial->mUnk_32c == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 func_020a6afc(UnkStruct_020a7828 *trial) {
    if (IsTrialQuitAllowed(trial) == 0) {
        return FALSE;
    }
    if (trial->mUnk_333 == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL UpdateTrialStart(UnkStruct_020a7828 *trial) {
// plays the start effect if one is set; returns TRUE while it is running
    s32 started = FALSE;
    if (trial->mUnk_2f4 != 0) {
        if (trial->mUnk_32c != 0) {
            func_020707c8(data_020f4724);
            trial->mUnk_318->func_v52(1);
            trial->mUnk_318->func_v54(1);
            data_020f18c8->vfunc_92(trial->mUnk_32c, trial->mUnk_324);
            trial->mUnk_326 = TRUE;
            trial->mUnk_328 = 10;
        } else {
            trial->mUnk_326 = started;
            started = TRUE;
        }
        trial->mUnk_2f4 = FALSE;
    }
    if (trial->mUnk_326 == TRUE) {
        if (data_020f18c8->vfunc_93() == 0) {
            if (trial->mUnk_328 != 0) {
                trial->mUnk_328--;
            } else {
                data_020f18c8->vfunc_92(0, 0);
                trial->mUnk_32c = 0;
                trial->mUnk_326 = FALSE;
                started = TRUE;
            }
        }
    }
    if (started != 0 && trial->mUnk_2ea != 0) {
        if (trial->mUnk_2eb != 0) {
            trial->mUnk_318->func_v26(1);
        }
        if (trial->mUnk_2f3 == 0) {
            if (trial->mUnk_2ed != 0) {
                func_020707e8((Unk020707e8 *) data_020f4724);
            }
            data_020f18c8->vfunc_42(trial->mUnk_000);
            trial->mUnk_2f3 = TRUE;
        }
        trial->mUnk_318->func_v33();
    }
    if (trial->mUnk_326 != 0 || trial->mUnk_328 != 0) {
        return TRUE;
    }
    return FALSE;
}

u8 func_020a699c(UnkStruct_020a7828 *trial) {
    return trial->mUnk_2eb;
}

s32 func_020a696c(UnkStruct_020a7828 *trial) {
    if (func_020a699c(trial) == 0) {
        return 0;
    }
    if (trial->mUnk_2ea != 0) {
        return trial->mUnk_318->func_v29();
    }
    return 0;
}

s32 func_020a6954(UnkStruct_020a7828 *trial, s32 b) {
    return trial->mUnk_318->func_v21(b);
}

s32 func_020a693c(UnkStruct_020a7828 *trial) {
    return trial->mUnk_318->func_v22();
}

void StartTrialSuccess(UnkStruct_020a7828 *trial) {
    trial->mUnk_2f7 = TRUE;
    trial->mUnk_30e = 0x78;
    trial->mUnk_30c = 0x78;
    if (trial->mUnk_2e9 != 0) {
        if (GetMetConditionKind(trial) == 1) {
            trial->mUnk_310 = 5;
        } else {
            trial->mUnk_310 = 12;
            data_020f18c8->vfunc_84(0x91001, 0);
        }
    } else {
        trial->mUnk_30e = 30;
        trial->mUnk_30c = 30;
    }
    trial->mUnk_318->func_v79();
    data_020f1878->mUnk_1c.mUnk_01 = 1;
    data_020f1878->mUnk_54.mUnk_01 = 1;
}

void StartTrialFailure(UnkStruct_020a7828 *trial) {
    trial->mUnk_2f7 = TRUE;
    trial->mUnk_30e = 0x78;
    trial->mUnk_30c = 0x78;
    if (trial->mUnk_2e9 != 0) {
        if (GetMetConditionKind(trial) == 1) {
            trial->mUnk_310 = 10;
        } else {
            trial->mUnk_310 = 11;
        }
    } else {
        trial->mUnk_30e = 30;
        trial->mUnk_30c = 30;
    }
    if (GetMetConditionKind(trial) == 2) {
        trial->mUnk_318->func_v44();
    }
}

s32 UpdateTrialEnd(UnkStruct_020a7828 *trial) {
    if (trial->mUnk_30e > 0) {
        trial->mUnk_30e--;
        if (trial->mUnk_30e == 0 && trial->mUnk_2e9 != 0) {
            data_020f18c8->vfunc_92(trial->mUnk_310, 0);
        }
    } else if (trial->mUnk_30c > 0) {
        trial->mUnk_30c--;
    } else if (trial->mUnk_2f8 == 0) {
        if (data_020f18c8->vfunc_93() == 0) {
            trial->mUnk_2f8 = TRUE;
        }
    }
    return 0;
}

u8 UpdateQuitPrompt(UnkStruct_020a7828 *trial) {
// asks whether to quit; returns 1 to block commands, conditions and spawns, 2 to hold spawns and the frame count
    u8 result = 0;
    switch (trial->mUnk_333) {
        case 0:
            return result;
        case 1:
            if (IsTrialQuitAllowed(trial) == 0) {
                result = 0;
                trial->mUnk_333 = 0;
                break;
            }
            trial->mUnk_318->func_v79();
            result = 1;
            data_020f1878->mUnk_54.mUnk_01 = 1;
            trial->mUnk_334 = 0;
            trial->mUnk_333 = 2;
            break;
        case 2:
            if (IsTrialQuitAllowed(trial) == 0) {
                UnkStruct_020f1878 *input = data_020f1878;
                Unk02001af4 *state = &input->mUnk_54;
                result = 0;
                state->mUnk_00 = result;
                state->mUnk_01 = state->mUnk_00;
                trial->mUnk_333 = result;
                break;
            }
            if (trial->mUnk_334++ > 10) {
                MessageWindow *window = func_0209ac38(3, 0xda0015, 0, 0, 0, 0);
                window->mUnk_f4 = 0;
                window->mUnk_f6 = 0;
                func_02070aac(data_020f4724, 7, 0x80, 0x60, 0);
                func_0201ff94(data_020f18c8, 30);
                trial->mUnk_333 = 3;
                result = 2;
            } else {
                result = 1;
            }
            break;
        case 3:
            if (IsTrialQuitAllowed(trial) == 0) {
                Unk02001af4 *state;
                UnkStruct_020f1878 *input;
                func_0209abe0(3);
                if (data_020f4724->mUnk_09c != NULL) {
                    data_020f4724->mUnk_09c->vfunc_11(15);
                }
                func_0201ff94(data_020f18c8, 127);
                input = data_020f1878;
                state = &input->mUnk_54;
                result = 0;
                state->mUnk_00 = result;
                state->mUnk_01 = state->mUnk_00;
                trial->mUnk_333 = result;
                break;
            } else {
                s32 choice;
                if (data_020f4724->mUnk_09c != NULL) {
                    choice = data_020f4724->mUnk_09c->vfunc_19();
                } else {
                    choice = -1;
                }
                if (choice == 0) {
                    func_0209abe0(3);
                    trial->mUnk_334 = 0;
                    trial->mUnk_333 = 10;
                } else if (choice == 1) {
                    func_0209abe0(3);
                    trial->mUnk_334 = 0;
                    trial->mUnk_333 = 20;
                }
                result = 2;
            }
            break;
        case 10:
            if (trial->mUnk_334++ > 60) {
                trial->mUnk_333 = 11;
            }
            result = 2;
            break;
        case 11: {
            UnkStruct_020f1878 *input = data_020f1878;
            Unk02001af4 *state = &input->mUnk_54;
            state->mUnk_00 = result;
            state->mUnk_01 = state->mUnk_00;
            trial->mUnk_2f1 = TRUE;
            result = 2;
            break;
        }
        case 20:
            if (trial->mUnk_334++ > 60) {
                Unk02001af4 *state;
                UnkStruct_020f1878 *input;
                func_0201ff94(data_020f18c8, 127);
                input = data_020f1878;
                state = &input->mUnk_54;
                state->mUnk_00 = 0;
                state->mUnk_01 = state->mUnk_00;
                trial->mUnk_333 = 0;
            }
            result = 2;
            break;
    }
    return result;
}

s32 func_020a63b8(UnkStruct_020a7828 *trial) {
    s32 busy = FALSE;
    s32 held = FALSE;
    s32 prompting = FALSE;
    s32 promptResult = UpdateQuitPrompt(trial);
    if (promptResult == 1) {
        prompting = TRUE;
    } else if (promptResult == 2) {
        held = TRUE;
    }
    func_020a8bf0(trial);
    if (trial->mUnk_2ef == 0 && trial->mUnk_2f0 == 0 && trial->mUnk_2f1 == 0 && prompting == 0) {
        UpdateTrialCommands(trial);
    }
    if (prompting == 0) {
        if (UpdateTrialConditions(trial) != 0 && ApplyTrialConditions(trial) != 0 && trial->mUnk_2ea != 0) {
            trial->mUnk_318->func_v35();
        }
        if (trial->mUnk_2f8 == 0 && trial->mUnk_2f7 == 0) {
            if (trial->mUnk_2ef != 0) {
                StartTrialSuccess(trial);
            } else if (trial->mUnk_2f0 != 0) {
                StartTrialFailure(trial);
            }
        }
        if (trial->mUnk_2f7 != 0) {
            UpdateTrialEnd(trial);
        }
        if (UpdateTrialStart(trial) != 0) {
            busy = TRUE;
        }
    }
    if (trial->mUnk_2ed == 0) {
        func_02070884(data_020f4724, 10);
        func_02070878(data_020f4724, 10);
        func_020707e8((Unk020707e8 *) data_020f4724);
    }
    if (func_0209abc0(6) == 0) {
        busy = TRUE;
    }
    if (trial->mUnk_332 != 0) {
        held = TRUE;
    }
    if (trial->mUnk_330 != 0) {
        trial->mUnk_330--;
        held = TRUE;
    }
    if (held == 0 && prompting == 0) {
        UpdateTrialSpawns(trial);
    }
    if (held == 0) {
        trial->mUnk_304++;
    }
    RemoveInactiveCharacters(trial);
    UpdateHpRecovery(trial);
    if (trial->mUnk_2e7 != 0) {
        UnkStruct_020f1878 *input = data_020f1878;
        input->mUnk_b1 = (held != 0 || busy != 0) ? 1 : 0;
    }
    func_02066a68(&trial->mUnk_01c);
    func_020a8e64(trial);
    if (trial->mUnk_2ef != 0 && trial->mUnk_2f8 != 0) {
        return 4;
    }
    if (trial->mUnk_2f0 != 0 && trial->mUnk_2f8 != 0) {
        return 5;
    }
    if (trial->mUnk_2f1 != 0) {
        return 6;
    }
    if (held != 0) {
        return 3;
    }
    if (busy != 0) {
        return 2;
    }
    return 1;
}

void func_020a6364(UnkStruct_020a7828 *trial) {
    if (trial->mUnk_318 != NULL) {
        UnkStruct_02053f40 *camera = (UnkStruct_02053f40 *) data_020f44bc->mUnk_6f18;
        if (camera != NULL) {
            if (camera->func_02053b5c((Map *) trial->mUnk_318) != 0) {
                Vec3 *position = trial->mUnk_01c.vfunc_08();
                func_02007484(&trial->mUnk_01c, position->z, 3);
                camera->func_02053b44();
            }
        }
    }
}

void RemoveInactiveCharacters(UnkStruct_020a7828 *trial) {
    Unk02003260A *character = *trial->mUnk_318->func_v10();
    Unk02003260A *next;
// records and deletes every character that is no longer active, except kind 3
    while (character != NULL) {
        next = (Unk02003260A *) character->mUnk_490;
        if ((character->mUnk_418 & 0x10) == 0 && character->mUnk_4a0 != 3) {
            if (character->vfunc_90() != 0) {
                AddRemovedRecord(trial, character, 1);
                trial->mUnk_36c++;
                trial->mUnk_308++;
                trial->mUnk_370++;
                if (trial->mUnk_2e5 != 0 && character->vfunc_44() == 7) {
                    s32 points = character->mUnk_728 - 1;
                    if (points > 0) {
                        if (points > 10) {
                            points = 10;
                        }
                        trial->mUnk_34a += points;
                    }
                }
            } else {
                AddRemovedRecord(trial, character, 0);
            }
            if (trial->mUnk_2e4 != 0) {
                func_0201a3d8(data_020f18b0, 0x11000006, character->mUnk_71c);
            }
            trial->mUnk_318->func_v81(character);
            if (character != NULL) {
                character->vfunc_04();
            }
        }
        character = next;
    }
}

void func_020a6224(UnkStruct_020a7828 *trial) {
    s32 i;
    trial->mUnk_5ac = 0;
    for (i = 0; i < 32; i++) {
        trial->mUnk_5b0[i].mUnk_00 = 0;
        trial->mUnk_5b0[i].mUnk_04 = 0;
    }
}

void AddRemovedRecord(UnkStruct_020a7828 *trial, Unk02003260A *character, u8 flag) {
    trial->mUnk_5b0[trial->mUnk_5ac].mUnk_00 = character->vfunc_10();
    trial->mUnk_5b0[trial->mUnk_5ac].mUnk_04 = character->vfunc_1c();
    trial->mUnk_5b0[trial->mUnk_5ac].mUnk_08 = flag;
    trial->mUnk_5ac++;
    if (trial->mUnk_5ac == 32) {
        trial->mUnk_5ac = 0;
    }
}

void UpdateHpRecovery(UnkStruct_020a7828 *trial) {
    s32 changed = FALSE;
    if (trial->mUnk_34a > 0) {
        if (trial->mUnk_34c != 0) {
            trial->mUnk_34c--;
        } else {
            MenuMgr *menu = data_020f4724;
            if (menu->mUnk_204 == menu->mUnk_0b4.mUnk_104) {
                trial->mUnk_34a = 0;
                trial->mUnk_34c = 0;
                changed = TRUE;
            } else {
                func_02070838(data_020f4724);
                trial->mUnk_350.func_v2(0x3a);
                trial->mUnk_34a--;
                trial->mUnk_34c = 10;
                changed = TRUE;
            }
        }
    }
    if (changed != 0) {
        if (trial->mUnk_34a > 0) {
            if (trial->mUnk_34d == 0) {
                func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 1);
                trial->mUnk_34d = TRUE;
            }
        } else if (trial->mUnk_34d != 0) {
            func_02062218(OFFSET_PTR(Unk02063384, data_020f4724, 0xb4), 0);
            trial->mUnk_34d = FALSE;
        }
    }
}

UnkStruct_0204774c *func_020a60fc(UnkStruct_020a7828 *trial) {
    return trial->mUnk_318;
}

void func_020a60ec(void *owner, s32 number, s32 isStreamNo) {
    func_020a5fa8(data_020f4fb4, number, isStreamNo);
}

s32 func_020a60dc(void *owner) {
    return IsStreamPlaying(data_020f4fb4);
}

void func_020a60cc(void *owner, s32 fadeFrames) {
    func_020a5f58(data_020f4fb4, fadeFrames);
}

Unk020f4fb4 *func_020a6084(Unk020f4fb4 *stream) {
    FSFile file;
    func_020cbe2c(&file);
    data_020f4fb4 = stream;
    stream->mUnk_0c = -1;
    stream->mUnk_10 = 0;
    stream->mUnk_14 = 0x7f;
    stream->mUnk_04 = 0;
    InitStreamHeap(stream);
    if (func_020a6084_inline(&file) != 0) {
        FS_CloseFile(&file);
    }
    return stream;
}

void InitStreamHeap(Unk020f4fb4 *stream) {
    stream->mUnk_08 = func_020b20e8(0x20e0);
    stream->mUnk_04 = NNS_SndHeapCreate((void *) (((u32) stream->mUnk_08 + 31) & ~31), 0x20c0);
    func_020c1204(10, stream->mUnk_04);
    func_020c0fac((NNSSndStrmPlayer **) stream);
    stream->mUnk_0c = 0;
}
