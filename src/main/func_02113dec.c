#include "types.h"
typedef struct { u8 pad[0x48]; u16 h48; u8 b4a; u8 b4b; } T;
extern T *func_02083348(void);
void func_02113dec(void)
{
    T *p = func_02083348();
    if (++p->b4b < 0x3c) return;
    p->b4b = 0;
    if (++p->b4a < 0x3c) return;
    p->b4a = 0;
    p->h48++;
    if (p->h48 < 0x3e8) return;
    p->h48 = 0x3e7;
    p->b4a = 0x3b;
    p->b4b = 0x3b;
}
