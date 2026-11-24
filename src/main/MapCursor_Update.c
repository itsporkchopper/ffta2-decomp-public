#include "types.h"
extern s32 Pad_GetHeld(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetPressed(void);
extern s32 Touch_GetFlags(void);
extern s32 Map_IsInitialized(void);
extern void MapCursor_PanView(u8 *self, s32 a);
extern void MapCursor_HandleTileInput(u8 *self, s32 a, s32 b, s32 c);
extern void MapCursor_ScrollViewIntoRange(u8 *self);
void MapCursor_Update(u8 *self) {
    s32 a = Pad_GetHeld();
    s32 b = Pad_GetRepeat();
    s32 c = Pad_GetPressed();
    s32 d = Touch_GetFlags();
    if (self[4] == 0) return;
    if (self[3] != 0) return;
    if (Map_IsInitialized() == 0 || self[0] == 0) return;
    if (self[0] == 3) {
        MapCursor_PanView(self, a);
    } else {
        if (self[0] != 4 && !((a & 0xf0) == 0 && d == 0)) {
            if (self[0] != 5) self[0] = 1;
            MapCursor_HandleTileInput(self, b, c, d);
        }
        if (self[0] == 1) MapCursor_ScrollViewIntoRange(self);
    }
    if (self[1] >= 0x29) self[1] = 0;
    else self[1] = self[1] + 1;
}
