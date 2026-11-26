#include "types.h"
extern u32 func_020e5540(u32 a);
extern void func_020e5560(u32 a);
void MenuWidget_PollAndReleaseHostMessageRequest(u8 *a)
{
    if (*(u32 *)(a + 0x88) == 0) return;
    if (func_020e5540(*(u32 *)(a + 0x88)) == 0) return;
    func_020e5560(*(u32 *)(a + 0x88));
    *(u32 *)(a + 0x88) = 0;
}
