#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; s16 x; s16 y; } B;

extern B *func_020b1888(void *p, u32 i);
extern void func_020b020c(B *b, u32 id, u32 z);

u32 func_ov007_02137410(u8 *p, void *l, u32 unused, u32 idx)
{
    u32 v = *(u8 *)(idx + *(u32 *)(p + 0x90));
    B *a = func_020b1888(l, 5);
    B *b;
    func_020b020c(a, (u16)(v + 0x1f40), 0);
    b = func_020b1888(l, 0x18);
    a->x = b->x;
    a->y = b->y;
    return 1;
}
