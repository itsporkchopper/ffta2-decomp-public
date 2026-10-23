#include "types.h"

typedef struct { u32 a; u8 b; } G;
extern G data_02128f24;

void func_02037604(u8 v) {
    data_02128f24.a = 1;
    data_02128f24.b = v;
}
