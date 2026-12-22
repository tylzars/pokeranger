#include "main/code_020da798.h"

#pragma thumb off
#pragma optimize_for_size off

BOOL DoesCatchTypeMatch(const u8 *thrownName, const u8 *catchName, u32 *offsetOut) {
    const u8 *cursor;
    u8 charOne;
    u8 charTwo;
    u32 value;

    cursor = catchName;
    *offsetOut = 0;
    if (catchName == NULL) {
        return TRUE;
    }
    if (*cursor == 'P') {
        cursor++;
        if (*cursor == 'V') {
            cursor++;
        }
        if (*cursor == 'K') {
            cursor++;
        }
        if (*cursor == 'v') {
            if (*thrownName == 'P' || *thrownName == '*') {
                return TRUE;
            }
        }
        cursor = catchName;
    }
    if (*(u8 *) thrownName == '!' || *(u8 *) thrownName == '*') {
        charTwo = *thrownName;
        charOne = *cursor;
        cursor++;
        thrownName++;
        if (charTwo != charOne) {
            return FALSE;
        }
    L840:
        do {
            charTwo = *thrownName;
            charOne = *cursor++;
            if (charTwo != charOne) {
                goto L898;
            }
            thrownName++;
        } while (charTwo != '!');
        value = 0;
        while (*thrownName != '!') {
            value = value * 10 + *thrownName++ - '0';
        }
        *offsetOut = value;
        return TRUE;
    L898:
        while (*thrownName++ != '!') {
        }
        while (*thrownName++ != '!') {
        }
        if (*thrownName == 0) {
            return FALSE;
        }
        cursor = catchName + 1;
        goto L840;
    }
    while (((charOne = *thrownName) == 'P' || charOne == 'R') && charOne == *cursor) {
        cursor++;
        thrownName++;
        if (*cursor == 'K') {
            cursor++;
            if (*thrownName == 'K') {
                thrownName++;
            }
        }
        charOne = *thrownName;
        if (charOne == 'K') {
            return FALSE;
        }
        if (*cursor == 'V') {
            if (charOne == 'V') {
                thrownName++;
            }
            cursor++;
        }
        if (*thrownName == 'V') {
            return FALSE;
        }
    }
    if (charOne == *cursor) {
        for (;;) {
            if (charOne == 0) {
                return TRUE;
            }
            charOne = *++thrownName;
            if (charOne != *++cursor) {
                break;
            }
        }
    }
    return FALSE;
}
