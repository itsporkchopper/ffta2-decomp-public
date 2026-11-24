#include "types.h"

extern u8 gAuction[];
extern void HitRects_Unregister(void *);

void func_ov004_0213d264(void)
{
    HitRects_Unregister(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00);
}
