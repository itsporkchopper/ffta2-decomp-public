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
extern void func_0201dcb8(void *);
extern void func_0201f188(void *);

void func_ov011_02143a50(Self *self) {
    s32 one = 1;
    goto cond;
body:
    self->fn(one);
cond:
    if (func_ov011_02143b74() == 0) goto body;
    func_0203db14((u8 *)data_ov011_02143df8 + 0x1ec + 0x3c00);
    func_0203cb3c(data_ov011_02143df8);
    func_0201dcb8(data_ov011_02143df8->p9db8);
    func_0201dcb8(data_ov011_02143df8->p9dbc);
    func_0201f188(data_ov011_02143df8);
    data_ov011_02143df8 = 0;
}
