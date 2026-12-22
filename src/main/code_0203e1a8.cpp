#include "main/code_0203e1a8.h"
#include "main/code_0203041c.h"
#include "main/code_02004000.h"
#include "main/code_02004768.h"
#include "main/code_02004238.h"
#include "main/code_0202d20c.h"
#include "main/code_0202e000.h"
#include "main/code_0202f000.h"
#include "main/code_02030000.h"
#include "main/code_02031000.h"
#include "main/code_02032000.h"
#include "main/code_02033000.h"
#include "main/code_02034000.h"
#include "main/code_02035000.h"
#include "main/code_02036000.h"
#include "main/code_02037000.h"
#include "main/code_02038000.h"
#include "main/code_0203b000.h"
#include "main/code_0203c000.h"
#include "main/code_0203d000.h"
#include "main/code_0203e000.h"
#include "main/code_020384c8.h"
#include "main/code_02002398.h"

#pragma thumb on
void UnkStruct_020346f0::func_0203e1a8() {
    Vec3 v;
    mUnk_3b4.x = mUnk_3b4.y = mUnk_3b4.z = 0;
    if (mUnk_418 & 0x10) {
        if (mUnk_4a0 == 0 && (mUnk_418 & 3) == 0) {
            func_02004388((Character *) this);
            return;
        }
        func_02004a24((UnkStruct_02007bc4 *) this);
        if (mUnk_5f0 != 0) {
            func_0203e130();
        }
        if (func_0203d56c(this) == 0) {
            func_020b1468(&v, 0, 0, 0);
            switch (mUnk_618) {
                case 0:
                    func_0203c3c8(this);
                    break;
                case 1:
                    func_0203c668(this, &v);
                    break;
                case 2:
                    func_0203c23c(this);
                    break;
                case 3:
                    if (!func_0203b884(0)) {
                        func_020384c8(&v);
                    }
                    break;
                case 4:
                    if (!func_0203b884(1)) {
                        func_02038134(&v);
                    }
                    break;
                case 5:
                    if (!func_0203b884(1)) {
                        func_02037e50(&v);
                    }
                    break;
                case 7:
                    func_02037e50(&v);
                    break;
                case 6:
                    func_02038134(&v);
                    break;
                case 8:
                case 9:
                    func_020378d0(&v);
                    break;
                case 10:
                    func_0203750c(&v);
                    break;
                case 11:
                    func_020384c8(&v);
                    break;
                case 12:
                case 13:
                    func_020378d0(&v);
                    break;
                case 15:
                    func_02037400(&v);
                    break;
                case 16:
                case 17:
                case 18:
                    func_02037290(&v);
                    break;
                case 19:
                    func_0202fe98(&v);
                    break;
                case 20:
                    func_0202fe5c(&v);
                    break;
                case 21:
                    func_02036f7c(&v);
                    break;
                case 22:
                    func_02032480(&v);
                    break;
                case 23:
                    func_02032380(&v);
                    break;
                case 24:
                    func_02031ef0(&v);
                    break;
                case 25:
                    func_020319dc(&v);
                    break;
                case 26:
                    func_020318ec(&v);
                    break;
                case 27:
                    func_0202f814(&v);
                    break;
                case 28:
                    if (!func_0203b884(1)) {
                        func_020310fc(&v);
                    }
                    break;
                case 29:
                    func_0203163c(&v);
                    break;
                case 30:
                    func_02031444(&v);
                    break;
                case 31:
                    func_02035230(&v);
                    break;
                case 32:
                    func_02030f0c(&v);
                    break;
                case 33:
                    func_02030e4c(&v);
                    break;
                case 34:
                    func_02030be0(&v);
                    break;
                case 35:
                    func_02030b74(&v);
                    break;
                case 36:
                    func_02030a78(&v);
                    break;
                case 37:
                    func_02030a20(&v);
                    break;
                case 38:
                    if (!func_0203b884(1)) {
                        func_02030a20(&v);
                    }
                    break;
                case 39:
                    func_0203097c(&v);
                    break;
                case 14:
                    func_020307ac(&v);
                    break;
                case 40:
                    func_0203071c(&v);
                    break;
                case 41:
                    func_02030684(&v);
                    break;
                case 42:
                    func_02030648(&v);
                    break;
                case 43:
                    func_0203515c(&v);
                    break;
                case 44:
                    func_0202fd74(&v);
                    break;
                case 45:
                    func_0202fc38(&v);
                    break;
                case 46:
                    func_0202f8ec(&v);
                    break;
                case 47:
                    func_0202ec10(&v);
                    break;
                case 48:
                    func_0202eac8(&v);
                    break;
                case 49:
                    func_0202e9c4(&v);
                    break;
                case 50:
                    if (!func_0203b884(0)) {
                        func_020384c8(&v);
                    }
                    break;
                case 51:
                    func_0202f714(&v);
                    break;
                case 52:
                    func_0202f58c(&v);
                    break;
                case 53:
                    func_0202f314(&v);
                    break;
                case 54:
                    func_0202f1f4(&v);
                    break;
                case 55:
                    func_0202f15c(&v);
                    break;
                case 56:
                    func_0202effc(&v);
                    break;
                case 57:
                    func_02033ae8(&v);
                    break;
                case 58:
                    func_02033938(&v);
                    break;
                case 59:
                    func_020337d0(&v);
                    break;
                case 60:
                    func_02033690(&v);
                    break;
                case 61:
                    func_020335b4(&v);
                    break;
                case 62:
                    func_0203336c(&v);
                    break;
                case 63:
                    func_020334f8(&v);
                    break;
                case 64:
                    func_02033290(&v);
                    break;
                case 65:
                    func_02033288(&v);
                    break;
                case 66:
                    func_02033244(&v);
                    break;
                case 67:
                    func_0203306c(&v);
                    break;
                case 68:
                    func_02032e50(&v);
                    break;
                case 69:
                    func_02032d78(&v);
                    break;
                case 70:
                    func_02032c20(&v);
                    break;
                case 71:
                    func_02032b6c(&v);
                    break;
                case 72:
                    func_02032ac4(&v);
                    break;
                case 73:
                    func_02032a30(&v);
                    break;
                case 74:
                    func_02032854(&v);
                    break;
                case 75:
                    func_0203041c(&v);
                    break;
                case 76:
                    func_02030120(&v);
                    break;
                case 77:
                    func_0203007c(&v);
                    break;
                case 78:
                    func_0202ffc4(&v);
                    break;
                case 79:
                    func_02030308(&v);
                    break;
                case 80:
                    func_02036e08(&v);
                    break;
                case 81:
                    func_0203639c(&v);
                    break;
                case 82:
                    func_020362e8(&v);
                    break;
                case 83:
                    if (!func_0203b884(0)) {
                        func_020384c8(&v);
                    }
                    break;
                case 84:
                    func_0202ff2c(&v);
                    break;
                case 85:
                    if (!func_0203b884(0)) {
                        func_02038134(&v);
                    }
                    break;
                case 86:
                    if (!func_0203b884(1)) {
                        func_02037e50(&v);
                    }
                    break;
                case 87:
                    func_0202eeec(&v);
                    break;
                case 88:
                    func_0202ecc8(&v);
                    break;
                case 89:
                case 90:
                    func_02036220(&v);
                    break;
                case 91:
                    func_02035f40(&v);
                    break;
                case 92:
                    func_02035760(&v);
                    break;
                case 93:
                    func_020353cc(&v);
                    break;
                case 94:
                    func_0202e838(&v);
                    break;
                case 95:
                    func_0202e630(&v);
                    break;
                case 96:
                    func_0202e5cc(&v);
                    break;
                case 97:
                    func_0202e480(&v);
                    break;
                case 98:
                    func_0202e338(&v);
                    break;
                case 100:
                    func_0203526c(&v);
                    break;
                case 101:
                    func_020384c8(&v);
                    break;
                case 102:
                    func_02034f78(&v);
                    break;
                case 103:
                    func_02034de8(&v);
                    break;
                case 104:
                    func_02034ca0(&v);
                    break;
                case 105:
                    func_02034bcc(&v);
                    break;
                case 106:
                    func_02034a44(&v);
                    break;
                case 107:
                    func_020349d4(&v);
                    break;
                case 108:
                    func_020349a8(&v);
                    break;
                case 109:
                case 110:
                    func_020346f0(&v);
                    break;
                case 111:
                    func_0203431c(&v);
                    break;
                case 112:
                    func_02033ff8(&v);
                    break;
                case 113:
                    func_02033c78(&v);
                    break;
                case 114:
                    func_02033c50(&v);
                    break;
                case 99:
                case 115:
                    break;
            }
            s32 z = v.z;
            s32 y = v.y;
            s32 x = v.x;
            mUnk_3b4.x = x;
            mUnk_3b4.y = y;
            mUnk_3b4.z = z;
            func_0203d708(&v);
            func_0203e0cc(&v);
        }
        func_0203ca1c(this);
    }
}
#pragma thumb off
