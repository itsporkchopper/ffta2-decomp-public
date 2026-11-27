#include "types.h"
extern struct { u32 f0; u32 f4; } gMenuGraphicsSubResourcePositionLoadState;
extern void Mem_FreeThunk(u32);
extern void FileEntry_Close(u32);
void MenuGraphics_ClearSubResourcePositionLoad(void)
{
    if (gMenuGraphicsSubResourcePositionLoadState.f4 != 0) {
        Mem_FreeThunk(gMenuGraphicsSubResourcePositionLoadState.f4);
        gMenuGraphicsSubResourcePositionLoadState.f4 = 0;
    }
    if (gMenuGraphicsSubResourcePositionLoadState.f0 == 0) return;
    FileEntry_Close(gMenuGraphicsSubResourcePositionLoadState.f0);
    gMenuGraphicsSubResourcePositionLoadState.f0 = 0;
}
