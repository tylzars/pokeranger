#include "code_020c4954.h"
#include "cpu_copy_fill.h"
#include "code_020c2b08.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"

void func_020c4f6c(const void *a, u32 b, u32 c) {
    u8 *p = G2_GetBG0ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}

void func_020c4f04(const void *a, u32 b, u32 c) {
    u8 *p = G2S_GetBG0ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}

void func_020c4e9c(const void *a, u32 b, u32 c) {
    u8 *p = G2_GetBG1ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}

void func_020c4e34(const void *a, u32 b, u32 c) {
    u8 *p = G2S_GetBG1ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}

void func_020c4dcc(const void *a, u32 b, u32 c) {
    u8 *p = G2_GetBG2ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}

void func_020c4d64(const void *a, u32 b, u32 c) {
    u8 *p = G2S_GetBG2ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}

void func_020c4cfc(const void *a, u32 b, u32 c) {
    u8 *p = G2_GetBG3ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}

void func_020c4c94(const void *a, u32 b, u32 c) {
    u8 *p = G2S_GetBG3ScrPtr();

    if (GXi_DmaId != -1 && c > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}

void func_020c4c2c(const void *a, u32 b, u32 c) {
    u8 *p = G2_GetBG0CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy32(a, p + b, c);
    }
}

void func_020c4bc4(const void *a, u32 b, u32 c) {
    u8 *p = G2S_GetBG0CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy32(a, p + b, c);
    }
}

void func_020c4b5c(const void *a, u32 b, u32 c) {
    u8 *p = G2_GetBG1CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy32(a, p + b, c);
    }
}

void func_020c4af4(const void *a, u32 b, u32 c) {
    u8 *p = G2S_GetBG1CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy32(a, p + b, c);
    }
}

void func_020c4a8c(const void *a, u32 b, u32 c) {
    u8 *p = G2_GetBG2CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy32(a, p + b, c);
    }
}

void func_020c4a24(const void *a, u32 b, u32 c) {
    u8 *p = G2S_GetBG2CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy32(a, p + b, c);
    }
}

void func_020c49bc(const void *a, u32 b, u32 c) {
    u8 *p = G2_GetBG3CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy32(a, p + b, c);
    }
}

void func_020c4954(const void *a, u32 b, u32 c) {
    u8 *p = G2S_GetBG3CharPtr();

    if (GXi_DmaId != -1 && c > 0x30) {
        MI_DmaCopy32(GXi_DmaId, a, p + b, c);
    } else {
        MIi_CpuCopy32(a, p + b, c);
    }
}
