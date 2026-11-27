#include "types.h"
typedef struct { u8 pad[0xdc]; u32 fdc; } O;
extern void *UiElement_FindById(void *p, u32 id);
extern u32 func_02099f0c(void);
extern void UiElement_SetDrawCallback(void *a, void *fn, void *o, s32 n);
extern void UiObj_DrawPairedRectList();
void UiObj_InstallPairedRectListDrawCallback(O *o)
{
    void *r = UiElement_FindById((u8 *)o + 0x24, 0x22);
    o->fdc = func_02099f0c();
    UiElement_SetDrawCallback(r, UiObj_DrawPairedRectList, o, 2);
}
