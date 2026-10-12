#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*cb)(int); } A;

extern int func_020e8b6c(void);
extern void func_ov004_0213ae9c(void);
extern int _s32_div_f(int, int);
extern void func_ov004_02136bf0(void);
extern void func_ov004_02137b98(int, int);
extern void func_ov004_02139b44(int, void *);
extern void func_ov004_02134064(void);
extern void func_ov004_02133fb8(int);
extern void func_ov004_02139164(void);
extern int func_ov004_02136c70(void);
extern void func_ov004_02134510(int);
extern void func_ov004_02134814(void);

#pragma opt_strength_reduction off
void func_ov004_0213af10(A *arg, int b)
{
    int h;
    int i;

    *(u32 *)(data_ov004_0213e0c8.p + 0x60) = 0;
    func_ov004_0213ae9c();
    *(u8 *)(data_ov004_0213e0c8.p + 0x96c) = 0;
    *(s8 *)(data_ov004_0213e0c8.p + 0x96d) = (s8)b;
    *(s8 *)(data_ov004_0213e0c8.p + 0x96e) = (s8)b;
    *(u8 *)(data_ov004_0213e0c8.p + 0x96f) = 1;
    b = *(s32 *)(data_ov004_0213e0c8.p + 0xcc) - *(s8 *)(data_ov004_0213e0c8.p + 0x96d);
    if (b == 0) b = 1;
    h = _s32_div_f(0xf0, b);
    arg->cb(4);
    do {
        func_ov004_02136bf0();
        arg->cb(h);
        i = 1;
        goto cond;
body:
        func_ov004_02137b98(i, (s8) * (u32 *)(data_ov004_0213e0c8.p + i * 4 + 0x68));
        i++;
cond:
        if (i < func_020e8b6c()) goto body;
        func_ov004_02139b44(*(s8 *)(data_ov004_0213e0c8.p + 0x96d), 0);
        func_ov004_02134064();
        func_ov004_02133fb8(1);
        func_ov004_02139164();
        arg->cb(4);
        if (func_ov004_02136c70()) func_ov004_02134510(0x8008);
        func_ov004_02134814();
        *(s8 *)(data_ov004_0213e0c8.p + 0x96d) = *(s8 *)(data_ov004_0213e0c8.p + 0x96d) + 1;
        *(s8 *)(data_ov004_0213e0c8.p + 0x96e) = *(s8 *)(data_ov004_0213e0c8.p + 0x96e) + 1;
    } while (*(s8 *)(data_ov004_0213e0c8.p + 0x96d) < *(s32 *)(data_ov004_0213e0c8.p + 0xcc));
    *(u8 *)(data_ov004_0213e0c8.p + 0x96f) = 0;
    arg->cb(2);
}
