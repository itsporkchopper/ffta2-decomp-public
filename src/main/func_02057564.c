#include "types.h"
extern s8 data_02129a68[];
extern void Wireless_BuildSendPacket(void);
void func_02057564(void)
{
    if (data_02129a68[1] == 0) return;
    Wireless_BuildSendPacket();
}
