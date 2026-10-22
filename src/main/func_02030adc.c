#include "types.h"
extern void func_02030b1c(void *p, s32 q);
typedef struct { u16 id; u16 pad; u32 v; } M;
extern u32 data_027e1368;
void func_02030adc(M *m, s32 q)
{
    u32 v = m->v;
    u32 *p = &data_027e1368;
    *p = v;
    switch (m->id) {
    case 0x100:
        func_02030b1c(m, q);
        break;
    case 0x101:
    case 0x102:
    case 0x103:
        break;
    }
}
