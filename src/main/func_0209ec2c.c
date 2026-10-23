#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void func_02104b20(void);
extern void func_02104b80(void);
s32 func_0209ec2c(S *s) {
    func_02104b20();
    s->f1c = func_02104b80;
    return 0x15;
}
