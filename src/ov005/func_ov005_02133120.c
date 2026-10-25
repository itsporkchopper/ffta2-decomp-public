#include "types.h"
#pragma opt_common_subs off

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
extern void func_02101bc0(void *, u32, u32);

void func_ov005_02133120(s32 x)
{
    S *s;

    s = data_ov005_02138dc0;
    func_02009594(&s->b0, 0, 0x24);
    s->b0.a = -1;
    s->b0.b = 5;
    s = data_ov005_02138dc0;
    func_02009594(&s->b1, 0, 0x24);
    s->b1.a = -1;
    s->b1.b = 5;
    data_ov005_02138dc0->b0.flag |= 1;
    data_ov005_02138dc0->b0.b = x;
    data_ov005_02138dc0->b1.flag |= 1;
    data_ov005_02138dc0->b1.b = x;
    s = data_ov005_02138dc0;
    func_02009594(&s->b2, 0, 0x24);
    s->b2.a = -1;
    s = data_ov005_02138dc0;
    func_02009594(&s->b3, 0, 0x28);
    s->b3.a = -1;
    s->b3.b = 5;
    data_ov005_02138dc0->b3.flag = 1;
    data_ov005_02138dc0->b3.b = x;
    s = data_ov005_02138dc0;
    func_02009594(&s->b4, 0, 0x28);
    s->b4.a = -1;
    s->b4.b = 5;
    data_ov005_02138dc0->b4.flag = 1;
    data_ov005_02138dc0->b4.b = x;
    s = data_ov005_02138dc0;
    func_02009594(&s->b5, 0, 0x28);
    s->b5.a = -1;
    s->b5.b = 5;
    data_ov005_02138dc0->b5.flag = 1;
    data_ov005_02138dc0->b5.b = x;
    s = data_ov005_02138dc0;
    func_02009594(&s->b6, 0, 0x28);
    s->b6.a = -1;
    s->b6.b = 5;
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
