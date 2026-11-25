#include "types.h"

typedef struct { u8 p0[4]; u8 *f4; } S;

extern S *WirelessDriver_GetWork(void);
extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern void DC_StoreRange(void *p, u32 n);
extern s32 WirelessDriver_SendCommand(s32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);

s32 func_ov013_0213732c(u32 a, u32 b, u32 c, u32 d, u16 e, u16 f, u16 g)
{
    s32 ok;
    s32 r;
    u8 *s;

    ok = 1;
    s = WirelessDriver_GetWork()->f4;
    r = WirelessDriver_CheckAllowedStates(2, 9, 10);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(s + 0x3c, 2);
    DC_InvalidateRange(s + 0x188, 2);
    if (*(u16 *)(s + 0x188) == 0) {
        DC_InvalidateRange(s + 0x182, 2);
        ok = *(u16 *)(s + 0x182);
        DC_InvalidateRange(s + 0x86, 2);
    }
    if (c == 0) {
        return 6;
    }
    if (ok == 0) {
        return 7;
    }
    DC_InvalidateRange(s + 0x7c, 2);
    if (c == *(u32 *)(s + 0x7c)) {
        return 6;
    }
    if (d > 0x200) {
        return 6;
    }
    if (d == 0) {
        return 6;
    }
    DC_StoreRange((void *)c, d);
    r = WirelessDriver_SendCommand(0xf, 7, c, d, e, f, g, a, b);
    if (r == 0) {
        r = 2;
    }
    return r;
}
