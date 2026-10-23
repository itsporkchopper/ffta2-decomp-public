#include "types.h"
extern struct { u8 pad[0x1b0]; s32 f1b0; } data_02130510;
s32 func_020adbe4(void) {
    return data_02130510.f1b0;
}
