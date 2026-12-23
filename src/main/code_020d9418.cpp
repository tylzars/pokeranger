#include "main/code_020d9418.h"
#include "main/code_020d91e8.h"

#pragma thumb off
#pragma optimize_for_size off

// Finds the catch block being handled and makes its exception current again, for a rethrow.
CatchRecord *FindActiveCatch(Unk020da588D *state, Unk020da588B *info) {
    Unk020da588E walk;
    s32 offset;
    CatchRecord *record;
    u8 code;

    walk.mUnk_00 = *info;
    walk.mUnk_18 = *state;
    code = GetCurrentCode(&walk);
    while (1) {
        switch (code) {
            case EXCEPTION_ACTION_ACTIVE_CATCH:
                goto done;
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
                break;
            case EXCEPTION_ACTION_BRANCH:
            case 14:
            default:
                CallTerminateHandler();
                goto done;
        }
        code = AdvanceUnwindAction(&walk);
    }
done:
    ReadPackedSigned(walk.mUnk_00.mUnk_08 + 1, &offset);
    record = (CatchRecord *) (walk.mUnk_18.mUnk_18 + offset);
    state->mUnk_00 = record->mTypeName;
    state->mUnk_04 = record->mObject;
    state->mUnk_08 = 0;
    state->mUnk_0c = record;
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

void EnterUnexpectedBlock(Unk020da588D *state, Unk020da588B *info, ExceptionSpec *spec, u8 *action) {
    CatchRecord *record;

    RunUnwindActions(state, info, action);
    record = (CatchRecord *) (state->mUnk_18 + spec->mRecordOffset);
    record->mObject = state->mUnk_04;
    record->mTypeName = state->mUnk_00;
    record->mDestructor = state->mUnk_08;
    record->mUnk_14 = action;
    RestoreSavedRegistersAndJump(state, info, info->mUnk_00 + spec->mCodeOffset);
}

// Walks the unwind actions until a catch clause takes the thrown type.
u8 *FindMatchingCatch(Unk020da588D *state, Unk020da588B *info, u32 *baseOffset) {
    u8 *cursor;
    Unk020da588 catchBlock;
    ExceptionSpec spec;
    Unk020da588E walk;
    u8 code;

    walk.mUnk_00 = *info;
    walk.mUnk_18 = *state;
    code = GetCurrentCode(&walk);
    while (1) {
        switch (code) {
            case EXCEPTION_ACTION_CATCH_BLOCK:
                cursor = walk.mUnk_00.mUnk_08;
                catchBlock.mUnk_00 = cursor[1] | cursor[2] << 8 | cursor[3] << 16 | cursor[4] << 24;
                ReadPackedSigned(ReadPackedUnsigned(cursor + 5, &catchBlock.mUnk_04), (s32 *) &catchBlock.mUnk_08);
                if (DoesCatchTypeMatch(state->mUnk_00, (const u8 *) catchBlock.mUnk_00, baseOffset) == FALSE) {
                    break;
                }
                goto done;
            case EXCEPTION_ACTION_SPEC:
                spec.mTypes =
                    ReadPackedSigned(ReadPackedUnsigned(ReadPackedUnsigned(walk.mUnk_00.mUnk_08 + 1, &spec.mTypeCount),
                                                        &spec.mCodeOffset),
                                     &spec.mRecordOffset);
                // A throw the specification does not allow goes to the unexpected handler instead.
                if (IsTypeListed(state->mUnk_00, &spec) == FALSE) {
                    EnterUnexpectedBlock(state, info, &spec, walk.mUnk_00.mUnk_08);
                }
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
            case EXCEPTION_ACTION_ACTIVE_CATCH:
            case 16:
            case 17:
            case 18:
            case 19:
                break;
            case EXCEPTION_ACTION_BRANCH:
            case 14:
            default:
                CallTerminateHandler();
                goto done;
        }
        code = AdvanceUnwindAction(&walk);
    }
done:
    return walk.mUnk_00.mUnk_08;
}

void StoreCaughtException(Unk020da588D *state, s32 recordOffset, u32 baseOffset) {
    u8 *frame;
    CatchRecord *record;

    frame = state->mUnk_18;
    record = (CatchRecord *) (frame + recordOffset);
    record->mObject = state->mUnk_04;
    record->mTypeName = state->mUnk_00;
    record->mDestructor = state->mUnk_08;
    if (*state->mUnk_00 != '*') {
        record->mUnk_0c = state->mUnk_04 + baseOffset;
        return;
    }
    record->mUnk_0c = (u32) &record->mUnk_10;
    record->mUnk_10 = *(u32 *) state->mUnk_04 + baseOffset;
}

// Finds the catch for a throw, unwinds to it and jumps to its code
void DispatchThrow(Unk020da588D *state) {
    Unk020da588B info;
    Unk020da588 catchBlock;
    u32 baseOffset;
    u8 *action;

    LookupUnwindInfo(state->mUnk_10, &info);
    if (info.mUnk_04 == NULL) {
        CallTerminateHandler();
    }
    ReadFrameHeader(state, &info);
    if (state->mUnk_00 != 0) {
        state->mUnk_0c = 0;
    } else {
        state->mUnk_0c = FindActiveCatch(state, &info);
    }
    action = FindMatchingCatch(state, &info, &baseOffset);
    catchBlock.mUnk_00 = action[1] | action[2] << 8 | action[3] << 16 | action[4] << 24;
    ReadPackedSigned(ReadPackedUnsigned(action + 5, &catchBlock.mUnk_04), (s32 *) &catchBlock.mUnk_08);
    RunUnwindActions(state, &info, action);
    StoreCaughtException(state, catchBlock.mUnk_08, baseOffset);
    RestoreSavedRegistersAndJump(state, &info, info.mUnk_00 + catchBlock.mUnk_04);
}
