#include "types.h"
extern struct { u32 pad[2]; s32 f8; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern u8 gMenuGraphicsUpperSubDisplayTextTilemapBackup[];
extern u32 G2S_GetBG0ScrPtr(void);
extern void MI_CpuCopy8(void *, u32, u32);
void MenuGraphics_UploadUpperSubDisplayTextTilemap(void)
{
    if (gMenuGraphicsLowerSubDisplayTextObjectId.f8 == -1) {
        return;
    }
    MI_CpuCopy8(gMenuGraphicsUpperSubDisplayTextTilemapBackup, G2S_GetBG0ScrPtr() + 0x80, 0x180);
}
