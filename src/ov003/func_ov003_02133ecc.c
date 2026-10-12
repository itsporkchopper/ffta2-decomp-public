#include "types.h"

typedef struct {
    u8 a0;
    u8 a1;
    u16 a2;
    u8 pad4[4];
    u8 a8[4];
} Ent;

typedef struct {
    u8 pad0[0x14];
    u8 b14[0x15];
    u8 pad29[0x74 - 0x29];
    u8 b74[8][5];
    u8 f9c_0 : 1;
    u8 f9c_1 : 1;
    u8 f9c_2 : 1;
    u8 f9c_3 : 1;
    u8 f9c_4 : 1;
    u8 f9c_5 : 1;
} Dat;

extern Dat *func_020e89a0(void);
extern u8 func_020e88e8(u32 a);
extern u32 func_020d3a5c(void);
extern Ent *func_020cb7a8(u32 a);
extern s32 func_020cad30(u32 a);
extern void func_ov003_02133e80(Ent *a, u32 b);
extern u8 data_021318a5;
extern u8 data_021318a4;

void func_ov003_02133ecc(void)
{
    Dat *d = func_020e89a0();
    s32 i, j, n;
    u32 now;
    d->f9c_1 = 0;
    d->f9c_2 = 0;
    d->f9c_3 = 0;
    d->f9c_4 = 0;
    d->f9c_5 = 0;
    data_021318a5 = 0;
    data_021318a4 = 0;
    for (i = 0; i < 0x15; i++) {
        d->b14[i] = func_020e88e8(i);
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 5; j++) {
            d->b74[i][j] = 0;
        }
    }
    now = func_020d3a5c();
    for (i = 0; i < 8; i++) {
        Ent *e = func_020cb7a8(i);
        s32 f = 0;
        if (e->a0 != 0) {
            if (e->a2 != 0 && now >= e->a2) {
                f = 1;
            }
            if (e->a1 != 0 && func_020cad30(e->a1) != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            func_ov003_02133e80(e, i);
            n = 0;
            if (e->a8[0] != 0 && func_020cad30(e->a8[0]) != 0) {
                d->b74[i][n] = e->a8[0];
                n++;
            }
            if (e->a8[1] != 0 && func_020cad30(e->a8[1]) != 0) {
                d->b74[i][n] = e->a8[1];
                n++;
            }
            if (e->a8[2] != 0 && func_020cad30(e->a8[2]) != 0) {
                d->b74[i][n] = e->a8[2];
                n++;
            }
            if (e->a8[3] != 0 && func_020cad30(e->a8[3]) != 0) {
                d->b74[i][n] = e->a8[3];
            }
        }
    }
}
