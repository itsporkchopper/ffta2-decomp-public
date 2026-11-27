#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } data_02131b60;
extern void MenuWidget_AssignEligibleTextContentOrder(u32);
void MenuWidget_AssignEligibleTextContentOrderIfListGateClear(u32 x)
{
    if (data_02131b60.f4 != 0) {
        return;
    }
    MenuWidget_AssignEligibleTextContentOrder(x);
}
