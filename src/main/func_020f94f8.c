#include "types.h"

typedef struct { u32 f0; s32 f4; u32 f8; u32 fc; u32 f10; u32 f14; s32 f18; } G;
typedef struct { u8 pad[0x48]; u8 f48; u8 f49; } H;
typedef struct { u32 d; u8 pad[8]; u16 c; } Sub;
extern G data_02131bb8;
extern H data_02131bec;
extern s32 func_ov000_01ffb4fc(void);
extern void func_ov000_01ffb50c(s32);
extern void OS_SpinWait(s32);
extern void GX_SetBankForSubBG(s32);
extern void GX_SetBankForSubOBJ(s32);
extern void GXS_SetGraphicsMode(s32);
extern void GX_SetGraphicsMode(s32, s32, s32);
extern void GX_SetBankForLCDC(s32);
extern s32 func_020f8eac(void);
extern s32 func_02086dfc(s32);
extern void func_0204a3cc(s32, s32, s32);

void func_020f94f8(void)
{
    s32 vc;
    if (data_02131bb8.f18 == 0) return;
    vc = *(vu16 *)0x4000006;
    if (vc <= 0xc1) OS_SpinWait(0x310);
    if ((*(vu32 *)0x4000600 & 0x8000000) != 0) return;
    if (func_ov000_01ffb4fc() == 0) return;
    func_ov000_01ffb50c(0);
    if (data_02131bb8.f4 != 0 && (data_02131bb8.f14 & 1) == 0) {
        *(vu16 *)0x4000304 |= 0x8000;
        GX_SetBankForSubBG(4);
        GXS_SetGraphicsMode(5);
        {
            Sub *s = (Sub *)0x4001000;
            s->d = (s->d & ~0x1f00) | 0x400;
            s->c = (s->c & 0x43) | 0x84 | 0x4000;
        }
        if (func_020f8eac() != 0 && func_02086dfc(3) != 0) {
            GX_SetGraphicsMode(0xe, 5, 1);
        } else {
            GX_SetGraphicsMode(1, 5, 1);
        }
        GX_SetBankForLCDC(8);
        *(vu32 *)0x4000064 = data_02131bec.f48 | (0xc0330000 | (data_02131bec.f49 << 8));
    } else if (data_02131bb8.f4 != 0) {
        *(vu16 *)0x4000304 &= ~0x8000;
        GX_SetBankForSubOBJ(8);
        GXS_SetGraphicsMode(5);
        {
            Sub *s = (Sub *)0x4001000;
            s->d = (s->d & ~0x1f00) | 0x1000;
        }
        if (func_020f8eac() != 0 && func_02086dfc(3) != 0) {
            GX_SetGraphicsMode(0xa, 5, 1);
        } else {
            GX_SetGraphicsMode(1, 5, 1);
        }
        GX_SetBankForLCDC(4);
        *(vu32 *)0x4000064 = data_02131bec.f48 | (0xc0320000 | (data_02131bec.f49 << 8));
    }
    data_02131bb8.f14++;
    switch (data_02131bb8.f10) {
    case 0: func_0204a3cc(0, 0, 0); return;
    case 1: func_0204a3cc(1, 0, 1); return;
    case 2: func_0204a3cc(1, 0, 0); return;
    case 3: func_0204a3cc(1, 1, 1); return;
    case 4: func_0204a3cc(1, 1, 0); return;
    }
}
