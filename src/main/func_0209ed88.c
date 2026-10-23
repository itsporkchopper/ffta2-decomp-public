#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 func_02094160(u32 a);
extern void func_0206e718(s32 o, u32 b);
s32 func_0209ed88(void *s, u8 *a) {
 u32 f; if (a[3] != 0) f = 1; else f = 0;
 func_0206e718(func_02094160(a[2]), f);
 return 0x10;
}
