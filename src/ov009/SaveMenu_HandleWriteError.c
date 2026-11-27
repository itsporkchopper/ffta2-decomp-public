#include "types.h"

typedef struct {
    u8 pad[0x2c];
    u32 w2c;
} G;

extern G *gSaveMenu;
extern void Obj_CloseAndDestroy(u32 a, u32 b, u32 c);
extern void SaveMenu_ShowTerminalMessage(u32 a, u32 b);

void SaveMenu_HandleWriteError(u32 a, u32 b)
{
    Obj_CloseAndDestroy(a, b, 0);
    gSaveMenu->w2c = 0;
    SaveMenu_ShowTerminalMessage(a, 0x90a7);
}
