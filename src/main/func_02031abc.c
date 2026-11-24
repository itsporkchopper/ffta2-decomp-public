#include "types.h"

typedef struct { u8 pad[0x4b]; u8 pad4b0 : 3; u8 f : 1; } Info;
typedef struct Q {
    u8 b0;
    u8 pad1[3];
    u16 h4;
    u8 pad6[0xa];
    Info *info;
    struct Q *a;
    struct Q *b;
} Q;
typedef struct {
    u8 pad[0xf8];
    Q *w0;
    Q *w4;
    Q *w8;
} R;
typedef struct { u8 pad[0xc]; s8 fc; } C;

extern C *data_02128f44;
extern void EfxTransform_ReleaseByKeyAndContext(s32, s32);
extern void func_0204a83c();
extern void func_020d29d4(Q *);
extern void func_020d6b50(Q *);
extern void func_020d6f44(Q *);
extern void func_02041560(Q *);
extern void func_020e8494(Q *);
extern void func_020fa1f8(Q *);

void func_02031abc(Q *q, R *r)
{
    if (q->info->f) {
        EfxTransform_ReleaseByKeyAndContext((u16)(u32)q, data_02128f44->fc);
    }
    switch (q->b0) {
    case 0xd2:
        func_0204a83c();
        break;
    case 0xd4:
        func_020d29d4(q);
        break;
    case 0xd5:
        func_020d6b50(q);
        break;
    case 0xd6:
        func_020d6f44(q);
        break;
    case 0xd:
        func_02041560(q);
        break;
    case 0xe:
        func_020e8494(q);
        break;
    case 0x10:
        func_020fa1f8(q);
        break;
    }
    if (r->w4 != 0) {
        r->w4->a = q;
    }
    if (q->a != 0) {
        q->a->b = q->b;
    } else {
        r->w0 = q->b;
    }
    if (q->b != 0) {
        q->b->a = q->a;
    } else {
        r->w8 = q->a;
    }
    q->a = 0;
    q->b = r->w4;
    r->w4 = q;
}
