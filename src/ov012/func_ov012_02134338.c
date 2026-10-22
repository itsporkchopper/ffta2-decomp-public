#include "types.h"

typedef struct { s32 z; u32 a; u32 b; } B;

extern void func_ov012_021341d8(void);
extern u32 func_020b1cfc(s32, s32, void *, void *);

u32 func_ov012_02134338(u32 a, u32 b) {
    B s;
    s.a = a;
    s.b = b;
    return func_020b1cfc(0, 0x88, func_ov012_021341d8, &s);
}
