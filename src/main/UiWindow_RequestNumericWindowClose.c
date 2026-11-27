#include "types.h"
void UiWindow_RequestNumericWindowClose(u8 *o) {
    if (o == 0) return;
    *(u32 *)(o + 0xc4) &= ~1;
    *(u32 *)(o + 0xc4) |= 1;
}
