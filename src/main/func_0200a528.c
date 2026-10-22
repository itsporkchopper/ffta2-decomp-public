#include "types.h"
typedef struct { u32 a; u32 b; u8 c; u8 pad[3]; } E;
extern E data_02120860[];
void func_0200a528(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        data_02120860[i].a = 0;
        data_02120860[i].b = 0;
        data_02120860[i].c = 0;
    }
}
