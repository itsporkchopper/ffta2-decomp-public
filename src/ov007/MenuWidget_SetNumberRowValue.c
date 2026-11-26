#include "types.h"

extern void *UiElement_FindById(void *, int);
extern void UiNumber_UpdateDigitImages(void *, int, int, int, u32);

void MenuWidget_SetNumberRowValue(u8 *a, u32 b)
{
    if (a == 0) {
        return;
    }
    if (a[0x7c] != 7) {
        return;
    }
    a[0x84] = b;
    UiNumber_UpdateDigitImages(UiElement_FindById(a + 0x24, 6), 0xc, 1, 0, b);
}
