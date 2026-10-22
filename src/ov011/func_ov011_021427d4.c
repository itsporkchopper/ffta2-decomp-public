#include "types.h"

typedef struct {
    u8 pad0[0x144];
    s8 b144;
    s8 b145;
} G;

extern G data_ov011_02143ca8;

s32 func_ov011_021427d4(void) {
    return data_ov011_02143ca8.b144;
}
