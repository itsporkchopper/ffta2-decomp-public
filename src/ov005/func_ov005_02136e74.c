#include "types.h"

typedef struct X { u8 a, b, c, d, p[4]; } X;
typedef struct B { u8 pad[0x9f]; u8 x : 5; u8 f5 : 1; u8 f6 : 1; u8 f7 : 1; u8 f8 : 1; } B;
typedef struct G { u8 pad[0x3e8]; s32 idx; } G;
typedef struct E { u8 p[4]; u16 w4; } E;
extern X data_021318ac[];
extern X data_021318ad[];
extern X data_021318ae[];
extern X data_021318af[];
extern u32 data_02131cd8;
extern G *data_ov005_02138dc0;
extern s32 func_020d0c50(s32);
extern void func_ov005_02136c38(s32, u8 *, u8 *, u8 *, u8 *);
extern B *func_020e89a0(void);
extern E *func_020cb7a8(s32);

#pragma opt_strength_reduction off
void func_ov005_02136e74(void)
{
    u8 a, b, c, d;
    B *p;
    {
        s32 i = 0;
        goto c1;
    b1:
        data_021318ac[i].a = 0;
        data_021318ad[i].a = 0;
        data_021318ae[i].a = 0;
        data_021318af[i].a = 0;
        i++;
    c1:
        if (i < 6) goto b1;
    }
    func_ov005_02136c38(func_020d0c50(0x16), &a, &b, &c, &d);
    {
        s32 i = 0;
        goto c2;
    b2:
        data_021318ac[i].a = a;
        data_021318ad[i].a = b;
        data_021318ae[i].a = c;
        data_021318af[i].a = d;
        i++;
    c2:
        if (i < 6) goto b2;
    }
    p = func_020e89a0();
    if (p->f5) data_021318ac[0].a++;
    if (p->f6) data_021318ac[0].b++;
    if (p->f7) data_021318ac[0].c++;
    if (p->f8) data_021318ac[0].d++;
    data_02131cd8 = func_020cb7a8(data_ov005_02138dc0->idx)->w4;
}
#pragma opt_strength_reduction reset
