#pragma once

#include "types.h"
#include "main/code_020d93b4.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"

struct ArrayTag {
    /* 00 */ u8 mUnk_00;
};

inline void ReportFatalError(const char *a) {
    printf((u8 *) "Error: %s\n", a);
    abort();
}

template <class T> struct ArrayMemory {
    static T *Allocate(u32 n) {
        T *d = (T *) ::operator new(n * sizeof(T));
        if (d == NULL) {
            ReportFatalError("Memory allocation failure");
        }
        return d;
    }
    static void Free(T *a) {
        ::operator delete(a);
    }
    static void FillWithZeros(T *a, u32 n) {
        memset(a, 0, n * sizeof(T));
    }
};

template <class T> inline const T &GetLarger(const T &a, const T &b) {
    return a < b ? b : a;
}

template <class T> struct GrowBufferBase {
    GrowBufferBase() : mItems(0), mCount(0), mCapacity(0) {}
    ~GrowBufferBase();
    u32 GetMaxCount() const {
        return 0xffffffff / sizeof(T);
    }
    void AllocateBufferStorage(u32 n, ArrayTag c);
    void AllocateBuffer(u32 n, ArrayTag c) {
        AllocateBufferStorage(n, c);
    }

    /* 00 */ T *mItems;
    /* 04 */ u32 mCount;
    /* 08 */ u32 mCapacity;
};

template <class T> struct GrowBuffer : GrowBufferBase<T> {
    GrowBuffer(u32 *a) : mOwnerCapacity(a), mFrontOffset(0) {}
    ~GrowBuffer();

    /* 0c */ u32 *mOwnerCapacity;
    /* 10 */ u32 mFrontOffset;
};

template <bool B> struct ArrayLengthError {
    static void Report();
};

template <class T> struct GrowingArray {
    GrowingArray() : mItems(0), mCount(0), mCapacity(0) {}
    ~GrowingArray();
    u32 GetMaxCount() const {
        return 0xffffffff / sizeof(T);
    }
    void AppendGrowing(u32 n, const T &a) {
        ArrayTag();
        ComputeGrownCapacity(n);
        GrowAndAppend(n, a);
    }
    u32 ComputeGrownCapacity(u32 n);
    void GrowAndAppend(u32 n, const T &a);
    void Reallocate(u32 n);
    void AppendSlow(const T &a, ArrayTag c);
    void Clear() {
        u32 n = mCount;
        ArrayTag();
        mCount -= n;
    }
    void AddCom(const T &item, ArrayTag c) {
        if (mCount < mCapacity) {
            mCount++;
            mItems[mCount - 1] = item;
        } else {
            AppendSlow(item, ArrayTag());
        }
    }
    void AddCom(const T &item) {
        AddCom(item, ArrayTag());
    }

    /* 00 */ T *mItems;
    /* 04 */ u32 mCount;
    /* 08 */ u32 mCapacity;
};

template <class T> struct InnerComArray : GrowingArray<T> {
    void AddCom(const T &item) {
        GrowingArray<T>::AddCom(item);
    }
};

template <class T> struct MiddleComArray : InnerComArray<T> {
    void AddCom(const T &item) {
        InnerComArray<T>::AddCom(item);
    }
};

template <class T> struct OuterComArray : MiddleComArray<T> {
    void AddCom(const T &item) {
        MiddleComArray<T>::AddCom(item);
    }
};

template <class T> struct TableStorage {
    u32 GetMaxCount() const {
        return 0xffffffff / sizeof(T);
    }
    void AllocateStorage(u32 n, ArrayTag c);
    void AppendZeros(u32 n);
    ~TableStorage();

    /* 00 */ T *mItems;
    /* 04 */ u32 mCount;
    /* 08 */ u32 mCapacity;
};

template <class T> struct TableStorageInit : TableStorage<T> {
    TableStorageInit() {
        this->mItems = NULL;
        this->mCount = 0;
        this->mCapacity = 0;
    }
    ~TableStorageInit() {}
};

template <class T> struct ZeroedTable : TableStorageInit<T> {
    ZeroedTable(u32 n) {
        this->AppendZeros(n);
    }
};
