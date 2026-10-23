#include "types.h"

typedef struct { u8 pad[0xc]; u8 *fc; } G1;
typedef struct { u8 pad[0x1c]; u8 *f1c; } G2;
extern G1 data_02132634;
extern G2 data_02132ae0;
extern void *func_02030214(u32 a, u32 b);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02009650(void *a, void *b, u32 n);
extern s32 func_0210dd54(u32 v);
extern void func_020835f8(u32 a, u8 *b, void *c, u32 d);

void func_0210e294(u32 sel0, u32 v)
{
    u32 sel = sel0;
    u8 *buf;
    s32 t;
    u8 *g;
    buf = func_02030214(0x200, 0);
    func_02009594(buf, 0, 0x200);
    switch (sel) {
    case 0: sel = 0x2b00; break;
    case 1: sel = 0x2f00; break;
    case 2: sel = 0x3200; break;
    default: return;
    }
    t = func_0210dd54(v);
    g = data_02132634.fc + (((t >> 2) << 6) + (((u32)t << 30) >> 27)) * 0x20;
    func_02009650(g, buf, 0x80);
    func_02009650(g + 0x400, buf + 0x80, 0x80);
    func_02009650(g + 0x80, buf + 0x100, 0x80);
    func_02009650(g + 0x480, buf + 0x180, 0x80);
    func_020835f8(0x23, data_02132ae0.f1c + sel, buf, 0x200);
}
