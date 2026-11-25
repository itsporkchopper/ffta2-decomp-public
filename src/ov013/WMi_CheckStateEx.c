#include "types.h"

typedef char *va_list;
#define va_start(ap, p) ((ap) = (va_list)(((u32)&(p)) & ~3) + 4)
#define va_arg(ap, t) (*(t *)(((ap) += 4) - 4))

typedef struct {
    u8 pad[4];
    u16 *f4;
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

extern s32 func_ov013_021361cc(void);
extern void DC_InvalidateRange(void *p, u32 n);
extern G gWirelessDriverState;

s32 WirelessDriver_CheckAllowedStates(u32 n, ...)
{
    s32 r;
    u16 h;
    va_list ap;
    r = func_ov013_021361cc();
    if (r != 0) return r;
    DC_InvalidateRange(gWirelessDriverState.p->f4, 2);
    h = *gWirelessDriverState.p->f4;
    va_start(ap, n);
    r = 3;
    if (n == 0) return r;
    do {
        if (va_arg(ap, u32) == h) r = 0;
    } while (--n != 0);
    return r;
}
