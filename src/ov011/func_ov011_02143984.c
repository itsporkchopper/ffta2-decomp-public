#include "types.h"

typedef struct {
    u8 pad0[8];
    void *w8;
} Obj;

typedef struct {
    u8 pad0[0x9db8];
    Obj *p9db8;
    Obj *p9dbc;
} Big;

extern void *data_ov011_02143dfc;
extern Big *data_ov011_02143df8;
extern Big *func_ov011_02143900(s32);
extern void func_ov011_02143930(void);
extern void func_ov011_02143958(void);
extern void func_02009594(void *, s32, s32);
extern void func_0203ca78(void *, void *, void *, void *, void *);
extern void func_020427b8(void);
extern void func_020427d8(void);
extern void func_0203da7c(void *, void *);
extern Obj *func_0201db30(void *, void *, s32, s32);

void func_ov011_02143984(Obj *self) {
    Big *p;
    data_ov011_02143dfc = self->w8;
    p = func_ov011_02143900(0x9dc0);
    func_02009594(p, 0, 0x9dc0);
    func_0203ca78(p, self, func_ov011_02143900, func_020427d8, func_020427b8);
    func_0203da7c((u8 *)p + 0x1ec + 0x3c00, p);
    p->p9db8 = func_0201db30(data_ov011_02143dfc, func_ov011_02143930, 0, 0xaa);
    p->p9db8->w8 = p;
    p->p9dbc = func_0201db30(data_ov011_02143dfc, func_ov011_02143958, 0, 0xb5);
    p->p9dbc->w8 = p;
    data_ov011_02143df8 = p;
}
