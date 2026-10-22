#include "types.h"
typedef struct S { u8 pad[0x24]; s32 f24_0 : 1; u8 pad2[0x18]; s32 f40; } S;
extern u8 data_021246a8[];
extern void func_0201b350(s32 a);
extern void func_0201a804(void *l, void *c);
void func_0201bd6c(S *s)
{
    func_0201b350(s->f40);
    func_0201a804(data_021246a8, s);
    s->f24_0 = 0;
}
