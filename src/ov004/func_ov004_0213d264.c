#include "types.h"

extern u8 gAuction[];
extern void func_020caa18(void *);

void func_ov004_0213d264(void)
{
    func_020caa18(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00);
}
