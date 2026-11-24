#include "types.h"

extern u8 *data_ov012_021375c0;
extern void func_ov012_021331e0(void);
extern void func_ov012_02133460(u8 *);
extern s32 func_ov012_02133494(u8 *);
extern void func_ov012_02133294(void);
extern s32 UiResource_AreLoadsComplete(void);
extern void func_ov012_021332dc(u8 *);
extern void func_ov012_0213342c(u8 *);
extern void func_ov012_02133638(u8 *);
extern void func_ov012_02133610(u8 *);
extern void func_ov012_021334e4(u8 *);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);

void CharaMake_StateStep(u32 *self) {
    u8 *p = data_ov012_021375c0;
    u8 b1, b0;
    s32 r;
    switch (self[2]) {
    case 3:
        func_ov012_021331e0();
        self[2] = 6;
        break;
    case 5:
        func_ov012_02133460(p);
        self[2] = 4;
        break;
    case 4:
        if (func_ov012_02133494(p) == 0) return;
        func_ov012_02133294();
        self[2] = 1;
        break;
    case 6:
        if (UiResource_AreLoadsComplete() == 0) return;
        func_ov012_021332dc(p);
        *(s8 *)(p + 0x28) = 0;
        *(s8 *)(p + 0x2c) = 0;
        self[2] = 7;
        break;
    case 7:
        if (*(s8 *)(p + 0x2c) < 0x1f) *(s8 *)(p + 0x2c) = *(s8 *)(p + 0x2c) + 1;
        if (*(s8 *)(p + 0x2c) == 0x1f) self[2] = 0xa;
        break;
    case 8:
        if (*(s8 *)(p + 0x2c) > 0) *(s8 *)(p + 0x2c) = *(s8 *)(p + 0x2c) - 1;
        if (*(s8 *)(p + 0x2c) > 0) return;
        func_ov012_0213342c(p);
        self[2] = 9;
        break;
    case 9:
        if (func_ov012_02133494(p) == 0) return;
        func_ov012_02133638(p);
        self[2] = 0xe;
        break;
    case 10:
        if (*(s8 *)(p + 0x28) < 0x1f) *(s8 *)(p + 0x28) = *(s8 *)(p + 0x28) + 2;
        if (*(s8 *)(p + 0x28) < 0x1f) return;
        *(s8 *)(p + 0x28) = 0x1f;
        *(u32 *)(p + 0x30) = 1;
        self[2] = 0xb;
        break;
    case 11:
        if (*(u32 *)(p + 0x30) != 0) return;
        *(s16 *)(p + 0x2a) = 0;
        self[2] = 0xc;
        break;
    case 12:
        if (*(s16 *)(p + 0x2a) < 0x20) *(s16 *)(p + 0x2a) = *(s16 *)(p + 0x2a) + 1;
        if (*(s16 *)(p + 0x2a) != 0x1f) return;
        *(s8 *)(p + 0x28) = 0x1f;
        self[2] = 0xd;
        break;
    case 13:
        if (*(s8 *)(p + 0x28) > 0) *(s8 *)(p + 0x28) = *(s8 *)(p + 0x28) - 1;
        if (*(s8 *)(p + 0x28) == 0) {
            func_ov012_02133610(p);
            p[0x26] = p[0x26] + 1;
            *(u32 *)(p + 0x34) = 0;
            *(s8 *)(p + 0x28) = 0;
            self[2] = 0xa;
        }
        if (p[0x26] >= p[0x25]) self[2] = 8;
        break;
    case 14:
        if (*(s8 *)(p + 0x2c) < 0x1f) *(s8 *)(p + 0x2c) = *(s8 *)(p + 0x2c) + 2;
        if (*(s8 *)(p + 0x2c) < 0x1f) return;
        *(s8 *)(p + 0x2c) = 0x1f;
        self[2] = 0x11;
        break;
    case 15:
        if (*(s8 *)(p + 0x2c) > 0) *(s8 *)(p + 0x2c) = *(s8 *)(p + 0x2c) - 2;
        if (*(s8 *)(p + 0x2c) > 0) return;
        *(s8 *)(p + 0x2c) = 0;
        func_ov012_0213342c(p);
        self[2] = 0x10;
        break;
    case 16:
        if (func_ov012_02133494(p) != 0) self[2] = 5;
        break;
    case 17:
        func_ov012_021334e4(p);
        *(s16 *)(p + 0x2a) = 0;
        self[2] = 0x12;
        break;
    case 18:
        if (*(s16 *)(p + 0x2a) < 0x20) *(s16 *)(p + 0x2a) = *(s16 *)(p + 0x2a) + 1;
        if (*(s16 *)(p + 0x2a) == 0x20) {
            r = Pad_GetPressed();
            if (Touch_GetFlags() & 2) {
                if (Touch_GetPos(&b1, &b0) != 0) r = 1;
            }
            if (r & 1) {
                p[0x27] = p[0x27] + 1;
                self[2] = 0x11;
            }
        }
        if (p[0x27] != 2) return;
        func_ov012_021334e4(p);
        self[2] = 0xf;
        break;
    }
}
