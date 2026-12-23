#pragma once

#include "types.h"
#include "main/code_020b20b0.h"

#pragma push
#pragma thumb off

namespace HSN {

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

template <class T> class ObjLinkM {
public:
    class Mgr {
    public:
        Mgr() : mCount(0), mHead(0), mTail(0) {}
        virtual ~Mgr() {}

        /* 04 */ s32 mCount;
        /* 08 */ ObjLinkM *mHead;
        /* 0c */ ObjLinkM *mTail;
    };

    ObjLinkM() {
        mUnk_04 = 0;
        mUnk_08 = 0;
        mUnk_0c = 0;
    }
    virtual ~ObjLinkM() {
        RemoveFromList();
    }
    virtual s32 IsLinked() {
        return func_02001418_inline();
    }
    virtual ObjLinkM *GetPrevLink();
    virtual ObjLinkM *GetNextLink();
    virtual void AddToList(Mgr *a);
    virtual void AddToListStart(Mgr *a);
    virtual void AddToListEnd(Mgr *a);
    virtual void RemoveFromList();
    BOOL func_02001418_inline() {
        if (mUnk_08 != 0 || mUnk_0c != 0 || mUnk_04->mHead == this) {
            return TRUE;
        }
        return FALSE;
    }

    /* 04 */ Mgr *mUnk_04;
    /* 08 */ ObjLinkM *mUnk_08;
    /* 0c */ ObjLinkM *mUnk_0c;
};

template <class T> ObjLinkM<T> *ObjLinkM<T>::GetPrevLink() {
    return mUnk_08;
}

template <class T> ObjLinkM<T> *ObjLinkM<T>::GetNextLink() {
    return mUnk_0c;
}

template <class T> void ObjLinkM<T>::AddToList(Mgr *list) {
    AddToListEnd(list);
}

template <class T> void ObjLinkM<T>::AddToListStart(Mgr *list) {
    mUnk_04 = list;
    ObjLinkM *head = list->mHead;
    if (head != NULL) {
        mUnk_0c = head;
        list->mHead->mUnk_08 = this;
        list->mHead = this;
    } else {
        list->mTail = this;
        list->mHead = list->mTail;
    }
    list->mCount++;
}

template <class T> void ObjLinkM<T>::AddToListEnd(Mgr *list) {
    mUnk_04 = list;
    if (list->mHead != NULL) {
        mUnk_08 = list->mTail;
        list->mTail->mUnk_0c = this;
        list->mTail = this;
    } else {
        list->mTail = this;
        list->mHead = list->mTail;
    }
    list->mCount++;
}

template <class T> void ObjLinkM<T>::RemoveFromList() {
    ObjLinkM *prev = mUnk_08;
    if (prev == NULL) {
        mUnk_04->mHead = mUnk_0c;
        Mgr *headList = mUnk_04;
        ObjLinkM *head = headList->mHead;
        if (head != NULL) {
            head->mUnk_08 = NULL;
        }
    } else {
        prev->mUnk_0c = mUnk_0c;
    }
    ObjLinkM *next = mUnk_0c;
    if (next == NULL) {
        mUnk_04->mTail = mUnk_08;
        Mgr *tailList = mUnk_04;
        ObjLinkM *tail = tailList->mTail;
        if (tail != NULL) {
            tail->mUnk_0c = NULL;
        }
    } else {
        next->mUnk_08 = mUnk_08;
    }
    mUnk_0c = NULL;
    mUnk_08 = mUnk_0c;
    mUnk_04->mCount--;
    mUnk_04 = NULL;
}

template <class T> class ObjLink {
public:
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    ObjLink() : mPrevLink(0), mNextLink(0) {
        AddToList();
    }
    virtual ~ObjLink();
    virtual s32 func_v2();
    virtual T *func_v3();
    virtual T *func_v4();
    virtual void AddToList();
    virtual void AddToListStart();
    virtual void AddToListEnd();
    virtual void RemoveFromList();
    virtual void AddToListBefore(ObjLink *a);

    /* 04 */ ObjLink *mPrevLink;
    /* 08 */ ObjLink *mNextLink;
};

template <class T> class MainLoop : public Singleton<MainLoop<T> > {
public:
    virtual ~MainLoop() {}
    virtual void RunGameMainLoop();
};

} // namespace HSN

#pragma pop
