#include "types.h"

typedef struct { u32 a; u8 *p; } G;
extern G gAuction;
extern void func_02101ea8(void *, int);
extern void func_02102954(void *, int);
extern void func_0201f188(void *);

void func_ov004_021342a0(void)
{
    if (gAuction.p == 0) return;
    func_02101ea8(gAuction.p + 0x28, 1);
    func_02102954(gAuction.p, 1);
    func_0201f188(gAuction.p);
    gAuction.p = 0;
}
