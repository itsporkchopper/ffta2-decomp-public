#include "types.h"
extern s32 data_0211d2ac;
extern u8 data_0213028c[];
extern u32 func_0200467c(void);
extern void func_02009650(void *, u32, u32);
void func_020af614(void)
{
    if (data_0211d2ac == -1) {
        return;
    }
    func_02009650(data_0213028c, func_0200467c() + 0x140, 0x100);
}
