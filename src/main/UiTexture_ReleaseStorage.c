#include "types.h"
typedef struct { u8 f0[8]; u8 f8; u8 f9; } P;
typedef struct { u8 pad[8]; void *f8; u16 fc; u16 fe; u8 pad3[8]; P *f18; u8 f1c; u8 pad4[0x1f]; s32 e[16]; } O;
extern void func_020a2e68(O *, u32);
extern void func_020a2f04(s32 *, u32);
extern void Mem_Free(void *);
void UiTexture_ReleaseStorage(O *o) {
    s32 *p;
    s32 i;
    P *q;
    if (o == 0) {
        return;
    }
    q = o->f18;
    if (q != 0) {
        q->f9 = q->f8;
        q->f8 = 3;
        o->f18 = 0;
    }
    p = o->e;
    func_020a2e68(o, o->fe);
    i = 0;
    goto cond;
body:
    func_020a2f04(p, o->fe);
    i++;
    p += 2;
cond:
    if (i < 8) goto body;
    o->fc = 0;
    o->f1c = 0;
    if (o->f8 == 0) {
        return;
    }
    Mem_Free(o->f8);
    o->f8 = 0;
}
