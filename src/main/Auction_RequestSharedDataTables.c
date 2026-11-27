#include "types.h"
extern void SystemData_LoadTable(s32, s32);
void Auction_RequestSharedDataTables(void)
{
    SystemData_LoadTable(0x1b, -1);
    SystemData_LoadTable(0x1c, -1);
    SystemData_LoadTable(0x1d, -1);
    SystemData_LoadTable(0x1e, -1);
    SystemData_LoadTable(0x1f, -1);
    SystemData_LoadTable(0x21, -1);
    SystemData_LoadTable(0x22, -1);
}
