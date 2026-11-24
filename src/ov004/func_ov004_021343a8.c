#include "types.h"

typedef struct { u32 a; u8 *p; } G;
extern G gAuction;

typedef struct { s8 v; u8 pad[7]; } E;

E *func_ov004_021343a8(void)
{
    u8 *b = gAuction.p;
    int i = 0;
    goto cond;
body:
    if (((E *)(b + 0x4c))[i].v == 0) return &((E *)(b + 0x4c))[i];
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
