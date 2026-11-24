#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f138[];
extern u32 Scene_GetCurrentId(void);
extern void func_02086220(u32);
void func_020a1734(u32 i) {
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    func_02086220(data_0212f138[i].a);
}
