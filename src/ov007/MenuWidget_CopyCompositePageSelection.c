#include "types.h"
extern u8 MenuWidget_GetContentStringColumnBaseIndex(u32 a);
void MenuWidget_CopyCompositePageSelection(u8 *a, u8 *b)
{
    if (a == 0 || b == 0) return;
    b[0] = a[0x88];
    b[1] = MenuWidget_GetContentStringColumnBaseIndex(*(u32 *)(a + 0xec));
}
