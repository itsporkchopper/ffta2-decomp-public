#include "types.h"

extern void func_0204c8d8(void *a, u32 b, s32 c, s32 d);

typedef struct {
    u8 pad[0x274];
    u8 a[0x400];
    u8 pad2[0x18];
    u8 f68c;
} S;

void func_02051d2c(S *s, s32 d)
{
    func_0204c8d8(&s->a[0], s->f68c, 0, d);
    func_0204c8d8((u8 *)s + 0x474, s->f68c, 0, d);
}
