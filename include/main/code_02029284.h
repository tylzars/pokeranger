#pragma once

#include "types.h"
#include "main/code_020295fc.h"

struct CachedDataFileRef;
class ObjMgrBase;

typedef struct Unk020f1984B {
    union {
        /* 0x0 */ u8 mUnk_00;
        /* 0x0 */ u32 mUnk_00_w;
        struct {
            /* 0x0 */ u16 mUnk_00_0;
            /* 0x2 */ u16 mUnk_00_2;
        };
    };
    /* 0x4 */ u16 mUnk_04;
    /* 0x6 */ s16 mUnk_06;
} Unk020f1984B;

Unk020f1984B *TakeOamEntry(ObjMgrBase *mgr);
void func_020292a0(ObjMgrBase *mgr);
void func_02029328(ObjMgrBase *mgr);
void func_02029354(ObjMgrBase *mgr);
Unk020f1984B *func_020295e4(Obj *obj);

class ObjBase : public Obj {
public:
    ObjBase(u16 a, const void *b);
    virtual ~ObjBase();
    u8 *func_02029380(u8 *a);
    void func_02029390(const char *a);

    /* 4c */ CachedDataFileRef *mDataFile;
};
