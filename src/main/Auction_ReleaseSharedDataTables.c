#include "types.h"
extern void SystemData_FreeTable(s32);
void Auction_ReleaseSharedDataTables(void)
{
    SystemData_FreeTable(0x1b);
    SystemData_FreeTable(0x1c);
    SystemData_FreeTable(0x1d);
    SystemData_FreeTable(0x1e);
    SystemData_FreeTable(0x1f);
    SystemData_FreeTable(0x21);
    SystemData_FreeTable(0x22);
}
