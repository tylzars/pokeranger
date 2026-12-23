#pragma once

#include "Runtime/array_templates.h"

template <bool B> void ArrayLengthError<B>::Report() {
    ReportFatalError("vector length error");
}

template <class T> void TableStorage<T>::AllocateStorage(u32 capacity, ArrayTag tag) {
    if (capacity > GetMaxCount()) {
        ArrayLengthError<true>::Report();
    }
    T *d = ArrayMemory<T>::Allocate(capacity);
    this->mItems = d;
    this->mCapacity = capacity;
}

template <class T> void TableStorage<T>::AppendZeros(u32 count) {
    if (count != 0) {
        AllocateStorage(count, ArrayTag());
        ArrayTag();
        ArrayMemory<T>::FillWithZeros(this->mItems + this->mCount, count);
        this->mCount += count;
    }
}

template <class T> TableStorage<T>::~TableStorage() {
    u32 n = mCount;
    ArrayTag();
    mCount -= n;
    if (mItems != 0) {
        ::operator delete(mItems);
    }
}

template <class T> GrowBufferBase<T>::~GrowBufferBase() {
    u32 n = mCount;
    ArrayTag();
    mCount -= n;
    if (mItems != 0) {
        ::operator delete(mItems);
    }
}

template <class T> void GrowBufferBase<T>::AllocateBufferStorage(u32 capacity, ArrayTag tag) {
    if (capacity > GetMaxCount()) {
        ArrayLengthError<true>::Report();
    }
    T *d = ArrayMemory<T>::Allocate(capacity);
    this->mItems = d;
    this->mCapacity = capacity;
}

template <class T> GrowBuffer<T>::~GrowBuffer() {
    this->mCount = 0;
}

template <class T> GrowingArray<T>::~GrowingArray() {
    Clear();
    if (mItems != 0) {
        ArrayMemory<T>::Free(mItems);
    }
}

template <class T> void GrowingArray<T>::AppendSlow(const T &item, ArrayTag tag) {
    AppendGrowing(1, item);
}

template <class T> void GrowingArray<T>::Reallocate(u32 capacity) {
    TableStorageInit<T> c;
    T *d;
    T *e;
    u32 f;
    c.AllocateStorage(capacity, ArrayTag());
    d = mItems;
    e = d + mCount;
    ArrayTag();
    f = e - d;
    memcpy(c.mItems + c.mCount, d, f * sizeof(T));
    c.mCount += f;
    ArrayTag();
    mCount = 0;
    {
        u32 *q = &c.mCapacity;
        u32 h = mCapacity;
        mCapacity = *q;
        *q = h;
    }
    {
        T *h = mItems;
        mItems = c.mItems;
        c.mItems = h;
    }
    {
        u32 h = mCount;
        mCount = c.mCount;
        c.mCount = h;
    }
}

template <class T> void GrowingArray<T>::GrowAndAppend(u32 count, const T &item) {
    GrowBuffer<T> z(&mCapacity);
    u32 h;
    u32 j;
    T *k;
    T *l;
    T *d;
    u32 i;
    h = ComputeGrownCapacity(mCount + count - mCapacity);
    z.AllocateBuffer(h, ArrayTag());
    z.mFrontOffset = mCount;
    ArrayTag();
    i = count;
    d = z.mItems + z.mFrontOffset + z.mCount;
    for (; i != 0; i--) {
        *d++ = item;
    }
    z.mCount += count;
    k = mItems;
    l = k + mCount;
    ArrayTag();
    j = l - k;
    z.mFrontOffset -= j;
    memcpy(z.mItems + z.mFrontOffset, k, j * sizeof(T));
    z.mCount += j;
    ArrayTag();
    mCount = 0;
    {
        u32 *q = &z.mCapacity;
        u32 n = mCapacity;
        mCapacity = *q;
        *q = n;
    }
    {
        T *n = mItems;
        mItems = z.mItems;
        z.mItems = n;
    }
    {
        u32 n = mCount;
        mCount = z.mCount;
        z.mCount = n;
    }
}

template <class T> u32 GrowingArray<T>::ComputeGrownCapacity(u32 extraCount) {
    u32 c = mCapacity;
    if (extraCount > GetMaxCount() - c) {
        ArrayLengthError<true>::Report();
    }
    if (c < GetMaxCount() / 3) {
        return c + GetLarger((c + 1) * 3 / 5, extraCount);
    }
    if (c < GetMaxCount() / 3 * 2) {
        return c + GetLarger((c + 1) >> 1, extraCount);
    }
    return GetMaxCount();
}
