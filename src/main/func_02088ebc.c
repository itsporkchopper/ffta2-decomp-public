#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern s32 func_0201f53c(void);
extern void *func_0201db30(s32, void *, s32, s32);
extern void func_02057614(void);
extern void func_0206fa3c(void);
extern void func_0206fc34(void);
extern void func_020925dc(void);
extern void func_0208f8f0(void);
extern void func_0208f950(void);
extern void func_0208f96c(void);
extern void func_0208f984(void);
extern void func_0208f990(void);
extern void func_02083fd0(void);
extern void func_020840a0(void);
extern void func_ov000_01ffb4f0(void);
extern void func_020a0820(void);
extern void func_020a082c(void);
extern void func_020f64fc(void);
extern void func_02106c94(void);
extern void func_020f87d0(void);
extern void func_02106558(void);
extern void func_020574dc(void);
extern void func_020a0534(void);
extern void func_020a0648(void);

void func_02088ebc(s32 m)
{
    G *g = &data_0212ee2c;
    s32 r = func_0201f53c();
    if (r == 2) {
        g->p[0] = func_0201db30(6, func_02057614, 0, 0xaa);
        g->p[1] = func_0201db30(6, func_0206fa3c, 0x2000, 0xa8);
        g->p[2] = func_0201db30(6, func_0206fc34, 0, 0xb5);
        g->p[3] = func_0201db30(6, func_020925dc, 0, 0xab);
    }
    if (r != 7 && r != 10) {
        g->p[4] = func_0201db30(6, func_0208f8f0, 0, 0xa6);
        g->p[5] = func_0201db30(6, func_0208f950, 0, 0xb2);
        g->p[6] = func_0201db30(6, func_0208f96c, 0, 0xb8);
        g->p[7] = func_0201db30(6, func_0208f984, 0, 0xb4);
        g->p[8] = func_0201db30(6, func_0208f990, 0, 0xb3);
    }
    g->p[9] = func_0201db30(0, func_02083fd0, 0, 0xaf);
    g->p[10] = func_0201db30(0, func_020840a0, 0, 0xb9);
    g->p[11] = func_0201db30(6, func_ov000_01ffb4f0, 0, 0xbb);
    g->p[12] = func_0201db30(4, func_020a0820, 0, 0xad);
    g->p[13] = func_0201db30(4, func_020a082c, 0, 0xb7);
    if (r == 7 || r == 10) return;
    switch (m) {
    case 2:
        g->p[14] = func_0201db30(6, func_020f64fc, 0x1000, 0xb0);
        return;
    case 3:
        g->p[14] = func_0201db30(6, func_02106c94, 0x1000, 0xb0);
        return;
    case 4:
        g->p[14] = func_0201db30(6, func_020f87d0, 0, 0xb0);
        return;
    case 5:
        break;
    case 6:
        g->p[14] = func_0201db30(6, func_02106558, 0, 0xb0);
        return;
    case 7:
        g->p[14] = func_0201db30(6, func_020574dc, 0x2000, 0xb0);
        return;
    case 8:
    default:
        g->p[15] = func_0201db30(6, func_020a0534, 0, 0xac);
        g->p[16] = func_0201db30(6, func_020a0648, 0, 0xb6);
        return;
    }
}
