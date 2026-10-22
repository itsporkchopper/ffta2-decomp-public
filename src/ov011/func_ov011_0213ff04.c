#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad[5];
} S;

extern void func_02009594(void *, s32, s32);
extern s32 func_020e007c(s32, u32, void *);

s32 func_ov011_0213ff04(u32 a) {
    S s;
    func_02009594(&s, 0, 8);
    s.b2 = 2;
    return func_020e007c(0, a, &s);
}
