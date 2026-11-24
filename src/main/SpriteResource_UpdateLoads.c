#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u8 b0; u8 pad[6]; u8 b7; u8 pad2[8]; } E16;
typedef struct { s16 n; s16 pad; E16 e[1]; } A;
typedef struct { u16 h0; u16 h2; u32 w4; } E8;
typedef struct { u8 pad[0x10]; E8 *tab; } P8;
typedef struct N {
    struct N *next; u8 pad[4]; s32 f8; u32 fc; void *f10; void *f14; struct N *f18;
    u16 f1c; u8 b1e; u8 b1f; u32 f20; u32 f24;
} N;
typedef struct T {
    struct T *next; u8 pad[4]; s32 f8; u32 fc; void *f10; void *f14; N *f18;
    u16 arr[0x20]; s16 n; u8 b5e; u8 b5f; N *f60; void (*f64)(struct T *, void *); void *f68;
} T;
typedef struct {
    u8 pad[0x3dc0];
    N *f3dc0; N *f3dc4; N *f3dc8; N *f3dcc; T *f3dd0; u32 f3dd4; u32 (*f3dd8)(u32);
    void *(*f3ddc)(u32); void *(*f3de0)(u32); u32 f3de4; u32 f3de8;
} C;
static inline BOOL fl(u32 v)
{
    switch (v & 0x80000000) { default: return 1; case 0: return 0; }
}
extern u8 gUnitSstPakPath[];
extern u8 gUnitCgPakPath[];
extern s32 FileEntry_HasFreeSlot(void);
extern u32 FileEntry_OpenPacked(u32 a, void *b, u32 c, s32 d);
extern u32 FileEntry_GetSize(u32 h);
extern void FileEntry_StartRead(u32 a, void *b, u32 c);
extern void FileEntry_StartReadRange(u32 a, void *b, u32 c, u32 d);
extern s32 FileEntry_IsDone(u32 h);
extern void FileEntry_Close(u32 h);
extern void Mem_Free(void *p);
extern void *List_Append(void *l, void *n);
extern void *List_Prepend(void *l, void *n);
extern void *List_Remove(void *l, void *n);
extern N *List_FindByKey(void *l, u32 k);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MI_UncompressLZ8(void *d, void *s);
extern void func_0203cac4(void *p);
extern BOOL SpriteResource_HasAnimationLayer(void *c, u32 a, u32 b, s32 j, s32 i);
extern void SpriteResource_RetainAnimation(void *r, void *c, u32 a);
extern N *SpriteResource_FindFreeGraphicsEntry(void *c);
extern N *func_0203cf90(void *c);
extern N *SpriteResource_FindFreeAnimationEntry(void *c);
extern N *SpriteResource_FindFreePaletteEntry(void *c);
extern s32 SpriteResource_AllocBuffer(void *c, u32 n);
extern u32 SpriteResource_DecodeArchiveEntry(void *c, void *a, u32 b, void *out, void *outb);
#define X x
#define XR ((N *)x)
#define XE ((E16 *)x)
#define AN ((N *)again)
#define IN ((N *)i)
#define JE ((E8 *)j)
#define IO ((N *)id)
void SpriteResource_UpdateLoads(C *c)
{
    T *t;
    s32 i;
    s32 j;
    u32 id;
    s32 again;
    u32 x;
    T *nx;
    N *o;
    N *o2;
    s32 k;
    u32 sz;
    void *buf;
    void *bufb;
    t = c->f3dd0;
    goto ocond;
obody:
    nx = t->next;
    again = 0;
top:
    switch (t->b5f) {
    case 0:
        if (t->f10 == 0) {
            if (FileEntry_HasFreeSlot() <= 0) return;
            t->f14 = FileEntry_OpenPacked(c->f3de8, gUnitSstPakPath, t->fc, 1);
            sz = FileEntry_GetSize(t->f14);
            t->f10 = (void *)c->f3de0(sz);
            FileEntry_StartRead(t->f14, t->f10, sz);
            break;
        }
        if (t->f14 != 0) {
            if (FileEntry_IsDone(t->f14) != 0) {
                FileEntry_Close(t->f14);
                t->f14 = 0;
            }
            break;
        }
        if (t->f60 != 0) {
            c->f3dc0 = List_Append(c->f3dc0, t->f60);
            t->f60 = 0;
            break;
        }
        t->n--;
        if (t->n < 0) {
            Mem_Free(t->f10);
            func_0203cac4(t->f18);
            c->f3dd0 = List_Remove(c->f3dd0, t);
            Mem_Free(t);
            return;
        }
        if (FileEntry_HasFreeSlot() <= 0) {
            t->n++;
            return;
        }
        again = 1;
        id = t->arr[t->n];
        i = 0;
        goto c1;
b1:
        j = 0;
        goto c2;
b2:
        X = (t->fc << 16) | (i | (((j & 3) << 4) | (id << 8)));
        o2 = List_FindByKey(c->f3dc0, X);
        if (o2 != 0) {
            SpriteResource_RetainAnimation(o2, c, t->fc);
            again = 0;
        }
        j++;
c2:
        if (j <= 1) goto b2;
        i++;
c1:
        if (i < 4) goto b1;
        if (again == 0) {
            again = 1;
            break;
        }
        i = 0;
        goto c3;
b3:
        j = 0;
        goto c4;
b4:
        if (SpriteResource_HasAnimationLayer(c, t->fc, id, j, i)) {
            X = i | (((j & 3) << 4) | (id << 8));
            again = SpriteResource_DecodeArchiveEntry(c, t->f10, (u16)X, &buf, &bufb);
            if (again != 0) {
                o = SpriteResource_FindFreeAnimationEntry(c);
                o->f10 = buf;
                o->f24 = again;
                o->fc = X | (t->fc << 16);
                o->f1c = t->fc;
                o->b1e = j;
                o->b1f = i;
                o->f8++;
                x = (u32)List_FindByKey(c->f3dcc, t->fc);
                if (XR == 0) {
                    again = SpriteResource_DecodeArchiveEntry(c, t->f10, 0xf0, &buf, &bufb);
                    x = (u32)SpriteResource_FindFreePaletteEntry(c);
                    XR->f10 = buf;
                    XR->f14 = (void *)again;
                    XR->fc = t->fc;
                    c->f3dcc = List_Prepend(c->f3dcc, XR);
                }
                XR->f8++;
                o->f14 = XR;
                x = (u32)List_FindByKey(c->f3dc8, t->fc);
                if (XR == 0) {
                    again = SpriteResource_DecodeArchiveEntry(c, t->f10, 0xff, &buf, &bufb);
                    x = (u32)func_0203cf90(c);
                    XR->f10 = buf;
                    XR->f14 = (void *)again;
                    XR->fc = t->fc;
                    c->f3dc8 = List_Prepend(c->f3dc8, XR);
                }
                XR->f8++;
                o->f18 = XR;
                if (t->b5e & 1) {
                    A *a = (A *)((N *)o->f10);
                    k = 0;
                    x = (u32)a->e;
                    goto c5;
b5:
                    if (XE->b0 == 1) {
                        o2 = List_FindByKey(c->f3dc4, (t->fc << 16) | XE->b7);
                        if (o2 != 0) {
                            o2->f8++;
                        } else {
                            again = (s32)List_FindByKey(t->f18, XE->b7);
                            if (AN == 0) {
                                again = (s32)c->f3de0(0x18);
                                MI_CpuFill8(AN, 0, 0x18);
                                AN->fc = XE->b7;
                                t->f18 = List_Append(t->f18, AN);
                            }
                            AN->f8++;
                        }
                    }
                    k++;
                    x += sizeof(E16);
c5:
                    if (k < ((A *)o->f10)->n) goto b5;
                    t->b5f = 1;
                }
                if (t->b5e & 1) o->f20 |= 1;
                t->f60 = List_Prepend(t->f60, o);
            }
        }
        j++;
c4:
        if (j <= 1) goto b4;
        i++;
c3:
        if (i < 4) goto b3;
        return;
    case 1:
    case 2:
        if (t->f18 != 0) {
            if (FileEntry_HasFreeSlot() <= 0) break;
            i = (s32)t->f18;
            j = (s32)((E8 *)((u8 *)((P8 *)t->f60->f18)->tab + 0) + IN->fc);
            if (IN->f14 == 0) {
                IN->f10 = (void *)c->f3de0(JE->h2);
                IN->f14 = (void *)FileEntry_OpenPacked(c->f3de4, gUnitCgPakPath, t->fc & ~0x80000000, 1);
                FileEntry_StartReadRange((u32)IN->f14, IN->f10, JE->w4, JE->h2);
                break;
            }
            if (FileEntry_IsDone((u32)IN->f14) == 0) break;
            FileEntry_Close((u32)IN->f14);
            IN->f14 = 0;
            id = (u32)SpriteResource_FindFreeGraphicsEntry(c);
            if (t->b5e & 2) IO->f10 = (void *)c->f3ddc(JE->h2);
            else IO->f10 = (void *)SpriteResource_AllocBuffer(c, JE->h2);
            IO->f14 = (void *)(u32)JE->h2;
            MI_UncompressLZ8(IN->f10, IO->f10);
            t->f18 = List_Remove(t->f18, IN);
            if (fl(t->fc)) IO->fc = IN->fc | (t->fc << 16) | 0x80000000;
            else IO->fc = IN->fc | (t->fc << 16);
            c->f3dc4 = List_Append(c->f3dc4, IO);
            IO->f8 = IN->f8;
            if (IN->f10 != 0) Mem_Free(IN->f10);
            Mem_Free(IN);
        }
        if (t->f18 != 0) break;
        if (t->b5f != 2) {
            t->b5f = 0;
            return;
        }
        if (t->f64 != 0) t->f64(t, t->f68);
        c->f3dd0 = List_Remove(c->f3dd0, t);
        func_0203cac4(t->f18);
        Mem_Free(t);
        return;
    default:
        break;
    }
    if (again != 0) goto top;
    t = nx;
ocond:
    if (t != 0) goto obody;
}
