#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;

typedef struct {
    u8 pad0[0x10];
    s8 active;
    u8 pad11[7];
    struct { s8 used; u8 pad[15]; } slot[16];
} E;


int func_ov004_02137c34(void)
{
    int i;
    u8 *base;
    int j;
    E *e;
    base = data_ov004_0213e0c8.p + 0x114;
    i = 0;
    goto cond;
body:
    e = (E *)(base + i * 0x118);
    if (e->active != 0) {
        j = 0;
        goto jc;
jb:
        if (e->slot[j].used != 0) return 1;
        j++;
jc:
        if (j < 16) goto jb;
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
