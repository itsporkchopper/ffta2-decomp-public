#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; u16 fc; u16 fe; } T;

extern void MI_CpuFill8(void *, u32, u32);
extern void UiWindow_GetOrCreateNumericWindow(u32, void *);

void ItemMenu_ShowHelpNumericWindow(u16 a, u16 b)
{
    T t;
    MI_CpuFill8(&t, 0, 0x10);
    t.f0 = 0;
    t.f4 = 0;
    t.f8 = 3;
    t.fc = a;
    t.fe = b;
    UiWindow_GetOrCreateNumericWindow(0, &t);
}
