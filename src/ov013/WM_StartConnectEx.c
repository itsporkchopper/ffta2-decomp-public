#include "types.h"

typedef struct { u16 f0; u16 f2; void *f4; u8 f8[0x18]; u32 f20; u16 f24; u16 f26; } T;

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void DC_StoreRange(void *p, u32 n);
extern u8 *WMi_GetSystemWork(void);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void MI_CpuFill8(void *dst, s32 v, u32 n);
extern s32 WMi_SendCommandDirect(T *t, s32 n);

s32 WM_StartConnectEx(s32 a, u16 *p, void *src, u32 d, u16 e)
{
    T t;
    s32 r;
    u8 *q;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    if (p == 0) {
        return 6;
    }
    DC_StoreRange(p, *p * 2);
    q = WMi_GetSystemWork();
    *(u16 *)(q + 0x150) = 0;
    *(u32 *)(q + 0x14c) = 0;
    WMi_SetCallbackTable(0xc, a);
    t.f0 = 0xc;
    t.f4 = p;
    if (src != 0) {
        MI_CpuCopy8(src, t.f8, 0x18);
    } else {
        MI_CpuFill8(t.f8, 0, 0x18);
    }
    t.f20 = d;
    t.f26 = e;
    r = WMi_SendCommandDirect(&t, 0x28);
    if (r == 0) {
        r = 2;
    }
    return r;
}
