#include "main/code_020d9978.h"
#include "main/code_020d9060.h"
#include "main/code_020d91e8.h"
#include "main/code_020da5a4.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off

// Runs the cleanup actions of each frame up to the given action
void RunUnwindActions(Unk020da588D *state, Unk020da588B *info, u8 *target) {
    u8 action;
    u8 *cursor;
    u8 *data;
    void (*destroy)(s32, s32);
    void (*callee)(s32);
    CatchRecord *record;
    s32 dtorArg;
    s32 zero;
    u32 inRegister;
    u32 objectInRegister;
    u32 count;
    s32 object;
    s32 value;
    u32 left;
    u32 memberLeft;
    u32 argInRegister;
    u32 secondInRegister;
    u32 lengthInRegister;
    s32 element;
    s32 branch;
    s32 localOffset;
    s32 condition;
    s32 condObjectOffset;
    s32 pointerAt;
    s32 arrayOffset;
    u32 arrayCount;
    u32 arrayStride;
    s32 flagZeroPointer;
    s32 flagZeroOffset;
    s32 partPointer;
    s32 partOffset;
    s32 partCondition;
    s32 partIfPointer;
    s32 partIfOffset;
    s32 arrayOwner;
    s32 arrayMember;
    u32 memberCount;
    u32 memberStride;
    s32 argPointer;
    s32 callCondition;
    s32 argIfPointer;
    u32 catchCodeOffset;
    s32 catchRecordOffset;
    s32 recordOffset;
    u32 typeCount;
    u32 codeOffset;
    s32 specRecordOffset;
    s32 objectPointer;
    s32 objectOffset;
    s32 addends[2];
    s32 firstAt;
    s32 secondAt;
    s32 firstOffset;
    s32 secondOffset;
    s32 startAt;
    s32 lengthAt;
    u32 stride;
    s32 skipped;

    dtorArg = -1;
    zero = 0;
    while (1) {
        cursor = info->mUnk_08;
        if (cursor == NULL) {
            LookupUnwindInfo(UnwindFrame(state, info), info);
            if (info->mUnk_04 == NULL) {
                CallTerminateHandler();
            }
            ReadFrameHeader(state, info);
            cursor = info->mUnk_08;
            if (cursor == NULL) {
                continue;
            }
        }
        action = *cursor;
        switch (action & EXCEPTION_ACTION_CODE_MASK) {
            case EXCEPTION_ACTION_BRANCH:
                ReadPackedSigned(cursor + 1, &branch);
                info->mUnk_08 = info->mUnk_08 + branch;
                break;
            case EXCEPTION_ACTION_DESTROY_LOCAL:
                data = ReadPackedSigned(cursor + 1, &localOffset);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                destroy((s32) state->mUnk_18 + localOffset, dtorArg);
                info->mUnk_08 = data + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_LOCAL_IF:
                inRegister = info->mUnk_08[0] & EXCEPTION_CONDITION_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &condition);
                data = ReadPackedSigned(data, &condObjectOffset);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                if ((inRegister != 0 ? (u8) state->mUnk_1c.mUnk_00[condition] : ((u8 *) state->mUnk_18)[condition]) !=
                    0) {
                    destroy((s32) state->mUnk_18 + condObjectOffset, dtorArg);
                }
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_POINTEE:
                inRegister = info->mUnk_08[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &pointerAt);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                destroy(inRegister != 0 ? state->mUnk_1c.mUnk_00[pointerAt]
                                        : *(s32 *) ((u8 *) state->mUnk_18 + pointerAt),
                        dtorArg);
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_ARRAY:
                data = ReadPackedSigned(cursor + 1, &arrayOffset);
                data = ReadPackedUnsigned(data, &arrayCount);
                data = ReadPackedUnsigned(data, &arrayStride);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                object = (s32) state->mUnk_18 + arrayOffset;
                count = arrayCount;
                object += count * arrayStride;
                if (count != 0) {
                    do {
                        object = object - arrayStride;
                        destroy(object, dtorArg);
                        count--;
                    } while (count != 0);
                }
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_FLAG_ZERO:
                inRegister = info->mUnk_08[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &flagZeroPointer);
                data = ReadPackedSigned(data, &flagZeroOffset);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                object = inRegister != 0 ? state->mUnk_1c.mUnk_00[flagZeroPointer]
                                         : *(s32 *) ((u8 *) state->mUnk_18 + flagZeroPointer);
                destroy(object + flagZeroOffset, zero);
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_PART:
                inRegister = info->mUnk_08[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &partPointer);
                data = ReadPackedSigned(data, &partOffset);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                object = inRegister != 0 ? state->mUnk_1c.mUnk_00[partPointer]
                                         : *(s32 *) ((u8 *) state->mUnk_18 + partPointer);
                destroy(object + partOffset, dtorArg);
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_PART_IF:
                objectInRegister = action & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &partCondition);
                data = ReadPackedSigned(data, &partIfPointer);
                data = ReadPackedSigned(data, &partIfOffset);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                if (((action & EXCEPTION_CONDITION_IN_REGISTER) != 0
                         ? (s16) state->mUnk_1c.mUnk_00[partCondition]
                         : *(s16 *) ((u8 *) state->mUnk_18 + partCondition)) != 0) {
                    object = objectInRegister != 0 ? state->mUnk_1c.mUnk_00[partIfPointer]
                                                   : *(s32 *) ((u8 *) state->mUnk_18 + partIfPointer);
                    destroy(object + partIfOffset, dtorArg);
                }
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_PART_ARRAY:
                inRegister = info->mUnk_08[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &arrayOwner);
                data = ReadPackedSigned(data, &arrayMember);
                data = ReadPackedUnsigned(data, &memberCount);
                data = ReadPackedUnsigned(data, &memberStride);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                if (inRegister != 0) {
                    object = state->mUnk_1c.mUnk_00[arrayOwner];
                    object += arrayMember;
                } else {
                    object = *(s32 *) ((u8 *) state->mUnk_18 + arrayOwner);
                    object += arrayMember;
                }
                memberLeft = memberCount;
                object += memberLeft * memberStride;
                if (memberLeft != 0) {
                    do {
                        object = object - memberStride;
                        destroy(object, dtorArg);
                        memberLeft--;
                    } while (memberLeft != 0);
                }
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_CALL_ON_POINTER:
                inRegister = info->mUnk_08[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &argPointer);
                callee =
                    (void (*)(s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 | (u32) data[3] << 24);
                cursor = data + 4;
                callee((inRegister != 0 ? state->mUnk_1c.mUnk_00[argPointer]
                                        : *(s32 *) ((u8 *) state->mUnk_18 + argPointer)));
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_CALL_ON_POINTER_IF:
                argInRegister = action & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &callCondition);
                data = ReadPackedSigned(data, &argIfPointer);
                callee =
                    (void (*)(s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 | (u32) data[3] << 24);
                cursor = data + 4;
                if (((action & EXCEPTION_CONDITION_IN_REGISTER) != 0 ? (u8) state->mUnk_1c.mUnk_00[callCondition]
                                                                     : ((u8 *) state->mUnk_18)[callCondition]) != 0) {
                    callee((argInRegister != 0 ? state->mUnk_1c.mUnk_00[argIfPointer]
                                               : *(s32 *) ((u8 *) state->mUnk_18 + argIfPointer)));
                }
                info->mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_CATCH_BLOCK:
                if (target == cursor) {
                    return;
                }
                info->mUnk_08 = ReadPackedSigned(ReadPackedUnsigned(cursor + 5, &catchCodeOffset), &catchRecordOffset);
                break;
            case EXCEPTION_ACTION_ACTIVE_CATCH:
                data = ReadPackedSigned(cursor + 1, &recordOffset);
                record = (CatchRecord *) ((u8 *) state->mUnk_18 + recordOffset);
                if (record->mDestructor != NULL) {
                    value = record->mObject;
                    if (state->mUnk_04 == value) {
                        state->mUnk_08 = (u32) record->mDestructor;
                    } else {
                        record->mDestructor((void *) value, dtorArg);
                    }
                }
                info->mUnk_08 = data;
                break;
            case EXCEPTION_ACTION_SPEC:
                if (target == cursor) {
                    return;
                }
                data = ReadPackedUnsigned(cursor + 1, &typeCount);
                data = ReadPackedUnsigned(data, &codeOffset);
                data = ReadPackedSigned(data, &specRecordOffset);
                info->mUnk_08 = data + typeCount * 4;
                break;
            case 16:
                inRegister = info->mUnk_08[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &objectPointer);
                data = ReadPackedSigned(data, &objectOffset);
                addends[1] = (u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 | (u32) data[3] << 24;
                data = ReadPackedSigned(data + 4, &addends[0]);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                object = inRegister != 0 ? state->mUnk_1c.mUnk_00[objectPointer]
                                         : *(s32 *) ((u8 *) state->mUnk_18 + objectPointer);
                destroy(object + objectOffset, addends[1] + addends[0]);
                info->mUnk_08 = cursor;
                break;
            case 17:
                inRegister = info->mUnk_08[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &firstAt);
                data = ReadPackedSigned(data, &firstOffset);
                secondInRegister = *data++ & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(data, &secondAt);
                data = ReadPackedSigned(data, &secondOffset);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                object = inRegister != 0 ? state->mUnk_1c.mUnk_00[firstAt] : *(s32 *) ((u8 *) state->mUnk_18 + firstAt);
                value = secondInRegister != 0 ? state->mUnk_1c.mUnk_00[secondAt]
                                              : *(s32 *) ((u8 *) state->mUnk_18 + secondAt);
                destroy(object + firstOffset, value + secondOffset);
                info->mUnk_08 = cursor;
                break;
            case 18:
                inRegister = info->mUnk_08[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &startAt);
                lengthInRegister = *data++ & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(data, &lengthAt);
                data = ReadPackedUnsigned(data, &stride);
                destroy = (void (*)(s32, s32))((u32) data[0] | (u32) data[1] << 8 | (u32) data[2] << 16 |
                                               (u32) data[3] << 24);
                cursor = data + 4;
                if (inRegister != 0) {
                    element = state->mUnk_1c.mUnk_00[startAt];
                } else {
                    element = *(s32 *) ((u8 *) state->mUnk_18 + startAt);
                }
                value = (lengthInRegister != 0 ? state->mUnk_1c.mUnk_00[lengthAt]
                                               : *(s32 *) ((u8 *) state->mUnk_18 + lengthAt));
                element = element + value;
                left = (u32) value / stride;
                if (left != 0) {
                    do {
                        element = element - stride;
                        destroy(element, dtorArg);
                        left--;
                    } while (left != 0);
                }
                info->mUnk_08 = cursor;
                break;
            case 19:
                info->mUnk_08 = ReadPackedSigned(cursor + 1, &skipped);
                break;
            default:
                CallTerminateHandler();
                break;
        }
        if ((action & EXCEPTION_ACTION_LAST) != 0) {
            info->mUnk_08 = (u8 *) zero;
        }
    }
}
