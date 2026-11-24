#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gGraphicsHeapUsedLists[];
extern u32 Scene_GetCurrentId(void);
extern void func_02086220(u32);
void func_020a1734(u32 i) {
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    func_02086220(gGraphicsHeapUsedLists[i].a);
}
