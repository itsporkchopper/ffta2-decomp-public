#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E data_0212f134[];
extern u32 func_0201f53c(void);
extern void func_02086220(u32);
void func_020a1700(u32 i) {
    if (func_0201f53c() == 9 && i == 1) {
        i = 8;
    }
    func_02086220(data_0212f134[i].a);
}
