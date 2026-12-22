#pragma once

#include "main/code_020295fc.h"
#include "main/code_020b20e8.h"

class TouchObj : public Obj {
public:
    TouchObj(u16 a);
    TouchObj(TouchObj &a);
    TouchObj(u8 a, s32 b, s32 c, s32 d, s32 e, u32 g);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    virtual ~TouchObj() {}
    virtual void vfunc_10();
    virtual void vfunc_08();

    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
    /* 5c */ s16 mUnk_5c;
    /* 5e */ s16 mUnk_5e;
    /* 60 */ signed char mUnk_60;
    /* 61 */ signed char mUnk_61;
    /* 62 */ signed char mUnk_62;
    /* 63 */ signed char mUnk_63;
    /* 64 */ signed char mUnk_64;
    /* 65 */ signed char mUnk_65;
    /* 66 */ signed char mUnk_66;
    /* 67 */ signed char mUnk_67;
    /* 68 */ u8 mUnk_68;
    /* 69 */ u8 mUnk_69;
    /* 6a */ u8 mUnk_6a;
    /* 6b */ u8 pad_6b;
};

void func_0208fc40(TouchObj *p);
