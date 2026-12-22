#pragma once

#include "main/code_020af21c.h"

template <bool B> void Unk020af4c8<B>::func_t9() {
    func_020af4c8_inline("vector length error");
}

template <class T> void Unk020af304B<T>::func_t5(u32 n, Unk020a9b4cG c) {
    if (n > 0xffffffff / sizeof(T)) {
        Unk020af4c8<true>::func_t9();
    }
    T *d = Unk020af48c<T>::func_t8_inline(n);
    this->mUnk_00 = d;
    this->mUnk_08 = n;
}

template <class T> Unk020af304B<T>::~Unk020af304B() {
    u32 n = this->mUnk_04;
    Unk020a9b4cG();
    this->mUnk_04 -= n;
    if (this->mUnk_00 != 0) {
        ::operator delete(this->mUnk_00);
    }
}

template <class T> void Unk020af304B<T>::func_t6(u32 n) {
    if (n != 0) {
        func_t5(n, Unk020a9b4cG());
        Unk020a9b4cG();
        func_020d342c(this->mUnk_00 + this->mUnk_04, 0, n * sizeof(T));
        this->mUnk_04 += n;
    }
}

template <class T> void Unk020af4f4<T>::func_t7(u32 n, Unk020a9b4cG c) {
    if (n > 0xffffffff / sizeof(T)) {
        Unk020af4c8<true>::func_t9();
    }
    T *d = Unk020af48c<T>::func_t8_inline(n);
    this->mUnk_00 = d;
    this->mUnk_08 = n;
}

template <class T> Unk020af4f4<T>::~Unk020af4f4() {
    u32 n = mUnk_04;
    Unk020a9b4cG();
    mUnk_04 -= n;
    if (mUnk_00 != 0) {
        ::operator delete(mUnk_00);
    }
}

template <class T> Unk020af4e4<T>::~Unk020af4e4() {
    this->mUnk_04 = 0;
}

template <class T> Unk020af21c<T> *Unk020af21c<T>::func_t0() {
    u32 n = mUnk_04;
    Unk020a9b4cG();
    mUnk_04 -= n;
    if (mUnk_00 != 0) {
        ::operator delete(mUnk_00);
    }
    return this;
}

template <class T> void Unk020af21c<T>::func_t1(T *a, Unk020a9b4cG c) {
    Unk020a9b4cG();
    func_t4(1);
    func_t3(1, a);
}

template <class T> void Unk020af21c<T>::func_t2(u32 n) {
    Unk020af304C<T> c;
    T *d;
    T *e;
    u32 f;
    c.func_t5(n, Unk020a9b4cG());
    d = mUnk_00;
    e = d + mUnk_04;
    Unk020a9b4cG();
    f = e - d;
    func_020d3440(c.mUnk_00 + c.mUnk_04, d, f * sizeof(T));
    c.mUnk_04 += f;
    Unk020a9b4cG();
    mUnk_04 = 0;
    {
        u32 *q = &c.mUnk_08;
        u32 h = mUnk_08;
        mUnk_08 = *q;
        *q = h;
    }
    {
        T *h = mUnk_00;
        mUnk_00 = c.mUnk_00;
        c.mUnk_00 = h;
    }
    {
        u32 h = mUnk_04;
        mUnk_04 = c.mUnk_04;
        c.mUnk_04 = h;
    }
}

template <class T> void Unk020af21c<T>::func_t3(u32 b, T *c) {
    Unk020af4e4<T> z(&mUnk_08);
    u32 h;
    u32 j;
    T *k;
    T *l;
    T *d;
    u32 i;
    h = func_t4(mUnk_04 + b - mUnk_08);
    z.func_t7_inline(h, Unk020a9b4cG());
    z.mUnk_10 = mUnk_04;
    Unk020a9b4cG();
    i = b;
    d = z.mUnk_00 + z.mUnk_10 + z.mUnk_04;
    for (; i != 0; i--) {
        *d++ = *c;
    }
    z.mUnk_04 += b;
    k = mUnk_00;
    l = k + mUnk_04;
    Unk020a9b4cG();
    j = l - k;
    z.mUnk_10 -= j;
    func_020d3440(z.mUnk_00 + z.mUnk_10, k, j * sizeof(T));
    z.mUnk_04 += j;
    Unk020a9b4cG();
    mUnk_04 = 0;
    {
        u32 *q = &z.mUnk_08;
        u32 n = mUnk_08;
        mUnk_08 = *q;
        *q = n;
    }
    {
        T *n = mUnk_00;
        mUnk_00 = z.mUnk_00;
        z.mUnk_00 = n;
    }
    {
        u32 n = mUnk_04;
        mUnk_04 = z.mUnk_04;
        z.mUnk_04 = n;
    }
}

template <class T> u32 Unk020af21c<T>::func_t4(u32 b) {
    u32 c = mUnk_08;
    u32 d;
    u32 f;
    u32 *e;
    if (b > 0xffffffff / sizeof(T) - c) {
        Unk020af4c8<true>::func_t9();
    }
    if (c < 0xffffffff / sizeof(T) / 3) {
        d = (c + 1) * 3 / 5;
        e = d < b ? &b : &d;
        return c + *e;
    }
    if (c < 0xffffffff / sizeof(T) / 3 * 2) {
        f = (c + 1) >> 1;
        e = f < b ? &b : &f;
        return c + *e;
    }
    return 0xffffffff / sizeof(T);
}
