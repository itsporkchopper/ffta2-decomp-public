#include "types.h"

typedef struct { volatile u16 f0; s16 f2; u16 f4; s16 f6; u8 p8[0xc]; s32 f14; } G;
typedef struct { volatile s32 f0; u8 p4[4]; u16 f8; u8 pa[2]; u8 fc; u8 pd[7]; } H;
typedef struct { u8 p[8]; u8 f8; } Q;
extern G data_ov013_021381e0[];
extern H data_ov013_0213d170;
extern Q *data_ov013_0213d184;
extern s8 data_ov013_0213d18c;
extern s8 data_ov013_0213d18d;
extern s8 data_ov013_0213d18e;
extern s8 data_02129a6b;

extern u32 func_0201eb88(s32 a);
extern Q *func_ov013_02133574(void);
extern void func_ov013_02135cc0(void);
extern void func_ov013_02132fdc(s32 a);

s32 func_ov013_021338fc(s32 a, s32 b)
{
    switch (data_ov013_021381e0[0].f2) {
    case 0:
        *(volatile s8 *)&data_ov013_0213d18c = 1;
        data_ov013_0213d170.f8 = 0;
        data_ov013_0213d170.fc = 0;
        data_ov013_0213d170.f0 = 1;
        data_ov013_021381e0[0].f2++;
        data_ov013_021381e0[0].f14 = a + func_0201eb88(0) % 60;
        data_ov013_0213d184 = 0;
    case 1:
    {
        s32 t = data_ov013_021381e0[0].f14;
        if (data_ov013_021381e0[0].f6 < t) data_ov013_021381e0[0].f6++;
        if (data_ov013_021381e0[0].f6 < t) {
            Q *q = func_ov013_02133574();
            data_ov013_0213d184 = q;
            if (q == 0) break;
            data_ov013_0213d170.f8 = data_ov013_021381e0[0].f0;
            data_ov013_0213d170.fc = 1;
            data_ov013_0213d170.f0 = 1;
            data_ov013_021381e0[0].f2 = ((volatile G *)data_ov013_021381e0)->f2 + 1;
            data_ov013_021381e0[0].f6 = 0;
        } else {
            data_ov013_021381e0[0].f2 = 0x400;
        }
        break;
    }
    case 2:
        if (data_ov013_021381e0[0].f6 < b) data_ov013_021381e0[0].f6++;
        if (data_ov013_021381e0[0].f6 < b) {
            if (data_ov013_0213d184->f8 == 1) {
                data_ov013_0213d170.f8 = data_ov013_021381e0[0].f0;
                data_ov013_0213d170.fc = 2;
                data_ov013_0213d170.f0 = 1;
                data_ov013_021381e0[0].f2 = ((volatile G *)data_ov013_021381e0)->f2 + 1;
                data_ov013_021381e0[0].f6 = 0;
            }
        } else {
            data_ov013_021381e0[0].f2 = 0x800;
        }
        break;
    case 3:
        if (data_ov013_021381e0[0].f6 < b) data_ov013_021381e0[0].f6++;
        if (data_ov013_021381e0[0].f6 < b) {
            if (data_ov013_0213d184->f8 == 2) {
                data_ov013_0213d170.f8 = data_ov013_021381e0[0].f0;
                data_ov013_0213d170.fc = 3;
                data_ov013_0213d170.f0 = 1;
                data_ov013_021381e0[0].f2 = ((volatile G *)data_ov013_021381e0)->f2 + 1;
                data_ov013_021381e0[0].f6 = 0;
            }
        } else {
            data_ov013_021381e0[0].f2 = 0x800;
        }
        break;
    case 4:
        if (data_ov013_021381e0[0].f6 < b) data_ov013_021381e0[0].f6++;
        if (data_ov013_021381e0[0].f6 < b) {
            if (data_ov013_0213d184->f8 == 3) {
                data_ov013_0213d170.f8 = data_ov013_021381e0[0].f0;
                data_ov013_0213d170.fc = 4;
                data_ov013_0213d170.f0 = 1;
                *(volatile s8 *)&data_ov013_0213d18d = 1;
                data_ov013_021381e0[0].f2 = ((volatile G *)data_ov013_021381e0)->f2 + 1;
                data_ov013_021381e0[0].f6 = 0;
            }
        } else {
            data_ov013_021381e0[0].f2 = 0x800;
        }
        break;
    case 5:
    {
        if (data_ov013_021381e0[0].f6 < b) data_ov013_021381e0[0].f6++;
        if (data_ov013_021381e0[0].f6 < b) {
            if (data_ov013_0213d184->f8 == 4) {
                *(volatile s8 *)&data_ov013_0213d18d = 1;
                data_ov013_021381e0[0].f2 = ((volatile G *)data_ov013_021381e0)->f2 + 1;
                data_ov013_021381e0[0].f6 = 0;
                data_ov013_0213d18e = 1;
            }
        } else {
            data_ov013_021381e0[0].f2 = 0x800;
        }
        break;
    }
    case 0x800:
        func_ov013_02135cc0();
        data_ov013_0213d18d = 0;
        data_ov013_0213d18c = 0;
        data_02129a6b = 2;
        data_ov013_0213d18e = 5;
        return 0;
    case 0x400:
        func_ov013_02135cc0();
        func_ov013_02132fdc(0);
        data_ov013_0213d18c = 0;
        return 0;
    }
    return 1;
}
