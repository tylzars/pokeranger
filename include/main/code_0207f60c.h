#pragma once

#include "types.h"
#include "main/code_020834ec.h"
#include "main/code_0207e270.h"

class MenuPokemonTap;

struct Unk0207fe9cA {
    /* 00 */ s16 mUnk_00[7];
};

s32 func_020807f4(MenuPokemonTap *a, s32 b, s32 c);

// Declared here until the code that defines them is added.

extern u8 data_020eb158[];
extern u8 data_020eb170[];
extern u8 data_020eb2a0[];
extern u8 data_020eb2b8[];
extern u8 data_020eb2c8[];
extern u8 data_020eb2d8[];
extern u8 data_020eb2f0[];
extern u8 data_020eb300[];

// Menu screen for one yakumono: its name, text, picture and the icons of the Pokemon moves it lists.
class MenuYakumono : public MenuPokemonBase {
public:
    MenuYakumono(const Unk020737c8D &a);
    virtual ~MenuYakumono();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ Obj *mUnk_5fc4[12];
};

class MenuPokemonNewEntry : public MenuPokemonBase {
public:
    MenuPokemonNewEntry(const Unk020737c8D &a);
    virtual ~MenuPokemonNewEntry();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ Obj *mUnk_5fc4[3];
};
