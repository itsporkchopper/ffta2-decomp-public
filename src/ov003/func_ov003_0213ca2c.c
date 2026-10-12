#include "types.h"
typedef struct { u8 pad[0x1bc]; } St;
extern u8 *data_ov003_0213f0a0;
extern s16 func_ov003_0213c98c(s32 x, s32 y);
void func_ov003_0213ca2c(void) {
    s32 *o = *(s32 **)(data_ov003_0213f0a0 + 0x1bc);
    s32 x = o[1];
    s32 y = o[2];
    *(s16 *)(data_ov003_0213f0a0 + 0x100) = func_ov003_0213c98c(x / 4096, y / 4096);
    *(s16 *)(data_ov003_0213f0a0 + 0x102) = *(s16 *)(data_ov003_0213f0a0 + 0x100);
}
