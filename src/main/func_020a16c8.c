#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gHeaps[];
extern u8 gHeapEntryPools[];
extern u32 Scene_GetCurrentId(void);
extern void func_02086284(E *, void *);
void func_020a16c8(u32 i) {
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    func_02086284(&gHeaps[i], gHeapEntryPools);
}
