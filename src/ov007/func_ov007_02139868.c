#include "types.h"

typedef struct O {
    u32 pad[2];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
} O;
extern O *func_020b1888(void *a, u32 b);
extern void func_020b020c(O *o, u32 a, u32 b);
extern void func_020b039c(O *o);
extern void func_020b0dd4(O *o, u32 a, u32 b, u32 c);
extern void func_020b0b7c(O *o, u32 a);
extern void func_020b0b90(O *o, u32 a);
extern void func_020afb64(O *o, u8 a);
extern void func_020afc78(O *o, u32 a, u32 b);

#define G(id) func_020b1888(a + 0x24, id)

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void func_ov007_02139868(u8 *a, s32 mode, u8 *e, u8 *tbl, s32 flag)
{
    O *o;
    O *o4;
    volatile struct { s32 mode; volatile u32 palette; u32 text; O *oc; O *ob; u8 *list; } L;
    s32 off;
    s32 r5;
    s32 r6b;
    s32 i;

    L.mode = mode;
    o = G(*(u16 *)e);
    if (flag != 0) {
        func_020b020c(o, *(u16 *)(e + 2), 0);
    } else {
        func_020b039c(o);
    }
    L.list = e + 8;
    i = 0;
    goto cond;
body:
    off = i * 10;
    {
        u32 id = *(u16 *)(L.list + off);
        if (id == 0xffff) return;
        o4 = G(id);
    }
    L.ob = G(*(u16 *)(e + off + 0xa));
    L.oc = G(*(u16 *)(e + off + 0xc));
    r5 = 1;
    if (i < tbl[0]) {
        switch (L.mode) {
        case 0:
            L.palette = a[i + 0x2e4];
            func_020b0dd4(o4, (u8)i, *(u32 *)(a + 0x2e8) + (i + 4) * 0x80, 0x80);
            func_020b0b7c(o4, L.palette);
            func_020b0b90(o4, (u8)i);
            L.text = (u16)(*(u16 *)(e + 4) + *(u16 *)(tbl + i * 4 + 2));
            break;
        case 1:
            L.text = 0xffff;
            o = G(*(u16 *)(e + off + 0xe));
            o4->f = (flag != 0) ? r5 : 0;
            if (flag != 0) {
                L.palette = 8;
                if (tbl[i * 4 + 4] != 0) {
                    L.palette = 0xb;
                }
                func_020b0b7c(o, L.palette);
            }
            o = G(*(u16 *)(e + off + 0x10));
            func_020afb64(o, (tbl[i * 4 + 4] != 0 && flag != 0) ? 1 : 0);
            break;
        case 2:
            r5 = 0;
            L.text = (u16)(*(u16 *)(e + 4) + *(u16 *)(tbl + i * 4 + 2));
            break;
        default:
            break;
        }
    } else {
        r5 = 0;
        L.text = 0x4281;
    }
    o4->f = r5;
    if (flag != 0 && L.text != 0xffff) {
        func_020b020c(L.ob, L.text, 0);
    } else {
        func_020b039c(L.ob);
    }
    r6b = 1;
    if (tbl[i * 4 + 4] == 0) {
        r6b = 0;
    } else if (tbl[i * 4 + 4] == 0xff) {
        r6b = 0;
    }
    func_020afb64(L.oc, r6b);
    if (r6b != 0) {
        func_020afc78(L.oc, 0, tbl[i * 4 + 4]);
    }
    i++;
cond:
    if (i < e[6]) goto body;
}
