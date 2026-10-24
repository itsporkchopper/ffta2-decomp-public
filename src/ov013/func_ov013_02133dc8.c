#include "types.h"
#pragma opt_propagation off

typedef struct { u8 p0[4]; u16 f4; u16 f6; u8 f8; u8 a : 3; u8 g : 2; u8 h : 3; s8 name[22]; } T;
typedef struct { u8 p0[8]; u16 f8; u8 pa[2]; s32 fc; u8 p10[8]; s32 f18; s32 f1c; } G;
typedef struct { s32 f0; u8 p4[4]; u16 f8; u8 pa[2]; u8 fc; } H;
typedef struct { u8 p[8]; s32 f8; } Q;
extern G data_ov013_021381e0;
extern H data_ov013_0213d170;
extern Q *data_ov013_0213d190;
extern s8 data_ov013_021381c0[];

extern T *func_ov013_02133324(void);
extern s32 func_ov013_0213564c(void);

#pragma opt_strength_reduction off
void func_ov013_02133dc8(void)
{
    T *t;
    s32 i;
    if (data_ov013_021381e0.fc != 0) return;
    data_ov013_021381e0.f8++;
    t = func_ov013_02133324();
    { u8 fl; fl = data_ov013_021381e0.f1c == 1 ? 0 : (fl = 0, 1); t->a = fl; }
    t->g = func_ov013_0213564c();
    t->h = 0;
    t->f6 = data_ov013_021381e0.f8;
    data_ov013_0213d190->f8 = func_ov013_0213564c();
    switch (data_ov013_021381e0.f1c) {
    case 5:
    case 6:
        if (data_ov013_0213d170.f0 != 0) {
            t->f4 = data_ov013_0213d170.f8;
            i = 0;
            for (;;) {
                t->name[i] = data_ov013_021381c0[i];
                if (((volatile s8 *)data_ov013_021381c0)[i] == 0) break;
                i++;
            }
            t->f8 = data_ov013_0213d170.fc;
            data_ov013_0213d170.f0 = 0;
        }
        break;
    }
    if (data_ov013_021381e0.f18 != 0) {
        t->h = data_ov013_021381e0.f18 * t->g + t->h;
        if (data_ov013_021381e0.f18 > 0) data_ov013_021381e0.f18 = 1 - data_ov013_021381e0.f18;
        else data_ov013_021381e0.f18 = -1 - data_ov013_021381e0.f18;
    }
}
