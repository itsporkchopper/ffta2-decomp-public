#include "types.h"
extern struct { u32 pad[2]; s32 f8; } data_0211d2ac;
extern u8 data_0213038c[];
extern u32 func_0200467c(void);
extern void func_02009650(void *, u32, u32);
void func_020af528(void)
{
    if (data_0211d2ac.f8 == -1) {
        return;
    }
    func_02009650(data_0213038c, func_0200467c() + 0x80, 0x180);
}
