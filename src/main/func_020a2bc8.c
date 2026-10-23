#include "types.h"
typedef struct { s32 f0; s32 f4; } P;
typedef struct { u8 pad[0x38]; s32 f38; P f3c[8]; u8 pad2[8]; } T;
extern T data_0212f50c[];
extern s32 data_0212f31c[];
extern void func_02009594(void *, u32, u32);
void func_020a2bc8(void) {
    T *p = data_0212f50c;
    s32 i;
    s32 j;
    func_02009594(p, 0, 0xc64);
    i = 0;
    goto cond;
body:
    p->f38 = -1;
    j = 0;
    goto jcond;
jbody:
    p->f3c[j].f0 = -1;
    j++;
jcond:
    if (j < 8) goto jbody;
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
    func_02009594(data_0212f31c, 0, 0x10);
    data_0212f31c[0] = -1;
}
