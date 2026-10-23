#include "types.h"
typedef struct { u8 pad[2]; u16 f2; } S;
extern s32 func_0203a750(s32, s32);
s32 func_0203a760(S *s, s32 b) {
    return func_0203a750(s->f2, b);
}
