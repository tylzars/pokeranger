#pragma once

#include "types.h"

// Repeated prototypes of one function that nothing defines or calls. The number in the names of the two classes local to
// CharacterMgr's constructor counts the declarations before them, one per named parameter, so the total below changes with
// every declaration added before that constructor or removed from there.
#define DECLARE_10                                                                                                     \
    void CountedDeclaration(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
#define DECLARE_100                                                                                                    \
    DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10
#define DECLARE_1000                                                                                                   \
    DECLARE_100 DECLARE_100 DECLARE_100 DECLARE_100 DECLARE_100 DECLARE_100 DECLARE_100 DECLARE_100 DECLARE_100        \
        DECLARE_100
#define DECLARE_10000                                                                                                  \
    DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000            \
        DECLARE_1000 DECLARE_1000

// 27389 = 2 * 10000 + 7 * 1000 + 3 * 100 + 8 * 10 + 9
DECLARE_10000 DECLARE_10000
DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000 DECLARE_1000
DECLARE_100 DECLARE_100 DECLARE_100
DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10 DECLARE_10
void CountedDeclaration(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
