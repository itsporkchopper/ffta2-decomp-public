#include "types.h"

typedef struct U U;

typedef struct {
    u8 p0[0xf];
    u8 ff;
    u16 f10;
    u8 p12[0x44 - 0x12];
    u8 f44, f45, f46, f47;
} O;

extern u32 Unit_GetProperty(U *u, u32 n);
extern U *BattleSlot_GetProperty(void *p, u32 n);
extern s32 Unit_TestFlagSafe(U *u, u32 n);
extern u16 func_020b99cc(U *u, u16 *arr, s32 kind);
extern u32 SaveData_GetByteVariable(u32 n);

static inline BOOL z6(U *u)
{
    return Unit_GetProperty(u, 6) == 0;
}

static inline BOOL tm(U *u, u32 m)
{
    return (Unit_GetProperty(u, 8) & m) != 0;
}

void func_020b9e78(O *o)
{
    U *u;
    u32 a;
    u32 b;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;

    u = BattleSlot_GetProperty(o, 0x4a);
    if (z6(u)) return;
    if (tm(u, 0x40)) return;
    o->f44 = func_020b99cc(u, 0, 0x5b);
    if (Unit_TestFlagSafe(u, 0xb) != 0) o->f44 = 1;
    o->f45 = func_020b99cc(u, 0, 0x5c);
    a = (u8)func_020b99cc(u, 0, 0x5e);
    b = (u8)func_020b99cc(u, 0, 0x5d);
    r7 = b;
    if (Unit_TestFlagSafe(u, 0x37) != 0) {
        a = (u8)(a + 1);
        r7 = (u8)(r7 + 1);
    }
    r9 = 0;
    r8 = 1;
    r10 = 0;
    if (!tm(u, 1)) {
        if (!tm(u, 4)) r10 = 1;
    }
    if (r10) {
        if (!tm(u, 0x20)) r9 = 1;
    }
    if (r9 == 0) {
        if (Unit_GetProperty(u, 4) != 2) r8 = 0;
    }
    if (r8) {
        if (SaveData_GetByteVariable(0x171) == 0x15) {
            r7 = (u8)(r7 + 1);
        } else if (SaveData_GetByteVariable(0x171) == 0x16) {
            r7 = (u8)(r7 + 2);
        }
    }
    o->f46 = a;
    o->f47 = a + 1;
    o->ff = r7;
    o->f10 = func_020b99cc(u, 0, 0x11);
}
