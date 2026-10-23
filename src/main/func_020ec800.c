#include "types.h"
typedef struct { u8 pad[8]; u32 f8; } Tk;
typedef struct { Tk *f0, *f4, *f8; } G;
extern G data_02131b50;
extern Tk *func_0201db30(u32, void *, u32, u32);
extern void func_020ec7d4(void);
void func_020ec800(u32 a, u32 b)
{
    data_02131b50.f0 = func_0201db30(5, func_020ec7d4, 0x2000, 0xa9);
    data_02131b50.f0->f8 = (a != 0 ? 1 : 0) | (b != 0 ? 2 : 0);
}
