#include "types.h"
extern struct { u32 f0; u32 f4; } data_021301f4;
extern void Mem_FreeThunk(u32);
extern void FileEntry_Close(u32);
void MenuGraphics_ClearSubResourcePositionLoad(void)
{
    if (data_021301f4.f4 != 0) {
        Mem_FreeThunk(data_021301f4.f4);
        data_021301f4.f4 = 0;
    }
    if (data_021301f4.f0 == 0) return;
    FileEntry_Close(data_021301f4.f0);
    data_021301f4.f0 = 0;
}
