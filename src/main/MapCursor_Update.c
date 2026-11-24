#include "types.h"
extern s32 Pad_GetHeld(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetPressed(void);
extern s32 Touch_GetFlags(void);
extern s32 Map_IsInitialized(void);
extern void MapCursor_PanView(u8 *self, s32 a);
extern void MapCursor_HandleTileInput(u8 *self, s32 a, s32 b, s32 c);
extern void MapCursor_ScrollViewIntoRange(u8 *self);
void MapCursor_Update(u8 *cursor) {
    s32 heldKeys = Pad_GetHeld();
    s32 repeatKeys = Pad_GetRepeat();
    s32 pressedKeys = Pad_GetPressed();
    s32 touchFlags = Touch_GetFlags();
    if (cursor[4] == 0) return;
    if (cursor[3] != 0) return;
    if (Map_IsInitialized() == 0 || cursor[0] == 0) return;
    if (cursor[0] == 3) {
        MapCursor_PanView(cursor, heldKeys);
    } else {
        if (cursor[0] != 4 && !((heldKeys & 0xf0) == 0 && touchFlags == 0)) {
            if (cursor[0] != 5) cursor[0] = 1;
            MapCursor_HandleTileInput(cursor, repeatKeys, pressedKeys, touchFlags);
        }
        if (cursor[0] == 1) MapCursor_ScrollViewIntoRange(cursor);
    }
    if (cursor[1] >= 0x29) cursor[1] = 0;
    else cursor[1] = cursor[1] + 1;
}
