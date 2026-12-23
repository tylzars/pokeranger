#include "Runtime/exception_dispatch.h"
#include "Runtime/packed_read_and_swi_stream.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

// Finds the catch block being handled and makes its exception current again, for a rethrow.
CatchRecord *FindActiveCatch(ThrowState *state, UnwindInfo *info) {
    UnwindWalk walk;
    s32 offset;
    CatchRecord *record;
    u8 code;

    walk.mInfo = *info;
    walk.mState = *state;
    for (code = GetCurrentCode(&walk);; code = AdvanceUnwindAction(&walk)) {
        switch (code) {
            case EXCEPTION_ACTION_ACTIVE_CATCH:
                break;
            case 0:
            case EXCEPTION_ACTION_DESTROY_LOCAL:
            case EXCEPTION_ACTION_DESTROY_LOCAL_IF:
            case EXCEPTION_ACTION_DESTROY_POINTEE:
            case EXCEPTION_ACTION_DESTROY_ARRAY:
            case EXCEPTION_ACTION_DESTROY_FLAG_ZERO:
            case EXCEPTION_ACTION_DESTROY_PART:
            case EXCEPTION_ACTION_DESTROY_PART_IF:
            case EXCEPTION_ACTION_DESTROY_PART_ARRAY:
            case EXCEPTION_ACTION_CALL_ON_POINTER:
            case EXCEPTION_ACTION_CALL_ON_POINTER_IF:
            case EXCEPTION_ACTION_CATCH_BLOCK:
            case EXCEPTION_ACTION_SPEC:
            case 16:
            case 17:
            case 18:
                continue;
            case EXCEPTION_ACTION_BRANCH:
            case 14:
            default:
                CallTerminateHandler();
                break;
        }
        break;
    }
    ReadPackedSigned(walk.mInfo.mAction + 1, &offset);
    record = (CatchRecord *) (walk.mState.mFramePointer + offset);
    state->mTypeName = record->mTypeName;
    state->mObject = record->mObject;
    state->mDestructor = 0;
    state->mCatchRecord = record;
    return record;
}

BOOL IsTypeListed(const u8 *typeName, ExceptionSpec *spec) {
    ListedType entry;
    u8 *cursor;
    u32 i;

    cursor = spec->mTypes;
    for (i = 0; i < spec->mTypeCount; i++) {
        entry.mName = cursor[0] | cursor[1] << 8 | cursor[2] << 16 | cursor[3] << 24;
        if (DoesCatchTypeMatch(typeName, (const u8 *) entry.mName, &entry.mBaseOffset) != FALSE) {
            return TRUE;
        }
        cursor += 4;
    }
    return FALSE;
}

void EnterUnexpectedBlock(ThrowState *state, UnwindInfo *info, ExceptionSpec *spec, u8 *action) {
#pragma exception_terminate
    CatchRecord *record;

    RunUnwindActions(state, info, action);
    record = (CatchRecord *) (state->mFramePointer + spec->mRecordOffset);
    record->mObject = state->mObject;
    record->mTypeName = state->mTypeName;
    record->mDestructor = state->mDestructor;
    record->mAction = action;
    RestoreSavedRegistersAndJump(state, info, info->mFunction + spec->mCodeOffset);
}

// Walks the unwind actions until a catch clause takes the thrown type.
u8 *FindMatchingCatch(ThrowState *state, UnwindInfo *info, u32 *baseOffset) {
    u8 *cursor;
    CatchBlock catchBlock;
    ExceptionSpec spec;
    UnwindWalk walk;
    u8 code;

    walk.mInfo = *info;
    walk.mState = *state;
    for (code = GetCurrentCode(&walk);; code = AdvanceUnwindAction(&walk)) {
        switch (code) {
            case EXCEPTION_ACTION_CATCH_BLOCK:
                cursor = walk.mInfo.mAction;
                catchBlock.mTypeName = cursor[1] | cursor[2] << 8 | cursor[3] << 16 | cursor[4] << 24;
                ReadPackedSigned(ReadPackedUnsigned(cursor + 5, &catchBlock.mCodeOffset), &catchBlock.mRecordOffset);
                if (DoesCatchTypeMatch(state->mTypeName, (const u8 *) catchBlock.mTypeName, baseOffset) == FALSE) {
                    continue;
                }
                break;
            case EXCEPTION_ACTION_SPEC:
                spec.mTypes = ReadPackedSigned(
                    ReadPackedUnsigned(ReadPackedUnsigned(walk.mInfo.mAction + 1, &spec.mTypeCount), &spec.mCodeOffset),
                    &spec.mRecordOffset);
                // A throw the specification does not allow goes to the unexpected handler instead.
                if (IsTypeListed(state->mTypeName, &spec) == FALSE) {
                    EnterUnexpectedBlock(state, info, &spec, walk.mInfo.mAction);
                }
                continue;
            case 0:
            case EXCEPTION_ACTION_DESTROY_LOCAL:
            case EXCEPTION_ACTION_DESTROY_LOCAL_IF:
            case EXCEPTION_ACTION_DESTROY_POINTEE:
            case EXCEPTION_ACTION_DESTROY_ARRAY:
            case EXCEPTION_ACTION_DESTROY_FLAG_ZERO:
            case EXCEPTION_ACTION_DESTROY_PART:
            case EXCEPTION_ACTION_DESTROY_PART_IF:
            case EXCEPTION_ACTION_DESTROY_PART_ARRAY:
            case EXCEPTION_ACTION_CALL_ON_POINTER:
            case EXCEPTION_ACTION_CALL_ON_POINTER_IF:
            case EXCEPTION_ACTION_ACTIVE_CATCH:
            case 16:
            case 17:
            case 18:
            case 19:
                continue;
            case EXCEPTION_ACTION_BRANCH:
            case 14:
            default:
                CallTerminateHandler();
                break;
        }
        break;
    }
    return walk.mInfo.mAction;
}

void StoreCaughtException(ThrowState *state, s32 recordOffset, u32 baseOffset) {
    u8 *frame;
    CatchRecord *record;

    frame = state->mFramePointer;
    record = (CatchRecord *) (frame + recordOffset);
    record->mObject = state->mObject;
    record->mTypeName = state->mTypeName;
    record->mDestructor = state->mDestructor;
    if (*state->mTypeName != '*') {
        record->mObjectPointer = state->mObject + baseOffset;
        return;
    }
    record->mObjectPointer = &record->mAdjustedPointer;
    record->mAdjustedPointer = *(u8 **) state->mObject + baseOffset;
}

// Finds the catch for a throw, unwinds to it and jumps to its code
void DispatchThrow(ThrowState *state) {
    UnwindInfo info;
    CatchBlock catchBlock;
    u32 baseOffset;
    u8 *action;

    LookupUnwindInfo(state->mReturnAddress, &info);
    if (info.mFrameHeader == NULL) {
        CallTerminateHandler();
    }
    ReadFrameHeader(state, &info);
    if (state->mTypeName != 0) {
        state->mCatchRecord = 0;
    } else {
        state->mCatchRecord = FindActiveCatch(state, &info);
    }
    action = FindMatchingCatch(state, &info, &baseOffset);
    catchBlock.mTypeName = action[1] | action[2] << 8 | action[3] << 16 | action[4] << 24;
    ReadPackedSigned(ReadPackedUnsigned(action + 5, &catchBlock.mCodeOffset), &catchBlock.mRecordOffset);
    RunUnwindActions(state, &info, action);
    StoreCaughtException(state, catchBlock.mRecordOffset, baseOffset);
    RestoreSavedRegistersAndJump(state, &info, info.mFunction + catchBlock.mCodeOffset);
}
