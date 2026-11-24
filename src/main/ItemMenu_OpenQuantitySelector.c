#include "types.h"
#pragma opt_propagation off
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *f18; u8 b1c; } G;
extern G data_02132410;
extern void *UiObj_Create(void *p, s32 size, void *fn, void *src);
extern void ItemMenu_HandleQuantitySelectorEvent(void);
typedef struct { u32 x; u32 a; u32 b; } S;
void ItemMenu_OpenQuantitySelector(u32 a, u32 b)
{
    S s; G *g; u32 z;
    z = 0;
    g = &data_02132410;
    s.a = a;
    s.b = b;
    g->b1c = z;
    data_02132410.f18 = UiObj_Create((void *)z, 0x1c4, ItemMenu_HandleQuantitySelectorEvent, &s);
}
