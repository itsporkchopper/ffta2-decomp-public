#include "types.h"
extern struct { u32 *a; } data_0212f048;
extern u8 gHeapEntryPools[];
extern void func_02086284(u32 *, void *);
void func_020a2398(void) {
    func_02086284(data_0212f048.a, gHeapEntryPools);
}
