#include "types.h"
typedef struct { u8 pad[0x2c8]; void *f2c8; } S;
extern void func_02009594(void *, s32, s32);
void func_0203a770(S *s, s32 n) {
    func_02009594(s->f2c8, 0, n * 4);
}
