#include "types.h"

typedef struct ClanPubScrollInputAccess {
    u8 pad0[0xa8];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 scrollInputBlocked : 1;
} ClanPubScrollInputAccess;

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern void MenuGraphics_RequestUnitStripScroll(u32 a);

void ClanPub_HandleUnitScrollInput(ClanPubScrollInputAccess *window)
{
    u32 pressedKeys, repeatedKeys, scrollCommand;
    if (window->scrollInputBlocked != 0) {
        return;
    }
    pressedKeys = Pad_GetPressed();
    repeatedKeys = Pad_GetRepeat();
    if (pressedKeys & 0x200) {
        scrollCommand = 1;
    } else if (pressedKeys & 0x100) {
        scrollCommand = 2;
    } else if (repeatedKeys & 0x200) {
        scrollCommand = 3;
    } else if (repeatedKeys & 0x100) {
        scrollCommand = 4;
    } else {
        return;
    }
    window->b3 = 0;
    MenuGraphics_RequestUnitStripScroll(scrollCommand);
}
