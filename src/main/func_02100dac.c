#include "types.h"
typedef struct { u16 a; u8 b; u8 c; u32 f4; void *f8; u32 fc; } L;
typedef struct { u8 f0; u8 pad[7]; u32 f8; } G;
extern u8 data_02131ce0;
extern void func_020b1cfc(s32, s32, void *, void *);
extern void func_02100ad8(void);
void func_02100dac(u16 a, u8 *b)
{
    L l;
    u32 n;
    if (((G *)&data_02131ce0)->f8 != 0) return;
    l.a = a;
    l.b = data_02131ce0;
    n = b[0x20];
    if (n > 0x63) n = 0x63;
    l.c = n;
    l.f8 = &l;
    data_02131ce0 = 0;
    func_020b1cfc(0, 0x94, func_02100ad8, &l.f4);
}
