#pragma once

#include "types.h"
#include "Memory/new_and_delete.h"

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
        mMgr = NULL;
        mPrevLink = NULL;
        mNextLink = NULL;
    }
    virtual ~ObjLinkM() {
        RemoveFromList();
    }
    virtual BOOL IsLinked() {
        return IsObjLinkLinked();
    }
    virtual ObjLinkM *GetPrevLink();
    virtual ObjLinkM *GetNextLink();
    virtual void AddToList(Mgr *list);
    virtual void AddToListStart(Mgr *list);
    virtual void AddToListEnd(Mgr *list);
    virtual void RemoveFromList();
    BOOL IsObjLinkLinked() {
        if (mPrevLink != NULL || mNextLink != NULL || mMgr->mHead == this) {
            return TRUE;
        }
        return FALSE;
    }

    /* 04 */ Mgr *mMgr;
    /* 08 */ ObjLinkM *mPrevLink;
    /* 0c */ ObjLinkM *mNextLink;
};

template <class T> ObjLinkM<T> *ObjLinkM<T>::GetPrevLink() {
    return mPrevLink;
}

template <class T> ObjLinkM<T> *ObjLinkM<T>::GetNextLink() {
    return mNextLink;
}

template <class T> void ObjLinkM<T>::AddToList(Mgr *list) {
    AddToListEnd(list);
}

template <class T> void ObjLinkM<T>::AddToListStart(Mgr *list) {
    mMgr = list;
    ObjLinkM *head = list->mHead;
    if (head != NULL) {
        mNextLink = head;
        list->mHead->mPrevLink = this;
        list->mHead = this;
    } else {
        list->mTail = this;
        list->mHead = list->mTail;
    }
    list->mCount++;
}

template <class T> void ObjLinkM<T>::AddToListEnd(Mgr *list) {
    mMgr = list;
    if (list->mHead != NULL) {
        mPrevLink = list->mTail;
        list->mTail->mNextLink = this;
        list->mTail = this;
    } else {
        list->mTail = this;
        list->mHead = list->mTail;
    }
    list->mCount++;
}

template <class T> void ObjLinkM<T>::RemoveFromList() {
    ObjLinkM *prev = mPrevLink;
    if (prev == NULL) {
        mMgr->mHead = mNextLink;
        Mgr *headList = mMgr;
        ObjLinkM *head = headList->mHead;
        if (head != NULL) {
            head->mPrevLink = NULL;
        }
    } else {
        prev->mNextLink = mNextLink;
    }
    ObjLinkM *next = mNextLink;
    if (next == NULL) {
        mMgr->mTail = mPrevLink;
        Mgr *tailList = mMgr;
        ObjLinkM *tail = tailList->mTail;
        if (tail != NULL) {
            tail->mNextLink = NULL;
        }
    } else {
        next->mPrevLink = mPrevLink;
    }
    mNextLink = NULL;
    mPrevLink = mNextLink;
    mMgr->mCount--;
    mMgr = NULL;
}

template <class T> class ObjLink {
public:
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    ObjLink() : mPrevLink(0), mNextLink(0) {
        AddToList();
    }
    virtual ~ObjLink();
    virtual s32 IsLinked();
    virtual T *GetPrevLink();
    virtual T *GetNextLink();
    virtual void AddToList();
    virtual void AddToListStart();
    virtual void AddToListEnd();
    virtual void RemoveFromList();
    virtual void AddToListBefore(ObjLink *link);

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
