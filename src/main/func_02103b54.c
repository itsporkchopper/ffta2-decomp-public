#include "types.h"
typedef struct { u8 pad[8]; void *o; } T;
typedef struct { u8 pad[0x10c]; s32 f10c; T *f110; T *f114; } S;
extern void func_02009594(void *p, s32 v, s32 n);
extern T *func_0201db30(s32 a, void *fn, s32 b, s32 c);
extern void func_021036b0(void *);
extern void func_02103b04(void *);
void func_02103b54(S *s)
{
    func_02009594(s, 0, 0x118);
    s->f10c = -1;
    s->f114 = func_0201db30(6, func_021036b0, 0x1000, 0xa9);
    s->f114->o = s;
    s->f110 = func_0201db30(6, func_02103b04, 0, 0xb5);
    s->f110->o = s;
}
