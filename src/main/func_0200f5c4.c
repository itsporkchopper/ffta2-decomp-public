#include "types.h"
typedef struct { u32 *f0; } G;
extern G data_02120b20;
u32 func_0200f5c4(void) {
    return *data_02120b20.f0;
}
