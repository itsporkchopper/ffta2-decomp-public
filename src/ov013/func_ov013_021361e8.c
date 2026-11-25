#include "types.h"

typedef struct {
    u8 pad[4];
    u16 *f4;
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

extern s32 WMi_CheckInitialized(void);
extern void DC_InvalidateRange(void *p, u32 n);
extern G gWirelessDriverState;

s32 func_ov013_021361e8(void)
{
    s32 r = WMi_CheckInitialized();
    if (r != 0) return r;
    DC_InvalidateRange(gWirelessDriverState.p->f4, 2);
    return (*gWirelessDriverState.p->f4 <= 1) ? 3 : 0;
}
