#include "types.h"
typedef struct { u32 a; u32 b; u8 c; u8 pad[3]; } E;
extern E data_02120860[];
void func_0200a558(u32 i) {
    E *e = &data_02120860[i];
    e->c++;
}
