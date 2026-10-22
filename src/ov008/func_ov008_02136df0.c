#include "types.h"

typedef struct {
    u8 pad[0x1b8];
    u8 bits[0x40];
} P;
typedef struct { u32 a; P *p; } G;
extern G data_ov008_02139b40;
extern u32 func_020f2058(u32 i);
extern u16 *func_020cb648(u32 i);

static inline void setb(u8 *b, u32 id)
{
    u32 k = id - 0x1af;
    u8 *c = b + (k >> 3);
    *c = *c | (1 << (k & 7));
}
void func_ov008_02136df0(void)
{
    u16 i;
    u16 *r;
    i = 0;
    goto cond;
body:
    if (func_020f2058(i) == 0) {
        r = func_020cb648(i);
        if (r[0] != 0) setb(data_ov008_02139b40.p->bits, r[0]);
        if (r[1] != 0) setb(data_ov008_02139b40.p->bits, r[1]);
        if (r[2] != 0) setb(data_ov008_02139b40.p->bits, r[2]);
    }
    i++;
cond:
    if (i < 0x19c) goto body;
}
