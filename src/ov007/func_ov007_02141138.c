#include "types.h"

extern BOOL func_020e5540(void);
extern void func_020e5560(u32 a);

void func_ov007_02141138(u8 *p)
{
    if (*(u32 *)(p + 0x728) == 0) {
        return;
    }
    if (func_020e5540() == 0) {
        return;
    }
    func_020e5560(*(u32 *)(p + 0x728));
    *(u32 *)(p + 0x728) = 0;
}
