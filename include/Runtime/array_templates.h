#pragma once

#include "types.h"
#include "Runtime/memory_clear.h"
#include "program_exit_and_flush_all.h"
#include "memory_copy_fill_and_search.h"
#include "formatted_print_to_buffer_and_stream.h"

struct ArrayTag {
    /* 00 */ u8 mUnk_00;
};

inline void ReportFatalError(const char *message) {
    printf((u8 *) "Error: %s\n", message);
    abort();
}

template <class T> struct ArrayMemory {
    static T *Allocate(u32 count) {
        T *d = (T *) ::operator new(count * sizeof(T));
        if (d == NULL) {
            ReportFatalError("Memory allocation failure");
        }
        return d;
    }
    static void Free(T *items) {
        ::operator delete(items);
    }
    static void FillWithZeros(T *items, u32 count) {
        memset(items, 0, count * sizeof(T));
    }
};

template <class T> inline const T &GetLarger(const T &first, const T &second) {
    return first < second ? second : first;
}

template <class T> struct GrowBufferBase {
    GrowBufferBase() : mItems(0), mCount(0), mCapacity(0) {}
    ~GrowBufferBase();
    u32 GetMaxCount() const {
        return 0xffffffff / sizeof(T);
    }
    void AllocateBufferStorage(u32 capacity, ArrayTag tag);
    void AllocateBuffer(u32 capacity, ArrayTag tag) {
        AllocateBufferStorage(capacity, tag);
    }

    /* 00 */ T *mItems;
    /* 04 */ u32 mCount;
    /* 08 */ u32 mCapacity;
};

template <class T> struct GrowBuffer : GrowBufferBase<T> {
    GrowBuffer(u32 *ownerCapacity) : mOwnerCapacity(ownerCapacity), mFrontOffset(0) {}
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
    void AppendGrowing(u32 count, const T &item) {
        ArrayTag();
        ComputeGrownCapacity(count);
        GrowAndAppend(count, item);
    }
    u32 ComputeGrownCapacity(u32 extraCount);
    void GrowAndAppend(u32 count, const T &item);
    void Reallocate(u32 capacity);
    void AppendSlow(const T &item, ArrayTag tag);
    void Clear() {
        u32 n = mCount;
        ArrayTag();
        mCount -= n;
    }
    void AddCom(const T &item, ArrayTag tag) {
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
    void AllocateStorage(u32 capacity, ArrayTag tag);
    void AppendZeros(u32 count);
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
    ZeroedTable(u32 count) {
        this->AppendZeros(count);
    }
};
