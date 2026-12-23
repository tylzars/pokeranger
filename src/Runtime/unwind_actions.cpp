#include "Runtime/unwind_actions.h"
#include "Runtime/unwind_frame_tables.h"
#include "Runtime/packed_read_and_swi_stream.h"
#include "Runtime/unwind_info_lookup.h"
#include "Runtime/array_runtime.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

// Runs the cleanup actions of each frame up to the given action
void RunUnwindActions(ThrowState *state, UnwindInfo *info, u8 *target) {
#pragma exception_terminate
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
        cursor = info->mAction;
        if (cursor == NULL) {
            LookupUnwindInfo(UnwindFrame(state, info), info);
            if (info->mFrameHeader == NULL) {
                CallTerminateHandler();
            }
            ReadFrameHeader(state, info);
            cursor = info->mAction;
            if (cursor == NULL) {
                continue;
            }
        }
        action = *cursor;
        switch (action & EXCEPTION_ACTION_CODE_MASK) {
            case EXCEPTION_ACTION_BRANCH:
                ReadPackedSigned(cursor + 1, &branch);
                info->mAction = info->mAction + branch;
                break;
            case EXCEPTION_ACTION_DESTROY_LOCAL:
                data = ReadPackedSigned(cursor + 1, &localOffset);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                destroy((s32) state->mFramePointer + localOffset, dtorArg);
                info->mAction = data + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_LOCAL_IF:
                inRegister = info->mAction[0] & EXCEPTION_CONDITION_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &condition);
                data = ReadPackedSigned(data, &condObjectOffset);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                if ((inRegister != 0 ? (u8) state->mFrame.mRegisters[condition] : state->mFramePointer[condition]) !=
                    0) {
                    destroy((s32) state->mFramePointer + condObjectOffset, dtorArg);
                }
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_POINTEE:
                inRegister = info->mAction[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &pointerAt);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                destroy(inRegister != 0 ? state->mFrame.mRegisters[pointerAt]
                                        : *(s32 *) (state->mFramePointer + pointerAt),
                        dtorArg);
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_ARRAY:
                data = ReadPackedSigned(cursor + 1, &arrayOffset);
                data = ReadPackedUnsigned(data, &arrayCount);
                data = ReadPackedUnsigned(data, &arrayStride);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                object = (s32) state->mFramePointer + arrayOffset;
                count = arrayCount;
                object += count * arrayStride;
                if (count != 0) {
                    do {
                        object = object - arrayStride;
                        destroy(object, dtorArg);
                        count--;
                    } while (count != 0);
                }
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_FLAG_ZERO:
                inRegister = info->mAction[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &flagZeroPointer);
                data = ReadPackedSigned(data, &flagZeroOffset);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                object = inRegister != 0 ? state->mFrame.mRegisters[flagZeroPointer]
                                         : *(s32 *) (state->mFramePointer + flagZeroPointer);
                destroy(object + flagZeroOffset, zero);
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_PART:
                inRegister = info->mAction[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &partPointer);
                data = ReadPackedSigned(data, &partOffset);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                object = inRegister != 0 ? state->mFrame.mRegisters[partPointer]
                                         : *(s32 *) (state->mFramePointer + partPointer);
                destroy(object + partOffset, dtorArg);
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_PART_IF:
                objectInRegister = action & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &partCondition);
                data = ReadPackedSigned(data, &partIfPointer);
                data = ReadPackedSigned(data, &partIfOffset);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                if (((action & EXCEPTION_CONDITION_IN_REGISTER) != 0
                         ? (s16) state->mFrame.mRegisters[partCondition]
                         : *(s16 *) (state->mFramePointer + partCondition)) != 0) {
                    object = objectInRegister != 0 ? state->mFrame.mRegisters[partIfPointer]
                                                   : *(s32 *) (state->mFramePointer + partIfPointer);
                    destroy(object + partIfOffset, dtorArg);
                }
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_DESTROY_PART_ARRAY:
                inRegister = info->mAction[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &arrayOwner);
                data = ReadPackedSigned(data, &arrayMember);
                data = ReadPackedUnsigned(data, &memberCount);
                data = ReadPackedUnsigned(data, &memberStride);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                if (inRegister != 0) {
                    object = state->mFrame.mRegisters[arrayOwner];
                    object += arrayMember;
                } else {
                    object = *(s32 *) (state->mFramePointer + arrayOwner);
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
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_CALL_ON_POINTER:
                inRegister = info->mAction[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &argPointer);
                callee = (void (*)(s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                callee((inRegister != 0 ? state->mFrame.mRegisters[argPointer]
                                        : *(s32 *) (state->mFramePointer + argPointer)));
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_CALL_ON_POINTER_IF:
                argInRegister = action & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &callCondition);
                data = ReadPackedSigned(data, &argIfPointer);
                callee = (void (*)(s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                if (((action & EXCEPTION_CONDITION_IN_REGISTER) != 0 ? (u8) state->mFrame.mRegisters[callCondition]
                                                                     : state->mFramePointer[callCondition]) != 0) {
                    callee((argInRegister != 0 ? state->mFrame.mRegisters[argIfPointer]
                                               : *(s32 *) (state->mFramePointer + argIfPointer)));
                }
                info->mAction = cursor;
                break;
            case EXCEPTION_ACTION_CATCH_BLOCK:
                if (target == cursor) {
                    return;
                }
                info->mAction = ReadPackedSigned(ReadPackedUnsigned(cursor + 5, &catchCodeOffset), &catchRecordOffset);
                break;
            case EXCEPTION_ACTION_ACTIVE_CATCH:
                data = ReadPackedSigned(cursor + 1, &recordOffset);
                record = (CatchRecord *) (state->mFramePointer + recordOffset);
                if (record->mDestructor != NULL) {
                    u8 *thrown = record->mObject;
                    if (state->mObject == thrown) {
                        state->mDestructor = record->mDestructor;
                    } else {
                        record->mDestructor(thrown, dtorArg);
                    }
                }
                info->mAction = data;
                break;
            case EXCEPTION_ACTION_SPEC:
                if (target == cursor) {
                    return;
                }
                data = ReadPackedUnsigned(cursor + 1, &typeCount);
                data = ReadPackedUnsigned(data, &codeOffset);
                data = ReadPackedSigned(data, &specRecordOffset);
                info->mAction = data + typeCount * 4;
                break;
            case 16:
                inRegister = info->mAction[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &objectPointer);
                data = ReadPackedSigned(data, &objectOffset);
                addends[1] = data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24;
                data = ReadPackedSigned(data + 4, &addends[0]);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                object = inRegister != 0 ? state->mFrame.mRegisters[objectPointer]
                                         : *(s32 *) (state->mFramePointer + objectPointer);
                destroy(object + objectOffset, addends[1] + addends[0]);
                info->mAction = cursor;
                break;
            case 17:
                inRegister = info->mAction[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &firstAt);
                data = ReadPackedSigned(data, &firstOffset);
                secondInRegister = *data++ & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(data, &secondAt);
                data = ReadPackedSigned(data, &secondOffset);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                object =
                    inRegister != 0 ? state->mFrame.mRegisters[firstAt] : *(s32 *) (state->mFramePointer + firstAt);
                value = secondInRegister != 0 ? state->mFrame.mRegisters[secondAt]
                                              : *(s32 *) (state->mFramePointer + secondAt);
                destroy(object + firstOffset, value + secondOffset);
                info->mAction = cursor;
                break;
            case 18:
                inRegister = info->mAction[0] & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(cursor + 1, &startAt);
                lengthInRegister = *data++ & EXCEPTION_VALUE_IN_REGISTER;
                data = ReadPackedSigned(data, &lengthAt);
                data = ReadPackedUnsigned(data, &stride);
                destroy = (void (*)(s32, s32))(data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24);
                cursor = data + 4;
                if (inRegister != 0) {
                    element = state->mFrame.mRegisters[startAt];
                } else {
                    element = *(s32 *) (state->mFramePointer + startAt);
                }
                value = (lengthInRegister != 0 ? state->mFrame.mRegisters[lengthAt]
                                               : *(s32 *) (state->mFramePointer + lengthAt));
                element = element + value;
                left = value / stride;
                if (left != 0) {
                    do {
                        element = element - stride;
                        destroy(element, dtorArg);
                        left--;
                    } while (left != 0);
                }
                info->mAction = cursor;
                break;
            case 19:
                info->mAction = ReadPackedSigned(cursor + 1, &skipped);
                break;
            default:
                CallTerminateHandler();
                break;
        }
        if ((action & EXCEPTION_ACTION_LAST) != 0) {
            info->mAction = NULL;
        }
    }
}
