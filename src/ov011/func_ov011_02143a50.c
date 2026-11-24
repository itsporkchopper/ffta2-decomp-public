#include "types.h"

typedef struct {
    u8 pad0[0xc];
    void (*fn)(s32);
} Self;

typedef struct {
    u8 pad0[0x9db8];
    void *p9db8;
    void *p9dbc;
} Big;

extern Big *data_ov011_02143df8;
extern s32 func_ov011_02143b74(void);
extern void func_0203db14(void *);
extern void func_0203cb3c(void *);
extern void Task_Kill(void *);
extern void Mem_Free(void *);

void func_ov011_02143a50(Self *self) {
    s32 one = 1;
    goto cond;
body:
    self->fn(one);
cond:
    if (func_ov011_02143b74() == 0) goto body;
    func_0203db14((u8 *)data_ov011_02143df8 + 0x1ec + 0x3c00);
    func_0203cb3c(data_ov011_02143df8);
    Task_Kill(data_ov011_02143df8->p9db8);
    Task_Kill(data_ov011_02143df8->p9dbc);
    Mem_Free(data_ov011_02143df8);
    data_ov011_02143df8 = 0;
}
