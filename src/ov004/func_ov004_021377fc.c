#include "types.h"

typedef struct St {
    u32 p[0x27a];
} St;
typedef struct Glob {
    u32 a;
    u32 b;
    St *s;
} Glob;

extern Glob data_ov004_0213e0c8;
extern u32 data_0212f280;
extern void func_ov004_02133e24(void);
extern void func_ov004_021342a0(void);
extern void func_020e0f6c(void);
extern int func_020b204c(int);
extern void func_0201dcb8(u32);
extern void func_020a2a64(int);
extern void func_02026e88(void);
extern void func_02083d20(void);
extern void func_020a3924(u32);
extern void func_020a2c4c(void);
extern void func_020a3cb8(void);
extern void func_020b1950(void);
extern void func_0203a800(void);
extern void func_0201f188();
extern void func_020a152c(void);

void func_ov004_021377fc(u32 *arg)
{
    func_ov004_02133e24();
    func_ov004_021342a0();
    func_020e0f6c();
    for (;;) {
        if (func_020b204c(0) != 0) break;
        ((void (*)(int))arg[3])(1);
    }
    func_0201dcb8(data_ov004_0213e0c8.s->p[0]);
    func_0201dcb8(data_ov004_0213e0c8.s->p[1]);
    func_0201dcb8(data_ov004_0213e0c8.s->p[2]);
    func_0201dcb8(data_ov004_0213e0c8.s->p[3]);
    func_0201dcb8(data_ov004_0213e0c8.s->p[4]);
    func_0201dcb8(data_ov004_0213e0c8.s->p[5]);
    func_0201dcb8(data_ov004_0213e0c8.s->p[6]);
    func_0201dcb8(data_ov004_0213e0c8.s->p[7]);
    func_020a2a64(8);
    func_02026e88();
    func_02083d20();
    func_020a3924(data_ov004_0213e0c8.s->p[9]);
    func_020a3924(data_ov004_0213e0c8.s->p[10]);
    func_020a3924(data_ov004_0213e0c8.s->p[11]);
    func_020a3924(data_0212f280);
    data_0212f280 = 0;
    func_020a2c4c();
    func_020a3cb8();
    func_020b1950();
    if (data_ov004_0213e0c8.s->p[0x17] != 0) {
        func_0203a800();
        func_0201f188();
        data_ov004_0213e0c8.s->p[0x17] = 0;
    }
    func_0201f188(data_ov004_0213e0c8.s->p[0x266]);
    func_0201f188((u32)data_ov004_0213e0c8.s);
    data_ov004_0213e0c8.s = 0;
    func_020a152c();
}
