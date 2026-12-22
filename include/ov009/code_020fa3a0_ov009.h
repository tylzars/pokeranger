#pragma once

#include "types.h"
#include "registers.h"
#include "main/code_02098a3c.h"
#include "main/code_0206fd84.h"
#include "main/code_0209abc0.h"
#include "main/code_02006e80.h"
#include "main/code_02003260.h"
#include "main/code_02097f4c.h"
#include "main/code_0201f150.h"

class State;

class ModeSaveCompleteInit : public Mode {
public:
    ModeSaveCompleteInit();
    virtual ~ModeSaveCompleteInit();
};

class ModeSaveComplete : public ModeSaveCompleteInit {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    ModeSaveComplete();
    virtual ~ModeSaveComplete();
    virtual FactoryBase *func_v118();
    virtual void func_v119();

    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 pad_40[0x4];
    /* 44 */ Unk020f4fd0 mUnk_44;
    /* 48 */ UnkStruct_02097f74 mUnk_48;
    /* 78 */ Unk020f4754 mUnk_78;
    union {
        /* e4 */ s32 mUnk_e4;
        /* e4 */ State *mUnk_e4B;
    };
};

struct Unk020fa3a0E {
    MessageWindow *mUnk_00;
};

struct Unk020fa3a0 {
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    Unk020fa3a0() {}
    Unk020fa3a0(s32 a);
    void func_reset(Unk020fa3a0E a) {
        MessageWindow *b = a.mUnk_00;
        MessageWindow *o = mUnk_00;
        if (o != a.mUnk_00) {
            if (o != 0) {
                o->~MessageWindow();
                ::operator delete(o);
            }
            mUnk_00 = b;
        }
    }
    ~Unk020fa3a0() {
        func_02098ab4((Unk02098a8c *) data_020f4754, (Unk02098a8cB *) mUnk_00);
        MessageWindow *p = mUnk_00;
        if (p != 0) {
            p->~MessageWindow();
            ::operator delete(p);
        }
    }

    /* 00 */ MessageWindow *mUnk_00;
};

struct Unk020fa3a0D {
    Unk020fa3a0D(MessageWindow *a) : mUnk_00(a) {}
    ~Unk020fa3a0D() {
        MessageWindow *p = mUnk_00;
        if (p != 0) {
            p->~MessageWindow();
            ::operator delete(p);
        }
    }
    Unk020fa3a0E func_release() {
        MessageWindow *p = mUnk_00;
        mUnk_00 = 0;
        Unk020fa3a0E r;
        r.mUnk_00 = p;
        return r;
    }

    /* 00 */ MessageWindow *mUnk_00;
};

inline Unk020fa3a0::Unk020fa3a0(s32 a) {
    mUnk_00 = 0;
    {
        Unk020fa3a0D t(func_0209ac38(1, a, 0, 0, 0, 0));
        func_reset(t.func_release());
    }
    func_02099b40(mUnk_00, 1);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1300;
    mUnk_00->mUnk_4d = mUnk_00->mUnk_4d & ~8;
}

struct Unk020fa3a0B {
    Unk020fa3a0B(s32 a) {
        Unk020fa3a0 *h = new Unk020fa3a0(a);
        mUnk_00 = h;
    }
    ~Unk020fa3a0B() {
        delete mUnk_00;
    }

    /* 00 */ Unk020fa3a0 *mUnk_00;
};

class State {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    virtual ~State() {}
    virtual s32 func_v2();
};

class UnkStruct_020fae84 {
public:
    UnkStruct_020fae84() : mUnk_00(0), mUnk_04(0, 9) {
        func_0208ee58(&mUnk_04, 15, 128, 96, 30, 0);
    }
    ~UnkStruct_020fae84() {}
    s32 func_ov009_020fae84();

    /* 00 */ u8 mUnk_00;
    /* 04 */ UnkStruct_0208eebc mUnk_04;
    /* 74 */ UnkStruct_020b7ac8 mUnk_74;
};

class SaveDialog : public State {
public:
    SaveDialog(s32 a);
    virtual ~SaveDialog();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ Unk020fa3a0B mUnk_08;
    /* 0c */ UnkStruct_020fae84 mUnk_0c;
};

class Saving : public State {
public:
    Saving(void *a);
    virtual ~Saving();
    virtual s32 func_v2();

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ u32 mUnk_08;
    /* 0c */ Unk020fa3a0 mUnk_0c;
    /* 10 */ void *mUnk_10;
};

s32 func_ov009_020facec();

struct Unk020fb044B {
    /* 00 */ u32 pad_00[0x983];
};

struct Unk020fb044C {
    /* 00 */ u32 pad_00[0xc35];
};

class RengerNet : public State {
public:
    RengerNet();
    virtual ~RengerNet();
    virtual s32 func_v2();

    union {
        /* 04 */ u8 pad_04[0x4];
        /* 04 */ u32 mUnk_04;
    };
    /* 08 */ Unk020fa3a0B mUnk_08;
};

class SaveDialog0 : public SaveDialog {
public:
    SaveDialog0(s32 a);
    virtual ~SaveDialog0();
};

class SaveDialog1 : public SaveDialog {
public:
    SaveDialog1(s32 a);
    virtual ~SaveDialog1();
};

class SaveDialog2 : public SaveDialog {
public:
    SaveDialog2(s32 a);
    virtual ~SaveDialog2();
};

class Error : public State {
public:
    Error(s32 a);
    virtual ~Error();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ Unk020fa3a0 mUnk_08;
};
