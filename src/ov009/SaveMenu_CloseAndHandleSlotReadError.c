#include "types.h"

typedef struct {
    u32 w0;
    u8 pad[0x28 - 4];
} E;

typedef struct {
    u8 pad[0x2c];
    u32 w2c;
    u8 pad30[0x1ec - 0x30];
    E e[1];
} G;

extern G *gSaveMenu;
extern void Obj_CloseAndDestroy(u32 a, u32 b, u32 c);
extern void SaveMenu_ShowTerminalMessage(u32 a, u32 b);
extern void Text_SetPrimaryArgument(u32 a);
extern void SaveMenu_ShowMessageAndWait(u32 a, u32 b);

void SaveMenu_CloseAndHandleSlotReadError(u32 a, u32 b, s32 idx, u32 flag)
{
    Obj_CloseAndDestroy(a, b, 0);
    if (flag != 0) {
        SaveMenu_ShowTerminalMessage(a, 0x90ab);
    }
    gSaveMenu->w2c = 0;
    Text_SetPrimaryArgument(idx + 1);
    SaveMenu_ShowMessageAndWait(a, 0xcb83);
    gSaveMenu->e[idx].w0 = 0;
}
