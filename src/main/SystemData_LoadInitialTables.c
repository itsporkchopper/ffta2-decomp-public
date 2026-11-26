#include "types.h"
extern u32 gSystemDataArchiveIndex;
extern u8 gSystemDataRomIndexPath[];
extern u32 UiResource_LoadFileByMode(u8 *a, s32 b, s32 c);
extern void SystemData_LoadTable(s32 a, s32 b);
void SystemData_LoadInitialTables(void)
{
    gSystemDataArchiveIndex = UiResource_LoadFileByMode(gSystemDataRomIndexPath, 7, 0);
    SystemData_LoadTable(0, -1);
    SystemData_LoadTable(1, -1);
    SystemData_LoadTable(0x10, -1);
    SystemData_LoadTable(0x11, -1);
    SystemData_LoadTable(0x12, -1);
    SystemData_LoadTable(4, -1);
    SystemData_LoadTable(6, -1);
    SystemData_LoadTable(7, -1);
    SystemData_LoadTable(0x24, -1);
    SystemData_LoadTable(0x18, -1);
    SystemData_LoadTable(0x13, -1);
    SystemData_LoadTable(0x20, -1);
}
