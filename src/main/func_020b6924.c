#include "types.h"

typedef struct {
    u32 pad0 : 28;
    s32 f28 : 1;
} Fl;

typedef struct {
    u16 h0;
    u8 pad2[3];
    u8 f0 : 4;
    u8 flag : 1;
    u8 one : 1;
    u8 f6 : 2;
    u8 pad6[2];
} Out;

typedef struct {
    u8 pad[1];
    u8 b1;
} Rec;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *w, s32 k);
extern Rec *func_020cb0ac(u32 id);
extern s32 func_020b61b8(void *w, s32 id, s32 a, Fl *f, s32 *out);

u32 func_020b6924(u32 n, Out *out, void *w, Fl *f)
{
    u32 cnt = 0;
    u32 sel = 0;
    u32 id;
    s32 buf;

    if (out != 0) {
        MI_CpuFill8(out, 0, n << 3);
    }
    if (w != 0) {
        sel = (u16)Unit_GetProperty(w, 0x28);
    }
    id = 0x336;
    goto cond;
body:
    if (func_020cb0ac(id)->b1 == 0xff) goto next;
    buf = 0;
    if (f->f28 == 0 && sel != id) goto next;
    if (func_020b61b8(w, id, 0, f, &buf) == 0) goto next;
    out[cnt].h0 = id;
    out[cnt].flag = buf;
    out[cnt].one = 1;
    cnt = (u16)(cnt + 1);
next:
    id = (u16)(id + 1);
cond:
    if (id <= 0x352) goto body;
    return cnt;
}
