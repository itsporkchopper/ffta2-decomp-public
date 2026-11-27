#include "types.h"

typedef struct {
    u8 pad[0x9c];
    s32 f9c;
    s32 fa0;
} S;

extern u16 Pad_GetPressed(void);
extern u16 Pad_GetRepeat(void);
extern void MenuWidget_MapTouchHitToPadInput(s32, u16 *, u16 *, s32);
extern u32 MenuWidget_GetPreviousGridEntryId(s32);
extern u32 MenuWidget_GetNextGridEntryId(s32);
extern u32 MenuWidget_GetStoredGridEntryId(s32);
extern u32 MenuWidget_GetCurrentGridCellEntryId(s32);
extern u32 MenuWidget_GetEntryGridOrder(u32);

u32 MenuWidget_ReadGridEntryCycleInput(S *s)
{
    u16 a[2];
    u32 r6;
    u32 x;
    s32 t;
    s32 r7;
    s32 r4;
    u32 r5;
    a[1] = Pad_GetPressed();
    a[0] = Pad_GetRepeat();
    r7 = 0;
    r4 = r7;
    MenuWidget_MapTouchHitToPadInput(s->f9c, &a[1], &a[0], 0x100);
    if (a[0] & 0x200) {
        r5 = MenuWidget_GetPreviousGridEntryId(s->fa0);
        r7 = 1;
    } else if (a[0] & 0x100) {
        r5 = MenuWidget_GetNextGridEntryId(s->fa0);
    } else {
        return 0xffff;
    }
    r6 = MenuWidget_GetStoredGridEntryId(s->fa0);
    if (r5 == r6) {
        t = MenuWidget_GetCurrentGridCellEntryId(s->fa0);
        if (t == r6) return 0xffff;
    }
    r6 = MenuWidget_GetEntryGridOrder(r6);
    x = MenuWidget_GetEntryGridOrder(r5);
    if (x != 0xffff) {
        if (r7 != 0) {
            if (x > r6) {
                if (a[1] & 0x200) r4 = 1;
            } else {
                r4 = 1;
            }
        } else {
            if (x < r6) {
                if (a[1] & 0x100) r4 = 1;
            } else {
                r4 = t = 1;
            }
        }
    }
    if (r4 == 0) r5 = 0xffff;
    return r5;
}
