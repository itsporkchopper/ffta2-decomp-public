#include "types.h"
typedef struct { u16 f0; u8 f2, f3; u32 f4; u16 f8; u8 pad[10]; } E;
typedef struct { u8 hdr[0x14]; E e[1]; } T;
typedef struct {
    u16 f0;
    u8 p2[2];
    u8 f4;
    u8 p5[2];
    u8 f7;
    u8 p8[4];
    struct { s32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, b8 : 1, rest : 23; } fl;
    u8 p10[0x20 - 0x10];
    u8 f20[0xd4 - 0x20];
    u32 fd4, fd8;
    u8 pdc[4];
    u16 fe0, fe2;
    u8 pe4[0xf4 - 0xe4];
    void *ff4;
    u8 pf8[0x104 - 0xf8];
    u32 f104;
    u8 p108[8];
    u8 f110[0x1a8 - 0x110];
    u16 fa8, faa;
    u8 pac[0x1ac - 0x1ac];
    u32 f1ac, f1b0, f1b4, f1b8, f1bc, f1c0, f1c4;
    u8 f1c8[4];
} G;
extern struct { G *p; s32 a; s32 b; } data_0212eea8;
extern T *data_0212eec0;
extern s32 data_0212eebc, data_0212eeb8, data_0212eeb4;
extern u8 gMapCtrlAsyncPath[], gMapDataIndexAsyncPath[], gMapTextureIndexAsyncPath[], gMapPaletteIndexAsyncPath[], data_0211cc68[], gMapDataArchivePath[], data_0211cc90[], data_0211cca4[], gMapTextureDataArchivePath[], data_0211cccc[], gMapPaletteDataArchivePath[];
extern s32 func_0208acf4(void *, s32, s32, void *);
extern s32 func_0208ac30(void *);
extern s32 func_0208adfc();
extern s32 func_0208af4c();
extern void OS_SPrintf(void *, void *, ...);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32, s32);
extern void Mem_Free(void *);
extern void func_0208bcf4(void *, u32);
extern s32 func_020d5aa8(void *, u32, void *);
extern s32 func_020d5c7c(void);
extern void func_0208bef0(void *, void *);
extern void func_0208b22c(void *);
extern void func_020d5cb0(void);

static inline void fr(void *p) { if (p) Mem_Free(p); }

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
static inline s32 idle(G *g, s32 r4)
{
    return (func_0208ac30(g->f1c8) == 0) ? 1 : r4;
}

s32 func_0208e6cc(void)
{
    s32 r4 = 0;
    s32 r5, r6;
    u8 b90[0x40];
    u8 b50[0x40];
    u8 b10[0x40];
    s32 vc;
    s32 v8;
    if (data_0212eea8.p == 0) return 1;
    switch (data_0212eea8.p->f0) {
    case 0:
        if (data_0212eea8.a != 0) data_0212eea8.p->f0 = 2;
        if ((void *)data_0212eec0 == 0) data_0212eec0 = (T *)func_0208acf4(data_0212eea8.p->f1c8, 6, (s32)gMapCtrlAsyncPath, 0);
        if ((void *)data_0212eec0 != 0) data_0212eea8.p->f0 = 1;
        break;
    case 1:
        if (idle(data_0212eea8.p, r4) == 0) {
            r4 = 1;
        } else {
            data_0212eea8.a = 1;
            data_0212eea8.p->f0 = 2;
        }
        break;
    case 2:
        r4 = 1;
        break;
    case 3:
        r5 = r4;
        r6 = r4;
        if (data_0212eea8.b != 0) {
            if (data_0212eea8.p->fl.b8 != 0) data_0212eea8.p->f0 = 6;
            else data_0212eea8.p->f0 = 5;
        } else {
            if (data_0212eebc == 0) data_0212eebc = func_0208acf4(data_0212eea8.p->f1c8, r4, (s32)gMapDataIndexAsyncPath, (void *)r4);
            if (data_0212eebc != 0) r4 = 1;
            if (data_0212eeb8 == 0) data_0212eeb8 = func_0208acf4(data_0212eea8.p->f1c8, 0, (s32)gMapTextureIndexAsyncPath, 0);
            if (data_0212eeb8 != 0) r5 = 1;
            if (data_0212eeb4 == 0) data_0212eeb4 = func_0208acf4(data_0212eea8.p->f1c8, 0, (s32)gMapPaletteIndexAsyncPath, 0);
            if (data_0212eeb4 != 0) r6 = 1;
            if (r4 != 0 && r5 != 0 && r6 != 0) data_0212eea8.p->f0 = 4;
            r4 = 1;
        }
        break;
    case 4:
        if (idle(data_0212eea8.p, r4) != 0) {
            data_0212eea8.b = 1;
            if (data_0212eea8.p->fl.b8 != 0) data_0212eea8.p->f0 = 6;
            else data_0212eea8.p->f0 = 5;
        } else {
            r4 = 1;
        }
        break;
    case 5:
        if (data_0212eea8.p->f1bc != 0) {
            if (idle(data_0212eea8.p, r4) == 0) r4 = 1;
            else data_0212eea8.p->f0 = 6;
        } else {
            r6 = data_0212eea8.p->fa8;
            OS_SPrintf(b90, data_0211cc68, r6);
            r5 = (s32)data_0212eea8.p;
            data_0212eea8.p->f1bc = func_0208adfc(((G *)r5)->f1c8, 6, data_0212eebc, gMapDataArchivePath, r6, 0);
        }
        break;
    case 6:
        if (data_0212eea8.p->f1c0 != 0) {
            if (idle(data_0212eea8.p, r4) == 0) r4 = 1;
            else data_0212eea8.p->f0 = 7;
        } else {
            r5 = r4;
            r6 = r4;
            goto c6;
        l6:
            r5 += data_0212eec0->e[r6].f2;
            r6++;
        c6:
            if (r6 < ((volatile G *)data_0212eea8.p)->fa8) goto l6;
            OS_SPrintf(b50, data_0211cc90, r5);
            r6 = (s32)data_0212eea8.p;
            if (((G *)r6)->fl.b8 != 0) {
                data_0212eea8.p->f1c0 = func_0208adfc(((G *)r6)->f1c8, 5, data_0212eeb8, data_0211cca4, r5, &vc);
            } else {
                data_0212eea8.p->f1c0 = func_0208adfc(((G *)r6)->f1c8, 6, data_0212eeb8, gMapTextureDataArchivePath, r5, &vc);
            }
            data_0212eea8.p->fd8 = vc;
        }
        break;
    case 7:
        if (data_0212eea8.p->f1c4 != 0) {
            if (idle(data_0212eea8.p, r4) == 0) r4 = 1;
            else data_0212eea8.p->f0 = 8;
        } else {
            s32 i;
            r5 = r4;
            i = r4;
            goto c7;
        l7:
            r5 += data_0212eec0->e[i].f3;
            i++;
        c7:
            if (i < ((volatile G *)data_0212eea8.p)->fa8) goto l7;
            if (data_0212eea8.p->f4 < (*(T * volatile *)&data_0212eec0)->e[i].f3) r5 += data_0212eea8.p->f4;
            OS_SPrintf(b10, data_0211cccc, r5);
            r6 = (s32)data_0212eea8.p;
            data_0212eea8.p->f1c4 = func_0208adfc(((G *)r6)->f1c8, 5, data_0212eeb4, gMapPaletteDataArchivePath, r5, &v8);
            data_0212eea8.p->fe2 = v8;
        }
        break;
    case 8:
        data_0212eea8.p->f1b0 = 0;
        data_0212eea8.p->f1b8 = 0;
        data_0212eea8.p->f1ac = data_0212eec0->e[data_0212eea8.p->fa8].f4;
        data_0212eea8.p->f0 = 9;
        break;
    case 9:
        if (data_0212eea8.p->f1b0 != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(data_0212eea8.p->f1b0, data_0212eea8.p->f1b4) != 0) { r4 = 1; break; }
        }
        data_0212eea8.p->f1b0 = data_0212eea8.p->f1c0 + data_0212eea8.p->f1b8;
        data_0212eea8.p->f1b4 = data_0212eea8.p->fd4 + data_0212eea8.p->f1b8;
        if (func_0208af4c(0, data_0212eea8.p->fd4, data_0212eea8.p->f1c0, data_0212eea8.p->f1ac, &data_0212eea8.p->f1b8) != 0) {
            data_0212eea8.p->f1b8 = 0;
            data_0212eea8.p->faa = data_0212eec0->e[data_0212eea8.p->fa8].f8;
            data_0212eea8.p->f0 = 10;
        }
        break;
    case 10:
        if (data_0212eea8.p->f1b0 != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(data_0212eea8.p->f1b0, data_0212eea8.p->f1b4) != 0) { r4 = 1; break; }
        }
        data_0212eea8.p->f1b0 = data_0212eea8.p->f1c4 + data_0212eea8.p->f1b8;
        data_0212eea8.p->f1b4 = data_0212eea8.p->fe0 + data_0212eea8.p->f1b8;
        if (func_0208af4c(1, data_0212eea8.p->fe0, data_0212eea8.p->f1c4, data_0212eea8.p->faa, &data_0212eea8.p->f1b8) != 0) {
            data_0212eea8.p->f0 = 11;
        }
        break;
    case 11:
        if (data_0212eea8.p->f1b0 != 0) {
            if (GraphicsTransferQueue_ContainsTransfer(data_0212eea8.p->f1b0, data_0212eea8.p->f1b4) != 0) { r4 = 1; break; }
        }
        if (data_0212eea8.p->f1c0 != 0) { fr((void *)data_0212eea8.p->f1c0); data_0212eea8.p->f1c0 = 0; }
        if (data_0212eea8.p->f1c4 != 0) { fr((void *)data_0212eea8.p->f1c4); data_0212eea8.p->f1c4 = 0; }
        data_0212eea8.p->f1b0 = 0;
        if (data_0212eea8.p->fl.b8 == 0) {
            data_0212eea8.p->f0 = 12;
        } else {
            data_0212eea8.p->f0 = 0x10;
            r4 = 1;
            data_0212eea8.p->fl.b8 = 0;
        }
        break;
    case 12:
        func_0208bcf4(data_0212eea8.p->f20, data_0212eea8.p->f1bc);
        data_0212eea8.p->f0 = 13;
        break;
    case 13:
        data_0212eea8.p->fl.b5 = func_020d5aa8(data_0212eea8.p->f110, data_0212eea8.p->f104, &data_0212eea8.p->f4) & 1;
        if (data_0212eea8.p->fl.b5 != 0) data_0212eea8.p->f0 = 14;
        else data_0212eea8.p->f0 = 15;
        break;
    case 14:
        if (func_020d5c7c() == 0) {
            r4 = 1;
        } else {
            data_0212eea8.p->f0 = 15;
        }
        break;
    case 15:
        func_0208bef0((u8 *)data_0212eea8.p + 0x10, data_0212eea8.p->ff4);
        func_0208b22c((u8 *)data_0212eea8.p + 7);
        if (data_0212eea8.p->fl.b5 != 0) func_020d5cb0();
        r4 = 1;
        data_0212eea8.p->f0 = 0x10;
        break;
    default:
        break;
    }
    return r4;
}
