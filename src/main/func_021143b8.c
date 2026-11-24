#include "types.h"
extern u8 gResourceHeaps[];
extern u8 gResourceHeapEntryPools[];
extern u32 gResourceHeapIds[];
extern void func_02086284(void *, void *);
void func_021143b8(u32 a)
{
    u32 off = a * 0x14;
    func_02086284(gResourceHeaps + off, gResourceHeapEntryPools);
    *(u32 *)((u8 *)gResourceHeapIds + off) = a;
}
