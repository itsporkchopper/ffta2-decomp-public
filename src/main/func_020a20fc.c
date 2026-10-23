#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f0dc[];
extern u8 data_0212f054[];

extern void func_02086284(E *, void *);
void func_020a20fc(u32 i) {
    func_02086284(&data_0212f0dc[i], data_0212f054);
}
