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

void func_0208fc84(TouchObj *p);
void func_0208fc8c(TouchObj *p, u8 q);
void func_0208fc94(TouchObj *p, s32 q, s32 r, s32 s, signed char t, signed char u, signed char v, u8 w);

void func_0208fcd0(TouchObj *p, s32 q, s32 r, s32 s, signed char t, signed char u);
BOOL func_0208fd3c(TouchObj *p, s32 q, s32 r);
void func_0208fdb4(TouchObj *p, u8 q, s32 r, s32 s, s32 t, s32 u);

#include "types.h"

void func_0208fdcc(TouchObj *a, s32 b);
