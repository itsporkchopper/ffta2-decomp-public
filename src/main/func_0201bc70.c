#include "types.h"
typedef struct S { u8 pad[0x24]; s32 f24_0 : 1; } S;
extern void func_0201bcf8(S *s);
void func_0201bc70(S *s)
{
    if (!s->f24_0) return;
    func_0201bcf8(s);
}
