#pragma opt_propagation off
#pragma opt_lifetimes off
#include "types.h"

typedef struct R { u32 p; u32 pad[3]; } R;
typedef struct S {
    u8 pad0[0xc];
    u32 fc;
    s32 f10;
    u8 pad14[0x1c - 0x14];
    R a[3];
    R b[3];
    R c[3];
    s32 fac;
    s32 fb0;
    s32 fb4;
    u8 b8_0 : 1;
    u8 b8_1 : 1;
    u8 b8_2 : 1;
} S;
typedef struct A {
    u32 f0;
    u32 f4;
    S *f8;
    void (*fc)(s32);
} A;
typedef struct Q {
    u16 h0, h2, h4, h6;
    u8 pad[0x38 - 8];
    u32 w38;
} Q;
typedef struct P {
    u8 pad0[6];
    u8 b6;
    u8 pad7[0x12 - 7];
    u16 h12;
} P;
typedef struct T {
    u8 pad0[6];
    u8 b6;
    u8 pad7[0x10 - 7];
    u8 b10;
    u8 b11;
    u8 pad12[0x38 - 0x12];
    u32 w38;
} T;

extern void *gMenuGraphicsIconAnimationIndexStorage;
extern char gMenuGraphicsKeyedVisualArchivePathStorage[];
extern char gMenuGraphicsKeyedVisualPaletteTextureKeyStorage[];
extern char gMenuGraphicsKeyedVisualDrawTextureKeyStorage[];
extern char gMenuGraphicsPairedKeyVisualDrawTextureKeyStorage[];
extern char gMenuGraphicsKeyedVisualListHead[];

extern u32 FileEntry_OpenPacked(void *, void *, s32, s32);
extern u32 FileEntry_GetSize(u32);
extern void *Mem_AllocSigned(s32, s32);
extern void FileEntry_StartRead(u32, void *, u32);
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern void MenuGraphics_ReadKeyedVisualPhaseCurves(void *, S *, s32);
extern void Mem_FreeThunk(void *);
extern s32 Graphics_HasScenePaletteTransform(void);
extern void *UiTexture_FindByName(void *);
extern u32 UiTexture_GetPaletteAddress(void *, s32);
extern void TransferQueue_Push(s32, void *, u32, u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, void *);
extern s32 Color_CalculateLumaFx32(s32, s32, s32);
extern void Color_ConvertLumaChromaToBgr555(s32, s32, s32, u8 *, u8 *, u8 *);
extern void GraphicsTransfer_QueuePaletteBuffer(void *, u32, u32, s32);
extern void MenuGraphics_StepKeyedVisualCurves(S *);
extern s32 Map_IsInitialized(void);
extern void Map_GetViewPosition(s16 *, s16 *);
extern Q *UiTexture_GetRect(void *, s32);
extern void UnitActor_GetRenderPositionByUnit(u32, s16 *);
extern void DList_RemoveAndFree(S *, void *);

typedef struct C3 { u8 b, g, r; } C3;

static inline u32 pk(s32 v)
{
    return (u16)(((v << 8) >> 16));
}

#define REG(a) (*(vu32 *)(a))
static inline void TC(s32 s, s32 t) { REG(0x4000488) = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16); }
static inline void Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }
static inline void Trans(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void Scale(s32 x, s32 y, s32 z) { REG(0x400046c) = x; REG(0x400046c) = y; REG(0x400046c) = z; }

void MenuGraphics_RunKeyedVisualTask(A *a)
{
    u32 hs[3];
    u32 b54[3];
    void *b48[3];
    struct { C3 c; s16 y3c; s16 x3e; s16 bf[4]; } L;
    s32 i;
    s32 ok;
    s32 red, green, blue;
    u32 x;
    u32 h;
    void *p;
    u32 b10;
    u16 q14;
    u16 q10;
    u32 pal;
    u32 n;
    u16 *buf;
    void *pp;

    void *g = gMenuGraphicsIconAnimationIndexStorage;
    char *nm = gMenuGraphicsKeyedVisualArchivePathStorage;
    switch (a->f8->f10) {
    case 0:
        hs[0] = FileEntry_OpenPacked(g, nm, 0, 1);
        hs[1] = FileEntry_OpenPacked(g, nm, 1, 1);
        hs[2] = FileEntry_OpenPacked(g, nm, 2, 1);
        break;
    case 1:
        hs[0] = FileEntry_OpenPacked(g, nm, 3, 1);
        hs[1] = FileEntry_OpenPacked(g, nm, 4, 1);
        hs[2] = FileEntry_OpenPacked(g, nm, 5, 1);
        break;
    case 2:
        hs[0] = FileEntry_OpenPacked(g, nm, 6, 1);
        hs[1] = FileEntry_OpenPacked(g, nm, 7, 1);
        hs[2] = FileEntry_OpenPacked(g, nm, 8, 1);
        break;
    case 3:
        hs[0] = FileEntry_OpenPacked(g, nm, 9, 1);
        hs[1] = FileEntry_OpenPacked(g, nm, 10, 1);
        hs[2] = FileEntry_OpenPacked(g, nm, 11, 1);
        break;
    case 4:
        hs[0] = FileEntry_OpenPacked(g, nm, 12, 1);
        hs[1] = FileEntry_OpenPacked(g, nm, 13, 1);
        hs[2] = FileEntry_OpenPacked(g, nm, 14, 1);
        break;
    case 5:
        hs[0] = FileEntry_OpenPacked(g, nm, 15, 1);
        hs[1] = FileEntry_OpenPacked(g, nm, 16, 1);
        hs[2] = FileEntry_OpenPacked(g, nm, 17, 1);
        break;
    }
    i = 0;
    goto c1;
b1:
    h = hs[i];
    x = b54[i] = FileEntry_GetSize(h);
    b48[i] = Mem_AllocSigned(5, x);
    FileEntry_StartRead(h, b48[i], x);
    i++;
c1:
    if (i < 3) goto b1;
w0:
    ok = 1;
    i = 0;
    goto c2;
b2:
    h = hs[i];
    if (h != 0) {
        if (FileEntry_IsDone(h) == 0) {
            ok = 0;
            goto n2;
        }
    }
    if (h != 0) {
        FileEntry_Close(h);
        hs[i] = 0;
    }
n2:
    i++;
c2:
    if (i < 3) goto b2;
    if (ok == 0) {
        a->fc(1);
        goto w0;
    }
    i = 0;
    goto c3;
b3:
    if (hs[i] != 0) FileEntry_Close(hs[i]);
    pp = b48[i];
    MenuGraphics_ReadKeyedVisualPhaseCurves(pp, a->f8, i);
    Mem_FreeThunk(pp);
    i++;
c3:
    if (i < 3) goto b3;
    a->f8->b8_1 = 1;
    if (Graphics_HasScenePaletteTransform() != 0 && a->f8->b8_0 == 0) {
        P *pe = UiTexture_FindByName(gMenuGraphicsKeyedVisualPaletteTextureKeyStorage);
        pal = UiTexture_GetPaletteAddress(pe, 0);
        n = *(u16 *)((u8 *)pe + 0x12);
        buf = Mem_AllocSigned(5, n);
        TransferQueue_Push(0x24, buf, pal + 0x6894000, n);
        goto cw;
    bw:
        a->fc(1);
    cw:
        if (GraphicsTransferQueue_ContainsTransfer(pal + 0x6894000, buf) != 0) goto bw;
        i = 0;
        goto c4;
    b4:
        red = ((volatile u16 *)buf)[i] & 0x1f;
        L.c.r = red;
        green = ((((volatile u16 *)buf)[i] & 0x3e0) >> 5) & 0xff;
        L.c.g = green;
        blue = ((((volatile u16 *)buf)[i] & 0x7c00) >> 10) & 0xff;
        L.c.b = blue;
        Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(red, green, blue), -0x2d2b, 0x1bbb, &L.c.r, &L.c.g, &L.c.b);
        buf[i] = L.c.r | (L.c.g << 5) | (L.c.b << 10);
        i++;
    c4:
        if (i < (n >> 1)) goto b4;
        GraphicsTransfer_QueuePaletteBuffer(buf, pal, n, 1);
    }
    goto cl;
bl:
    {
        Q *q;
        s32 z;
        L.x3e = 0;
        L.y3c = 0;
        {
            u32 b6;
            u32 b11;
            u32 w38;
            T *t;
            u32 v;
            if (a->f8->b8_0 == 0) t = UiTexture_FindByName(gMenuGraphicsKeyedVisualDrawTextureKeyStorage);
            else t = UiTexture_FindByName(gMenuGraphicsPairedKeyVisualDrawTextureKeyStorage);
            b10 = t->b10;
            b6 = t->b6;
            b11 = t->b11;
            w38 = t->w38;
            v = UiTexture_GetPaletteAddress(t, 0);
            MenuGraphics_StepKeyedVisualCurves(a->f8);
            if (a->f8->b8_0 == 0) {
                if (Map_IsInitialized() != 0) Map_GetViewPosition(&L.x3e, &L.y3c);
            }
            *(vu32 *)0x40004a8 = (w38 >> 3) | (b6 << 26) | 0x40000000 | (b10 << 20) | (b11 << 23) | 0x20000000;
            *(vu32 *)0x40004a4 = 0x1f1f00c0;
            *(vu32 *)0x4000480 = 0x7fff;
            *(vu32 *)0x4000500 = 1;
            *(vu32 *)0x40004ac = v >> (4 - (b6 == 2));
            if (a->f8->b8_0 == 0) q = UiTexture_GetRect(t, a->f8->f10);
            else q = UiTexture_GetRect(t, a->f8->f10 - 3);
        }
        {
            u32 u0;
            u32 w;
            u32 hh;
            u32 v0;
            s32 s;
            w = q ? q->h4 : 0;
            hh = q ? q->h6 : 0;
            u0 = (q ? q->h0 : 0) << 12;
            v0 = (q ? q->h2 : 0) << 12;
            q14 = w >> 1;
            q10 = hh >> 1;
            if (a->f8->b8_0 == 0) {
                UnitActor_GetRenderPositionByUnit(a->f8->fc, L.bf);
                z = -0xa000;
            } else {
                u32 f = a->f8->fc;
                z = 0;
                L.bf[1] = f;
                L.bf[0] = (f & 0xffff0000) >> 16;
            }
            REG(0x4000444) = 0;
            Trans(L.bf[0] - L.x3e + (a->f8->fb0 >> 12), L.bf[1] - L.y3c - (a->f8->fb4 >> 12), z);
            s = a->f8->fac; Scale(s, s, 0x1000);
            TC(u0, v0);
            Vtx(-q14, -q10, 0);
            TC(u0, v0 + (hh << 12));
            Vtx(-q14, q10, 0);
            TC(u0 + (w << 12), v0 + (hh << 12));
            Vtx(q14, q10, 0);
            TC(u0 + (w << 12), v0);
            Vtx(q14, -q10, 0);
            *(vu32 *)0x4000448 = 1;
            *(vu32 *)0x4000504 = 0;
        }
        a->fc(1);
    }
cl:
    if (a->f8->b8_2 == 0) goto bl;
    i = 0;
    goto c5;
b5:
    if (a->f8->a[i].p != 0) Mem_FreeThunk((void *)a->f8->a[i].p);
    if (a->f8->b[i].p != 0) Mem_FreeThunk((void *)a->f8->b[i].p);
    if (a->f8->c[i].p != 0) Mem_FreeThunk((void *)a->f8->c[i].p);
    i++;
c5:
    if (i < 3) goto b5;
    DList_RemoveAndFree(a->f8, gMenuGraphicsKeyedVisualListHead);
}
