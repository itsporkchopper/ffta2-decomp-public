#include "types.h"
typedef struct { u32 f0; s16 f4; u8 pad[6]; s8 fc; } S;
extern void func_02009594(void *, s32, s32);
void func_0203a21c(S *s, u32 a, s32 b, s32 c) {
    func_02009594(s, 0, 0x10);
    s->f0 = a;
    s->f4 = b;
    s->fc = c;
}
