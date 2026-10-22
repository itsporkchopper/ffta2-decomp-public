#include "types.h"
typedef struct { u8 pad[0x20]; u32 w20; u32 w24; u32 w28; u32 w2c; u32 w30; u32 w34; u32 w38; } F;
u32 func_0200b998(F *f) {
    f->w24 = f->w30;
    f->w2c = f->w30;
    f->w28 = f->w34;
    f->w20 = f->w38;
    return 0;
}
