#include "types.h"
typedef struct { u32 pad[10]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; } G;
extern G data_0212eed0;
void func_02091b88(u32 v) { data_0212eed0.b4 = v; }
