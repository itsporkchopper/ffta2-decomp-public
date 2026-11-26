#include "types.h"

typedef struct A {
    u8 pad[0x24];
    u8 o24[0x5c];
    u32 f80_0 : 5;
    u32 f80_5 : 1;
} A;

extern void *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);

void MenuWidget_SetTextRowChildVisibility(A *a, s32 b)
{
    a->f80_5 = (b == 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(a->o24, 0xb), b != 0);
}
