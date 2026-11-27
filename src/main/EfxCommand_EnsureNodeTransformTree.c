#include "types.h"
typedef struct { u8 pad0[0x223]; u8 f223; u8 pad1[2]; u16 f226; u16 f228[8]; } X;
typedef struct { u8 pad0[4]; s16 id; u8 pad1[6]; s8 fc; u8 fd, fe, ff; } C;
extern X ***gEfxCurrentNodeResourceTableSlot;
extern s32 EfxTransform_Find(s32, s32);
extern void EfxTransform_Create(s32, s32, s32, s32, s32, s32);

void EfxCommand_EnsureNodeTransformTree(C *c, X *x, u32 r) {
    s32 i;
    s32 t;
    if (x->f223 >= 2 && x->f226 != 0) {
        t = c->id | (r << 8);
        if (EfxTransform_Find(t, x->f226) == 0) {
            EfxTransform_Create(x->f226, 0, t, c->fc, c->fe, c->ff);
        }
    }
    i = 0;
    goto cond;
body:
    if (x->f228[i] != 0) {
        EfxCommand_EnsureNodeTransformTree(c, (*gEfxCurrentNodeResourceTableSlot)[x->f228[i]], r);
    }
    i++;
cond:
    if (i < 8) goto body;
}
