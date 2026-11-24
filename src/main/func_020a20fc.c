#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern void func_02086284(E *, void *);
void func_020a20fc(u32 i) {
    func_02086284(&gSubBgCharacterHeaps[i], gHeapEntryPools);
}
