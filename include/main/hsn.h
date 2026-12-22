#pragma once

#include "types.h"
#include "main/code_020b20b0.h"

namespace HSN {

class HeapBase;

template <class T> class Singleton {
public:
    Singleton() {
        sInstance = static_cast<T *>(this);
    }
    ~Singleton() {
        sInstance = 0;
    }

    static T *sInstance;
};

template <class T> class ObjLinkM;

template <> class ObjLinkM<HeapBase> {
public:
    class Mgr {
    public:
        Mgr();
        virtual ~Mgr();

        /* 04 */ s32 mUnk_04;
        /* 08 */ ObjLinkM *mUnk_08;
        /* 0c */ ObjLinkM *mUnk_0c;
    };

    ObjLinkM();
    virtual ~ObjLinkM();
    virtual s32 func_v2();
    virtual ObjLinkM *func_v3();
    virtual ObjLinkM *func_v4();
    virtual void func_v5(Mgr *a);
    virtual void func_v6(Mgr *a);
    virtual void func_v7(Mgr *a);
    virtual void func_v8();

    /* 04 */ Mgr *mUnk_04;
    /* 08 */ ObjLinkM *mUnk_08;
    /* 0c */ ObjLinkM *mUnk_0c;
};

template <class T> class ObjLink {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ObjLink() : mUnk_04(0), mUnk_08(0) {
        func_v5();
    }
    virtual ~ObjLink();
    virtual s32 func_v2();
    virtual T *func_v3();
    virtual T *func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9(ObjLink *a);

    /* 04 */ ObjLink *mUnk_04;
    /* 08 */ ObjLink *mUnk_08;
};

template <class T> class MainLoop : public Singleton<MainLoop<T> > {
public:
    virtual ~MainLoop() {}
    virtual void func_v2();
};

} // namespace HSN
