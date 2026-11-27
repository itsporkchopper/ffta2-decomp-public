#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
typedef struct { u16 a, b, c, d; } E;
typedef struct {
    u16 w, h, d4;
    u8 fmt, cnt;
    E *f8;
    u16 fc, fe;
    u8 f10, f11;
    u16 f12;
    u8 pad[0x20];
    E *f34;
    u8 pad2[4];
    u8 f3c[4];
    u32 f40;
} O;
extern void Mem_Free(void *);
extern E *Mem_AllocFromHeap(u32, u32, u32, u32);
extern u32 UiTexture_ResolveHardwareFormat(O *);
extern u32 UiTexture_GetWidthExponent(O *);
extern u32 UiTexture_GetHeightExponent(O *);
extern u32 UiTexture_GetPaletteBankByteSize(O *);
extern s32 UiTexture_GetPixelDataSize(O *);
extern void UiTexture_ReleasePixelAddress(O *, u32);
extern void UiTexture_AllocateAndQueuePixelUpload(O *, u32, s32);
extern void UiTexture_ReleasePaletteAddress(void *, u32);
extern void UiTexture_AllocateAndQueuePaletteUpload(void *, u32, u32);
void UiTexture_PrepareDataAndQueueUploads(O *o, E *src, u32 k) {
    s32 i;
    s32 n;
    s32 sz;
    s32 m;
    s32 fl;
    if (o == 0 || src == 0) {
        return;
    }
    o->fc |= 2;
    o->fe = k;
    if (o->f8 != 0) {
        Mem_Free(o->f8);
        o->f8 = 0;
    }
    if (o->fc & 0x10) {
        o->fmt = UiTexture_ResolveHardwareFormat(o);
        o->f8 = 0;
        o->f34 = src;
        o->f40 = 0;
    } else if (o->fc & 0x40) {
        o->f34 = src;
        n = o->cnt << 3;
        m = n;
        fl = n < 0 ? 0 : (m = n, 1);
        o->f8 = Mem_AllocFromHeap(3, m >= 0 ? m : -m, 2, fl);
        i = 0;
        goto c1;
    b1:
        { E *e = o->f8 + i; e->a = 0; e->b = i << 4; e->c = 0x10; e->d = 0x10; }
        i++;
    c1:
        if (i < o->cnt) goto b1;
    } else if (o->fc & 0x200) {
        o->f34 = src;
        n = o->cnt << 3;
        m = n;
        fl = n < 0 ? 0 : (m = n, 1);
        o->f8 = Mem_AllocFromHeap(3, m >= 0 ? m : -m, 2, fl);
        i = 0;
        goto c2;
    b2:
        { E *e = o->f8 + i; e->a = 0; e->b = i << 4; e->c = 0x40; e->d = 0x10; }
        i++;
    c2:
        if (i < o->cnt) goto b2;
    } else {
        *(E *)o = *src;
        o->fmt = UiTexture_ResolveHardwareFormat(o);
        if (o->fc & 0x20) {
            o->cnt <<= 1;
        }
        n = o->cnt << 3;
        m = n;
        fl = n < 0 ? 0 : (m = n, 1);
        o->f8 = Mem_AllocFromHeap(3, m >= 0 ? m : -m, 2, fl);
        {
            E *s = src + 1;
            E *d = o->f8;
            i = 0;
            goto c3;
        b3:
            *d++ = *s++;
            i++;
        c3:
            if (i < o->cnt) goto b3;
        }
        o->f34 = (E *)((u8 *)src + ((o->cnt << 3) + 8));
        o->f40 = (u32)o->f34 + UiTexture_GetPixelDataSize(o);
    }
    o->f10 = UiTexture_GetWidthExponent(o);
    o->f11 = UiTexture_GetHeightExponent(o);
    o->f12 = UiTexture_GetPaletteBankByteSize(o);
    sz = UiTexture_GetPixelDataSize(o);
    UiTexture_ReleasePixelAddress(o, k);
    UiTexture_AllocateAndQueuePixelUpload(o, k, sz);
    sz = o ? o->w : 0;
    UiTexture_ReleasePaletteAddress(o->f3c, k);
    UiTexture_AllocateAndQueuePaletteUpload(o->f3c, k, sz);
}
