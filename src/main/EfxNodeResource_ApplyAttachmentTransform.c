#include "types.h"

extern void *EfxTransform_Find(void *h, u32 id);
extern void EfxTransform_EvaluateFirstAttachmentPosition(void *a, void *out);
extern void EfxTransform_EvaluateSecondAttachmentPosition(void *a, void *out);
extern void Vec3_AddTo(void *a, void *b);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(void *a, void *b);

typedef struct { u8 pad0[0x223]; u8 f223; u8 pad1[2]; u16 f226; } Q;

typedef struct {
    u8 pad0[0x10]; void *h10;
    u8 pad1[0x58]; u8 f6c[0x80];
    Q *q;
} O;

void EfxNodeResource_ApplyAttachmentTransform(O *o)
{
    u8 buf[16];
    Q *q = o->q;
    void *r;
    if (q->f226 == 0) return;
    switch (q->f223) {
    case 3:
        r = EfxTransform_Find(o->h10, q->f226);
        if (r == 0) return;
        EfxTransform_EvaluateFirstAttachmentPosition(r, buf);
        Vec3_AddTo(o->f6c, buf);
        break;
    case 4:
        r = EfxTransform_Find(o->h10, q->f226);
        if (r == 0) return;
        EfxTransform_EvaluateSecondAttachmentPosition(r, buf);
        Vec3_AddTo(o->f6c, buf);
        break;
    case 5:
        r = EfxTransform_Find(o->h10, q->f226);
        if (r == 0) return;
        Vec3_AddTo(o->f6c, (u8 *)r + 0x30);
        break;
    case 8:
        r = EfxTransform_Find(o->h10, q->f226);
        if (r == 0) return;
        Mtx_SetCurrent(r);
        Mtx_TransformPoint(o->f6c, o->f6c);
        break;
    case 11:
        r = EfxTransform_Find(o->h10, q->f226);
        if (r == 0) return;
        Mtx_SetCurrent(r);
        Mtx_TransformPoint(o->f6c, o->f6c);
        break;
    }
}
