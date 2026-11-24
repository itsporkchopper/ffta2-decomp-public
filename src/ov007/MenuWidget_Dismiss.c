#include "types.h"
extern s32 MenuWidget_IsClosed(u8 *o);
extern void MenuWidget_Destroy(u8 *o);
extern void MenuWidget_CloseTree(u8 *o);
void MenuWidget_Dismiss(u8 *o)
{
    if (o == 0) return;
    if (MenuWidget_IsClosed(o) != 0) {
        MenuWidget_Destroy(o);
        return;
    }
    MenuWidget_CloseTree(o);
    *(u32 *)(o + 0x80) |= 0x10;
}
