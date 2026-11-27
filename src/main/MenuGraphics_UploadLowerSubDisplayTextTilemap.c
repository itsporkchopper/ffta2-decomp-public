#include "types.h"
extern s32 gMenuGraphicsLowerSubDisplayTextObjectId;
extern u8 gMenuGraphicsLowerSubDisplayTextTilemapBackup[];
extern u32 G2S_GetBG0ScrPtr(void);
extern void MI_CpuCopy8(void *, u32, u32);
void MenuGraphics_UploadLowerSubDisplayTextTilemap(void)
{
    if (gMenuGraphicsLowerSubDisplayTextObjectId == -1) {
        return;
    }
    MI_CpuCopy8(gMenuGraphicsLowerSubDisplayTextTilemapBackup, G2S_GetBG0ScrPtr() + 0x140, 0x100);
}
