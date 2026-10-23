#include "types.h"
typedef struct { u32 p0[7]; void (*f1c)(); } S;
extern s32 func_02097a24(void);
extern void func_020941b8();
s32 func_0209ecb8(S *s) {
 if (func_02097a24() != 0) { s->f1c = func_020941b8; return 0x15; }
 return 0x10;
}
