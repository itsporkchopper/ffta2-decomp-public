#include "types.h"

extern void *UiElement_FindById(void *, int);
extern void UiImage_SetTextureRectIndex(void *, int);

void MenuWidget_UpdateNumberRowImage(u8 *a, u32 b)
{
    if (a == 0) {
        return;
    }
    if (a[0x7c] != 7) {
        return;
    }
    a[0x85] = b;
    UiImage_SetTextureRectIndex(UiElement_FindById(a + 0x24, 5), (u8)(b + 0x20));
}
