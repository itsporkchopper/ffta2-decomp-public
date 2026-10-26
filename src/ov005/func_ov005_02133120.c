#include "types.h"

typedef struct { u8 pad0[0x18]; s32 a; s32 b; u32 flag; } B24;
typedef struct { u8 pad0[0x1c]; s32 a; s32 pad; } B2;
typedef struct { u8 pad0[0x1c]; s32 a; s32 b; u32 flag : 1; } B28;
typedef struct {
    u8 pad0[0x48];
    B24 b0;
    B24 b1;
    B2 b2;
    B28 b3;
    B28 b4;
    B28 b5;
    B28 b6;
} S;

extern S *data_ov005_02138dc0;
extern void func_02009594(void *, u32, u32);
extern void func_02101bc0(void *, s32, s32);

void func_ov005_02133120(s32 x)
{
    B24 *p;
    B2 *r;
    B28 *q;

    p = &data_ov005_02138dc0->b0;
    func_02009594(p, 0, 0x24);
    p->a = -1;
    p->b = 5;
    p = &data_ov005_02138dc0->b1;
    func_02009594(p, 0, 0x24);
    p->a = -1;
    p->b = 5;
    data_ov005_02138dc0->b0.flag |= 1;
    data_ov005_02138dc0->b0.b = x;
    data_ov005_02138dc0->b1.flag |= 1;
    data_ov005_02138dc0->b1.b = x;
    r = &data_ov005_02138dc0->b2;
    func_02009594(r, 0, 0x24);
    r->a = -1;
    q = &data_ov005_02138dc0->b3;
    func_02009594(q, 0, 0x28);
    q->a = -1;
    q->b = 5;
    data_ov005_02138dc0->b3.flag = 1;
    data_ov005_02138dc0->b3.b = x;
    q = &data_ov005_02138dc0->b4;
    func_02009594(q, 0, 0x28);
    q->a = -1;
    q->b = 5;
    data_ov005_02138dc0->b4.flag = 1;
    data_ov005_02138dc0->b4.b = x;
    q = &data_ov005_02138dc0->b5;
    func_02009594(q, 0, 0x28);
    q->a = -1;
    q->b = 5;
    data_ov005_02138dc0->b5.flag = 1;
    data_ov005_02138dc0->b5.b = x;
    q = &data_ov005_02138dc0->b6;
    func_02009594(q, 0, 0x28);
    q->a = -1;
    q->b = 5;
    data_ov005_02138dc0->b6.flag = 1;
    data_ov005_02138dc0->b6.b = x;
    func_02101bc0(&data_ov005_02138dc0->b0, 0x50, 2);
    func_02101bc0(&data_ov005_02138dc0->b1, 0x57, 2);
    func_02101bc0(&data_ov005_02138dc0->b2, 0x4f, 2);
    func_02101bc0(&data_ov005_02138dc0->b3, 0x54, 2);
    func_02101bc0(&data_ov005_02138dc0->b4, 0x55, 2);
    func_02101bc0(&data_ov005_02138dc0->b5, 0x56, 2);
    func_02101bc0(&data_ov005_02138dc0->b6, 0x53, 2);
}
