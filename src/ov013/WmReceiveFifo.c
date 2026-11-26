#include "types.h"

struct M;
typedef void (*Fn)(struct M *);

typedef struct M {
    u16 type;
    u16 f2;
    u16 f4;
    u16 f6;
    u8 *f8;
    u16 fa;
    u16 fc;
    u16 fe;
    u16 f10;
    u16 f12;
    u16 f14;
    u8 pad16[6];
    u16 f1c;
    u16 pad1e;
} M;

typedef struct {
    u8 pad0[4];
    u8 *f4;
    u8 pad8[8];
    M *f10;
    u16 f14;
    u16 f16;
    Fn f18[0x2c];
    Fn fc8;
    Fn fcc[16];
    u32 f10c[16];
    u32 f14c;
    u16 f150;
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
    u8 pad8[0x48];
    u16 t50, f52, f54, f56;
    u32 f58, f5c;
    u16 f60, f62;
    u8 pad64[6];
    u16 f6a;
    u32 f6c;
    u16 f70, f72;
    u8 pad74[0x18];
    u16 f8c;
    u16 pad8e;
    u16 f90, f92;
} G;

extern void DC_InvalidateRange(void *p, u32 n);
extern void DC_StoreRange(void *p, u32 n);
extern void OS_Terminate(void);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void MIi_CpuCopy16(void *a, void *b, s32 n);
extern void MIi_CpuClear16(void *a, void *b, s32 n);
extern void WM_Finish(void);
extern void func_ov013_02136670(void);
extern G gWirelessDriverState;
extern u8 gWirelessPortCallbackHeaderStorage[];
extern u8 gWirelessPortCallbackMetadataStorage[];
extern u8 gWirelessPortCallbackTailStorage[];

void WmReceiveFifo(void *unused, u8 *m, s32 err)
{
    P *p = gWirelessDriverState.p;
    u32 t;
    u16 r5;
    u16 r6;
    u16 r7;
    u16 w;
    u8 *r11;
    u8 *src;
    u16 r8;
    u16 r9;
    if (err != 0) return;
    DC_InvalidateRange(p->f10, 0x100);
    if (p->f16 == 0) DC_InvalidateRange(p->f4, 0x800);
    if (m != (u8 *)p->f10) DC_InvalidateRange(m, 0x100);
    if (*(u16 *)m >= 0x2c) {
        if (*(u16 *)m == 0x80) {
            if (*(u16 *)(m + 2) == 0x13) OS_Terminate();
            if (p->fc8 != 0) p->fc8((M *)m);
        } else if (*(u16 *)m == 0x82) {
            if (p->fcc[*(u16 *)(m + 6)] != 0) {
                *(u32 *)(m + 0x1c) = p->f10c[*(u16 *)(m + 6)];
                *(u16 *)(m + 0x22) = p->f14c;
                DC_InvalidateRange(*(u8 **)(m + 8), *(u16 *)(p->f4 + 0x72));
                p->fcc[*(u16 *)(m + 6)]((M *)m);
            }
        } else if (*(u16 *)m == 0x81) {
            Fn f;
            *(u16 *)m = 0xf;
            f = *(Fn *)(m + 0x1c);
            if (f != 0) f((M *)m);
        }
    } else {
        if (*(u16 *)m == 0xe && (u16)(*(u16 *)(m + 4) + 0xfff5) <= 1 && *(u16 *)(m + 2) == 0) {
            DC_InvalidateRange(*(u8 **)(m + 8), *(u16 *)(p->f4 + 0x72));
        }
        t = *(u16 *)m;
        if (t == 2 && *(u16 *)(m + 2) == 0) {
            Fn h = p->f18[t];
            WM_Finish();
            if (h == 0) return;
            h((M *)m);
            return;
        }
        if (p->f18[t] != 0) {
            p->f18[t]((M *)m);
            if (gWirelessDriverState.flag == 0) return;
        }
        if (*(u16 *)m == 8 || *(u16 *)m == 0xc) {
            if (*(u16 *)m == 8) {
                src = m + 0xa;
                r5 = *(u16 *)(m + 8);
                r6 = *(u16 *)(m + 0x10);
                w = *(u16 *)(m + 0x12);
                r11 = m + 0x14;
                r7 = 0;
                r8 = *(u16 *)(m + 0x2c);
                r9 = *(u16 *)(m + 0x2e);
            } else if (*(u16 *)m == 0xc) {
                r5 = *(u16 *)(m + 8);
                r7 = *(u16 *)(m + 0xa);
                w = *(u16 *)(m + 0xc);
                r11 = (u8 *)(r6 = 0);
                src = m + 0x10;
                r8 = *(u16 *)(m + 0x16);
                r9 = *(u16 *)(m + 0x18);
            }
            if (r5 == 7 || r5 == 9 || r5 == 0x1a) {
                if (r5 == 7) p->f14c = p->f14c | (1 << r6);
                else p->f14c = p->f14c & ~(1 << r6);
                p->f150 = r7;
                MI_CpuFill8(gWirelessPortCallbackHeaderStorage, 0, 0x44);
                gWirelessDriverState.t50 = 0x82;
                gWirelessDriverState.f52 = 0;
                gWirelessDriverState.f54 = r5;
                gWirelessDriverState.f58 = 0;
                gWirelessDriverState.f5c = 0;
                gWirelessDriverState.f60 = 0;
                gWirelessDriverState.f62 = r6;
                gWirelessDriverState.f70 = r7;
                gWirelessDriverState.f72 = p->f14c;
                gWirelessDriverState.f6a = 0xffff;
                gWirelessDriverState.f8c = w;
                MI_CpuCopy8(src, gWirelessPortCallbackMetadataStorage, 6);
                if (r11 != 0) MIi_CpuCopy16(r11, gWirelessPortCallbackTailStorage, 0x18);
                else MIi_CpuClear16(0, gWirelessPortCallbackTailStorage, 0x18);
                gWirelessDriverState.f90 = (r7 == 0) ? r8 : r9;
                if (r7 != 0) r9 = r8;
                gWirelessDriverState.f92 = r9;
                r6 = 0;
            loop:
                {
                    gWirelessDriverState.f56 = r6;
                    if (p->fcc[r6] != 0) {
                        gWirelessDriverState.f6c = p->f10c[r6];
                        p->fcc[r6]((M *)gWirelessPortCallbackHeaderStorage);
                    }
                    r6++;
                    if (r6 < 16) goto loop;
                }
            }
        }
    }
    DC_InvalidateRange(p->f10, 0x100);
    func_ov013_02136670();
    if (m == (u8 *)p->f10) return;
    *(u16 *)m |= 0x8000;
    DC_StoreRange(m, 0x100);
}
