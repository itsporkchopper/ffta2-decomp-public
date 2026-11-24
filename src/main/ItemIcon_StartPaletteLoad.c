#include "types.h"
typedef struct { void *f0; u32 f4; void *f8; u32 fc; } E;
typedef struct { u8 pad[0x10]; void *f10; } O;
extern E gItemIconPaletteLoadSlot;
extern char gItemIconPalettePath[];
extern O *UiResource_LoadFileByMode(void *name, u32 b, u32 c);
void ItemIcon_StartPaletteLoad(u32 a)
{
    E *e = &gItemIconPaletteLoadSlot;
    O *o;
    if (e->f0 != 0 || e->f8 != 0) return;
    o = UiResource_LoadFileByMode(gItemIconPalettePath, a, 1);
    e->f0 = o;
    e->f8 = o->f10;
    e->fc = 1;
}
