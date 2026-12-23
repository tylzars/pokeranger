#include "Runtime/unwind_action_step.h"
#include "Runtime/unwind_frame_tables.h"
#include "Runtime/packed_read_and_swi_stream.h"
#include "Runtime/unwind_info_lookup.h"
#include "Runtime/array_runtime.h"
#include "Runtime/unwind_actions.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

static inline u8 GetActionCode(u8 *cursor) {
    return *cursor & EXCEPTION_ACTION_CODE_MASK;
}

// Moves to the next cleanup action of an unwinding exception, going up a frame when needed.
u8 AdvanceUnwindAction(UnwindWalk *walk) {
    ThrowState *state;
    u8 code;
    u8 *cursor;
    ActionOperands operands;
    UnwindInfo *info;

    state = &walk->mState;
    for (;;) {
        cursor = walk->mInfo.mAction;
        if (cursor == NULL || (*cursor & EXCEPTION_ACTION_LAST) != 0) {
            LookupUnwindInfo(UnwindFrame(state, &walk->mInfo), &walk->mInfo);
            if (walk->mInfo.mFrameHeader == NULL) {
                CallTerminateHandler();
            }
            ReadFrameHeader(state, &walk->mInfo);
            if (walk->mInfo.mAction == NULL) {
                continue;
            }
            break;
        }
        // Skip over the current action's packed operands, whose layout depends on its kind.
        switch (((ActionByte *) cursor)->mCodeFlags & EXCEPTION_ACTION_CODE_MASK) {
            case EXCEPTION_ACTION_DESTROY_LOCAL:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_00);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_LOCAL_IF:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_04);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_08);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_POINTEE:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_0c);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_ARRAY:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_10);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_14);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_18);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_FLAG_ZERO:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_1c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_20);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_PART:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_24);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_28);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_PART_IF:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_2c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_30);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_34);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_PART_ARRAY:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_38);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_3c);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_40);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_44);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_CALL_ON_POINTER:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_48);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_CALL_ON_POINTER_IF:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_4c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_50);
                walk->mInfo.mAction = cursor + 4;
                break;
            case EXCEPTION_ACTION_CATCH_BLOCK:
                cursor = ReadPackedUnsigned(cursor + 5, &operands.mUnk_54);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_58);
                walk->mInfo.mAction = cursor;
                break;
            case EXCEPTION_ACTION_ACTIVE_CATCH:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_5c);
                walk->mInfo.mAction = cursor;
                break;
            case EXCEPTION_ACTION_SPEC:
                cursor = ReadPackedUnsigned(cursor + 1, &operands.mTypeCount);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_64);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_68);
                walk->mInfo.mAction = cursor + operands.mTypeCount * 4;
                break;
            case 16:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_6c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_70);
                operands.mUnk_78 = cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);
                cursor = ReadPackedSigned(cursor + 4, &operands.mUnk_74);
                walk->mInfo.mAction = cursor + 4;
                break;
            case 17:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_7c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_84);
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_80);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_88);
                walk->mInfo.mAction = cursor + 4;
                break;
            case 18:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_8c);
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_90);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_94);
                walk->mInfo.mAction = cursor + 4;
                break;
            case 19:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_98);
                walk->mInfo.mAction = cursor;
                break;
            default:
                CallTerminateHandler();
                break;
        }
        break;
    }
    // Branch actions only jump elsewhere in the table.
    info = &walk->mInfo;
    while ((code = GetActionCode(info->mAction)) == EXCEPTION_ACTION_BRANCH) {
        ReadPackedSigned(info->mAction + 1, &operands.mBranchOffset);
        info->mAction += operands.mBranchOffset;
    }
    return code;
}
