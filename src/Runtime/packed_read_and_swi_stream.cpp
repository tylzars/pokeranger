#include "Runtime/packed_read_and_swi_stream.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

u8 *ReadPackedSigned(u8 *data, s32 *out) {
    s32 first;
    u32 third;
    u32 second;
    u32 fourth;

    first = (s8) data[0];
    if ((first & 1) == 0) {
        *out = first >> 1;
        return data + 1;
    }
    second = data[1];
    if ((first & 2) == 0) {
        *out = (first >> 2) << 8 | second;
        return data + 2;
    }
    third = data[2];
    if ((first & 4) == 0) {
        *out = (first >> 3) << 16 | second << 8 | third;
        return data + 3;
    }
    fourth = data[3];
    *out = (first >> 3) << 24 | second << 16 | third << 8 | fourth;
    return data + 4;
}

u8 *ReadPackedUnsigned(u8 *data, u32 *out) {
    u32 first;
    u32 third;
    u32 second;
    u32 fourth;

    first = data[0];
    if ((first & 1) == 0) {
        *out = first >> 1;
        return data + 1;
    }
    second = data[1];
    if ((first & 2) == 0) {
        *out = (first >> 2) << 8 | second;
        return data + 2;
    }
    third = data[2];
    if ((first & 4) == 0) {
        *out = (first >> 3) << 16 | second << 8 | third;
        return data + 3;
    }
    fourth = data[3];
    *out = (first >> 3) << 24 | second << 16 | third << 8 | fourth;
    return data + 4;
}

s32 ReadSwiLine(s32 stream, u8 *buffer, u32 *count) {
    u32 i;
    u32 limit;
    u8 letter;

    limit = *count;
    for (i = 0; i < limit; i++) {
        buffer[i] = SwiReadByte();
        letter = buffer[i];
        if (letter == '\r' || letter == '\n') {
            *count = i + 1;
            break;
        }
    }
    return 0;
}

s32 WriteSwiBytes(s32 stream, u8 *buffer, u32 *count) {
    u32 i;
    u32 limit;

    limit = *count;
    for (i = 0; i < limit; i++) {
        SwiWriteByte(buffer + i);
    }
    return 0;
}

s32 CloseSwiStream() {
    return 0;
}
