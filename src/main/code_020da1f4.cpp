#include "main/code_020da1f4.h"
#include "main/code_020d9060.h"
#include "main/code_020d91e8.h"
#include "main/code_020da5a4.h"
#include "main/code_020da9a4.h"
#include "main/code_020d9978.h"

#pragma thumb off
#pragma optimize_for_size off

static inline u8 GetActionCode(u8 *cursor) {
    return *cursor & EXCEPTION_ACTION_CODE_MASK;
}

// Moves to the next cleanup action of an unwinding exception, going up a frame when needed.
u8 AdvanceUnwindAction(Unk020da588E *walk) {
    Unk020da588D *state;
    u8 code;
    u8 *cursor;
    ActionOperands operands;
    Unk020da588B *info;

    state = &walk->mUnk_18;
    for (;;) {
        cursor = walk->mUnk_00.mUnk_08;
        if (cursor == NULL || (*cursor & EXCEPTION_ACTION_LAST) != 0) {
            LookupUnwindInfo(UnwindFrame(state, &walk->mUnk_00), &walk->mUnk_00);
            if (walk->mUnk_00.mUnk_04 == NULL) {
                CallTerminateHandler();
            }
            ReadFrameHeader(state, &walk->mUnk_00);
            if (walk->mUnk_00.mUnk_08 == NULL) {
                continue;
            }
            break;
        }
        // Skip over the current action's packed operands, whose layout depends on its kind.
        switch (((ActionByte *) cursor)->mCodeFlags & EXCEPTION_ACTION_CODE_MASK) {
            case EXCEPTION_ACTION_DESTROY_LOCAL:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_00);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_LOCAL_IF:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_04);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_08);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_POINTEE:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_0c);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_ARRAY:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_10);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_14);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_18);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_FLAG_ZERO:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_1c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_20);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_PART:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_24);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_28);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_PART_IF:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_2c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_30);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_34);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_DESTROY_PART_ARRAY:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_38);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_3c);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_40);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_44);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_CALL_ON_POINTER:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_48);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_CALL_ON_POINTER_IF:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_4c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_50);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case EXCEPTION_ACTION_CATCH_BLOCK:
                cursor = ReadPackedUnsigned(cursor + 5, &operands.mUnk_54);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_58);
                walk->mUnk_00.mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_ACTIVE_CATCH:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_5c);
                walk->mUnk_00.mUnk_08 = cursor;
                break;
            case EXCEPTION_ACTION_SPEC:
                cursor = ReadPackedUnsigned(cursor + 1, &operands.mTypeCount);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_64);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_68);
                walk->mUnk_00.mUnk_08 = cursor + operands.mTypeCount * 4;
                break;
            case 16:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_6c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_70);
                operands.mUnk_78 = cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);
                cursor = ReadPackedSigned(cursor + 4, &operands.mUnk_74);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case 17:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_7c);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_84);
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_80);
                cursor = ReadPackedSigned(cursor, &operands.mUnk_88);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case 18:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_8c);
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_90);
                cursor = ReadPackedUnsigned(cursor, &operands.mUnk_94);
                walk->mUnk_00.mUnk_08 = cursor + 4;
                break;
            case 19:
                cursor = ReadPackedSigned(cursor + 1, &operands.mUnk_98);
                walk->mUnk_00.mUnk_08 = cursor;
                break;
            default:
                CallTerminateHandler();
                break;
        }
        break;
    }
    // Branch actions only jump elsewhere in the table.
    info = &walk->mUnk_00;
    while ((code = GetActionCode(info->mUnk_08)) == EXCEPTION_ACTION_BRANCH) {
        ReadPackedSigned(info->mUnk_08 + 1, &operands.mBranchOffset);
        info->mUnk_08 += operands.mBranchOffset;
    }
    return code;
}
