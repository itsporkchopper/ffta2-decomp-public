#include "types.h"

extern void UiObj_Create(int, int, void *, void *);
extern void MenuWidget_HandleNumberRowMessage(void);

void MenuWidget_CreateNumberRow(u8 a, u8 b)
{
    struct { u32 x; u8 *p; u32 y; } s;
    u8 buf[4];
    buf[0] = a;
    buf[1] = b;
    s.p = buf;
    UiObj_Create(0, 0x1cc, MenuWidget_HandleNumberRowMessage, &s);
}
