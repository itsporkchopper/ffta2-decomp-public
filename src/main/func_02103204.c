#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 b; } G;
typedef struct { u8 pad[0xe0]; s32 h; void *t; } O;
extern void func_0201dcb8(void *a);
extern void func_0203c288(s32 h);
extern G *func_020672ec(void);
void func_02103204(O *o)
{
    s32 h;
    func_0201dcb8(o->t);
    h = o->h;
    if (h == -1 && h == 0) {} else func_0203c288(h);
    func_020672ec()->b--;
}
