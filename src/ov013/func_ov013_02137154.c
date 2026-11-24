#include "types.h"

typedef struct { u16 f0; u16 f2; u32 f4; u32 f8; u32 fc; u32 f10; u8 f14[0x1c]; u8 f30[0x10]; } T;
typedef struct { u8 p0[4]; u8 *f4; } S;

extern S *WirelessDriver_GetWork(void);
extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern s32 func_ov013_021368bc(void);
extern s32 func_ov013_02136850(void);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern void MIi_CpuClear32(s32 v, void *dst, u32 n);
extern void MIi_CpuCopy32(void *src, void *dst, u32 n);
extern s32 func_ov013_0213614c(T *t, s32 n);

s32 func_ov013_02137154(s32 a, u32 b, s32 c, u32 d, u16 e, void *f)
{
    T t;
    u8 *s;
    s32 r;

    s = WirelessDriver_GetWork()->f4;
    r = WirelessDriver_CheckAllowedStates(2, 7, 8);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(s + 0x188, 2);
    DC_InvalidateRange(s + 0xc6, 2);
    if (*(u16 *)(s + 0x188) != 0 && *(u16 *)(s + 0xc6) != 1) {
        return 3;
    }
    DC_InvalidateRange(s + 0xc, 4);
    if (*(u32 *)(s + 0xc) == 1) {
        return 3;
    }
    if (c & 0x3f) {
        return 6;
    }
    if (e & 0x1f) {
        return 6;
    }
    DC_InvalidateRange(s + 0x9c, 2);
    if (*(u16 *)(s + 0x9c) == 0) {
        if (c < func_ov013_021368bc()) {
            return 6;
        }
        if (e < func_ov013_02136850()) {
            return 6;
        }
    }
    WirelessDriver_SetCommandCallback(0xe, a);
    MIi_CpuClear32(0, &t, 0x40);
    t.f0 = 0xe;
    t.f4 = b;
    t.f8 = (u32)c >> 1;
    t.fc = d;
    t.f10 = e;
    MIi_CpuClear32(0, t.f14, 0x1c);
    MIi_CpuCopy32(f, t.f30, 0x10);
    r = func_ov013_0213614c(&t, 0x40);
    if (r == 0) {
        r = 2;
    }
    return r;
}
