#include "types.h"

typedef struct H { void *p; } H;
typedef struct S { u8 pad0[2]; u8 b2 : 1; u8 b2b : 1; u8 b2c : 1; u8 pad3 : 5; u8 c3 : 1; u8 pad[0x23c - 4]; s32 f23c; } S;
extern S *gEfxCurrentResourceGroup;
extern H *data_02128b84;
extern void Mem_FreeAny(void *p);
extern void func_0202f464(void);

void func_0202f3f4(void)
{
    S *s = gEfxCurrentResourceGroup;
    if (s->c3) {
        if (!s->b2c && s->f23c != 0) Mem_FreeAny((void *)s->f23c);
        gEfxCurrentResourceGroup->f23c = 0;
    } else {
        func_0202f464();
    }
    Mem_FreeAny(data_02128b84->p);
}
