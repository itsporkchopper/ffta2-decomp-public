#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; u32 f2c; u32 f3c; u32 f40; } gResourceHeaps;
extern u8 data_02132eb4[];
extern u8 data_02132f6c[];
extern u8 data_02132f70[];
extern void DList_FreeAllToPool(void *, void *);
void func_02114560(void)
{
    DList_FreeAllToPool(data_02132f6c, data_02132eb4);
    DList_FreeAllToPool(data_02132f70, data_02132eb4);
    gResourceHeaps.f28 = 0;
    gResourceHeaps.f2c = 0;
}
