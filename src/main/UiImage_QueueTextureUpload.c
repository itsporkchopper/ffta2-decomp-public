#include "types.h"

typedef struct {
    u8 pad0[0x12];
    u8 b12;
    u8 pad13[9];
    u32 f1c_0 : 1;
    u32 f1c_1 : 1;
} E;

typedef struct {
    u8 pad0[0x38];
    s32 f38;
} A;

typedef struct {
    u32 f0;
    E *e;
    u8 pad8[0xc];
    A *a;
} O;

extern void func_020a1670(s32 a, s32 b, s32 c, s32 d);

void UiImage_QueueTextureUpload(O *o, s32 b, s32 c, s32 d)
{
    A *a = o->a;
    if (c == 0) {
        return;
    }
    if (o->e->f1c_1 != 0) {
        b = o->e->b12;
    }
    func_020a1670(c, d * b + a->f38, d, 0);
}
