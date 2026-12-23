#pragma once

#include "types.h"
#include "main/code_020d93b4.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"
#include "code_020d3544.h"

struct Unk020a9b4cG {
    /* 00 */ u8 mUnk_00;
};

inline void func_020af4c8_inline(const char *a) {
    func_020d35ac((u8 *) "Error: %s\n", a);
    func_020d2c84();
}

template <class T> struct Unk020af48c {
    static T *func_t8_inline(u32 n) {
        T *d = (T *) ::operator new(n * sizeof(T));
        if (d == 0) {
            func_020af4c8_inline("Memory allocation failure");
        }
        return d;
    }
    static void func_020af21c_inline(T *a) {
        ::operator delete(a);
    }
    static void func_t6_inline(T *a, u32 n) {
        func_020d342c(a, 0, n * sizeof(T));
    }
};

template <class T> inline const T &func_020af418_inline2(const T &a, const T &b) {
    return a < b ? b : a;
}

template <class T> struct Unk020af4f4 {
    Unk020af4f4() : mUnk_00(0), mUnk_04(0), mUnk_08(0) {}
    ~Unk020af4f4();
    u32 func_020af418_inline() const {
        return 0xffffffff / sizeof(T);
    }
    void func_t7(u32 n, Unk020a9b4cG c);
    void func_t7_inline(u32 n, Unk020a9b4cG c) {
        func_t7(n, c);
    }

    /* 00 */ T *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

template <class T> struct Unk020af4e4 : Unk020af4f4<T> {
    Unk020af4e4(u32 *a) : mUnk_0c(a), mUnk_10(0) {}
    ~Unk020af4e4();

    /* 0c */ u32 *mUnk_0c;
    /* 10 */ u32 mUnk_10;
};

template <bool B> struct Unk020af4c8 {
    static void func_t9();
};

template <class T> struct Unk020af21c {
    Unk020af21c() : mUnk_00(0), mUnk_04(0), mUnk_08(0) {}
    ~Unk020af21c();
    u32 func_020af418_inline() const {
        return 0xffffffff / sizeof(T);
    }
    void func_020af244_inline(u32 n, const T &a) {
        Unk020a9b4cG();
        func_t4(n);
        func_t3(n, a);
    }
    u32 func_t4(u32 n);
    void func_t3(u32 n, const T &a);
    void func_t2(u32 n);
    void func_t1(const T &a, Unk020a9b4cG c);
    void func_020aef80_inline() {
        u32 n = mUnk_04;
        Unk020a9b4cG();
        mUnk_04 -= n;
    }
    void AddCom(const T &item, Unk020a9b4cG c) {
        if (mUnk_04 < mUnk_08) {
            mUnk_04++;
            mUnk_00[mUnk_04 - 1] = item;
        } else {
            func_t1(item, Unk020a9b4cG());
        }
    }
    void AddCom(const T &item) {
        AddCom(item, Unk020a9b4cG());
    }

    /* 00 */ T *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

template <class T> struct Unk020ac358 : Unk020af21c<T> {
    void AddCom(const T &item) {
        Unk020af21c<T>::AddCom(item);
    }
};

template <class T> struct Unk020ac358B : Unk020ac358<T> {
    void AddCom(const T &item) {
        Unk020ac358<T>::AddCom(item);
    }
};

template <class T> struct Unk020ac358C : Unk020ac358B<T> {
    void AddCom(const T &item) {
        Unk020ac358B<T>::AddCom(item);
    }
};

template <class T> struct Unk020af304B {
    u32 func_020af418_inline() const {
        return 0xffffffff / sizeof(T);
    }
    void func_t5(u32 n, Unk020a9b4cG c);
    void func_t6(u32 n);
    ~Unk020af304B();

    /* 00 */ T *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

template <class T> struct Unk020af304C : Unk020af304B<T> {
    Unk020af304C() {
        this->mUnk_00 = 0;
        this->mUnk_04 = 0;
        this->mUnk_08 = 0;
    }
    ~Unk020af304C() {}
};

template <class T> struct Unk020af304 : Unk020af304C<T> {
    Unk020af304(u32 n) {
        this->func_t6(n);
    }
};
