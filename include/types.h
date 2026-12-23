#pragma once

typedef unsigned short u16;

// Fixed-width integer types.
typedef unsigned char u8;

typedef unsigned int u32;

typedef signed int s32;

// x, y and z as fixed-point numbers (12 fractional bits).
typedef struct Vec3 {
    /* 0 */ s32 x;
    /* 4 */ s32 y;
    /* 8 */ s32 z;
} Vec3;

typedef signed long long s64;

typedef signed short s16;

typedef volatile u16 vu16;

typedef volatile u32 vu32;

// x, y, z and wComponent as fixed-point numbers (12 fractional bits): a quaternion or a matrix row.
typedef struct Vec4 {
    /* 0 */ s32 x;
    /* 4 */ s32 y;
    /* 8 */ s32 z;
    /* c */ s32 wComponent;
} Vec4;

typedef unsigned long long u64;

typedef volatile u64 vu64;

typedef volatile u8 vu8;

// A flag: TRUE (1) or FALSE (0); an s32.
typedef s32 BOOL;
// a number held in an enum type
typedef enum EnumInt { ENUM_INT_ZERO } EnumInt;

#define NULL 0

#define TRUE 1

#define ABS(x) ((x) < 0 ? -(x) : (x))

#define FALSE 0
#define FIXED12_UNIT 0x1000
#define TO_FIXED12(x) ((x) << 12)
#define FROM_FIXED12(x) ((x) >> 12)
#define FIXED12_FRACTION_MASK 0xfff
#define FIXED12_RATIO(num, den) ((s32) ((((num) * 0x2000) + (den)) / ((den) * 2)))
#define MUL_FIXED12_ROUNDED(a, b) ((s32) (((s64) (a) * (b) + 0x800) >> 12))
#define MUL_FIXED12_NO_ROUND(a, b) ((s32) (((s64) (a) * (b)) >> 12))
#define MUL_FIXED24_NO_ROUND(a, b) ((s32) (((s64) (a) * (b)) >> 24))
#define SHIFT_LEFT_FROM_FIXED12(value, bits) (((s64) (value) << (bits)) >> 12)
#define MUL_FIXED12_ROUNDED_S64(a, b) ((s32) (((s64) (a) * (s64) (b) + 0x800) >> 12))
#define CROSS2_FIXED12_ROUNDED_LAST_S64(leftFirst, rightFirst, leftSecond, rightSecond)                                \
    ((s32) (((s64) (leftFirst) * (rightFirst) - (leftSecond) * (s64) (rightSecond) + 0x800) >> 12))
#define DOT2_FIXED12(leftFirst, rightFirst, leftSecond, rightSecond)                                                   \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond)) >> 12)
#define DOT3_FIXED12(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird)                            \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird)) >> 12)
#define DOT4_FIXED12(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird, leftFourth, rightFourth)   \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird) +       \
      (s64) (leftFourth) * (rightFourth)) >>                                                                           \
     12)
#define DOT2_FIXED12_ROUNDED(leftFirst, rightFirst, leftSecond, rightSecond)                                           \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + 0x800) >> 12)
#define DOT3_FIXED12_ROUNDED(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird)                    \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird) +       \
      0x800) >>                                                                                                        \
     12)
#define CROSS2_FIXED12(leftFirst, rightFirst, leftSecond, rightSecond)                                                 \
    (((s64) (leftFirst) * (rightFirst) - (s64) (leftSecond) * (rightSecond)) >> 12)
#define CROSS2_FIXED12_ROUNDED(leftFirst, rightFirst, leftSecond, rightSecond)                                         \
    (((s64) (leftFirst) * (rightFirst) - (s64) (leftSecond) * (rightSecond) + 0x800) >> 12)
#define ANGLE_EIGHTH_TURN 0x2000
#define ANGLE_QUARTER_TURN 0x4000
#define ANGLE_HALF_TURN 0x8000
#define ANGLE_MINUS_QUARTER_TURN 0xc000
#define ANGLE_FULL_TURN 0x10000
// angles in radians as fixed-point numbers (12 fractional bits)
#define RADIANS_EIGHTH_TURN 0xc91
#define RADIANS_QUARTER_TURN 0x1922
#define RADIANS_HALF_TURN 0x3244
#define RADIANS_FULL_TURN 0x6488
#define COLOR15_WHITE 0x7fff
#define COLOR15_MASK 0x7fff
#define DEG_TO_ANGLE(deg) ((u16) (((s64) (deg) * 0xb60b60b60bLL + 0x80000000000LL) >> 44))
#define DEG_TO_ANGLE_TRUNCATED(deg) ((u16) ((s32) (((s64) (deg) * 0xb60b60b60bLL + 0x80000000LL) >> 32) >> 12))
#define SQUARE_SUM2(a, b) ((s64) (a) * (a) + (s64) (b) * (b))
#define SQUARE_SUM3(a, b, c) ((s64) (a) * (a) + (s64) (b) * (b) + (s64) (c) * (c))
#define LENGTH_SQUARED(v) ((s64) (v).x * (v).x + (s64) (v).y * (v).y + (s64) (v).z * (v).z)
#define HORIZONTAL_LENGTH_SQUARED(v) ((s64) (v).x * (v).x + (s64) (v).z * (v).z)
#define LENGTH_SQUARED_Z_FIRST(v) ((s64) (v).z * (v).z + SQUARE_SUM2((v).x, (v).y))
#define PACK_LOW_HALFWORD_S16(value) ((u16) (s16) (value))
#define PACK_HIGH_HALFWORD_S16(value) ((u16) (s16) (value) << 16)
#define PACK_HALFWORDS_S16(low, high) ((u16) (s16) (low) | (u16) (s16) (high) << 16)
#define PACK_HALFWORDS(low, high) ((u16) (low) | (u16) (high) << 16)
#define BIT_IS_SET(v, n) (((v) & (1 << (n))) != 0)
#define BIT_SET(v, n) ((v) |= 1 << (n))
#define BIT_CLEAR(v, n) ((v) &= ~(1 << (n)))
#define OFFSET_PTR(T, base, offset) ((T *) ((u8 *) (base) + (offset)))

typedef signed char s8;
