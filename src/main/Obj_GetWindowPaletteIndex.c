#include "types.h"
extern s32 Text_GetWindowPaletteOverride(void);
extern s32 Scene_GetCurrentId(void);
extern s32 Scene_GetSubmode(void);
s32 Obj_GetWindowPaletteIndex(void){ s32 windowPaletteOverride = Text_GetWindowPaletteOverride(); if (windowPaletteOverride == -1) { if ((Scene_GetCurrentId() == 2 && Scene_GetSubmode() == 0) || Scene_GetCurrentId() == 3) return 0; return 1; } return (u8)windowPaletteOverride; }
