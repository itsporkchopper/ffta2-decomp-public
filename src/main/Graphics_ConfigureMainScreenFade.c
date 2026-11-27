#include "types.h"

typedef struct {
    u32 flags;
    u32 mode;
    u8 vol;
    u8 p9;
    u16 fa;
    u8 fc;
} A;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 Graphics_ConfigureScreenFadeFromDescriptor(A *a);

s32 Graphics_ConfigureMainScreenFade(u32 mode, u8 vol, u16 fa)
{
    A a;
    MI_CpuFill8(&a, 0, 0x10);
    a.flags = 1;
    a.mode = mode;
    a.vol = vol;
    a.fa = fa;
    a.fc = 1;
    return Graphics_ConfigureScreenFadeFromDescriptor(&a);
}
