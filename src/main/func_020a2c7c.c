#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0xe]; u8 name[0x18]; u8 pad3[0x84 - 0x34]; } T;
extern struct { T e[0x18]; s32 n; } data_0212f50c;
extern s32 func_02014120(void *, u8 *);
extern void func_0201ed04(void *, u8 *, u32);
T *func_020a2c7c(u8 *s) {
    s32 i;
    T *p;
    p = data_0212f50c.e;
    i = 0;
    goto cond;
body:
    if ((p->fc & 1) == 0) goto found;
    if (func_02014120(p->name, s) == 0) {
        return 0;
    }
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
found:
    if (i == 0x18) {
        return 0;
    }
    p->fc = 1;
    func_0201ed04(p->name, s, 0x18);
    data_0212f50c.n++;
    return p;
}
