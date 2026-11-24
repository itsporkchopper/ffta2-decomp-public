#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f12c[];
extern u8 data_0212f054[];
extern u32 Scene_GetCurrentId(void);
extern void func_02086284(E *, void *);
void func_020a16c8(u32 i) {
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    func_02086284(&data_0212f12c[i], data_0212f054);
}
