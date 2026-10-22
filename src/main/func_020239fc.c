#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    s8 st;
    u8 pad[3];
} E;

extern u8 data_02127f28[];
extern s32 func_0204a204(u32);
extern void func_0204a26c(u32);
extern s32 func_02023b38(E *);
extern s32 func_02023b74(u32, E *);
extern void func_020275a0(u32);
extern void func_020276fc(u32);

s32 func_020239fc(E *e)
{
    switch (e->st) {
    case 0:
        return 0;
    case 1:
        e->a = 0;
        e->st = 0;
        return 1;
    case 2:
        if (func_0204a204(e->e) != 0) {
            func_02023b38(e);
            data_02127f28[0xe4] = 0;
            return 1;
        }
        func_0204a26c(e->e);
        e->st = 4;
        return 0;
    case 3:
        func_02023b38(e);
        data_02127f28[0xe4] = 0;
        return 1;
    case 4:
        return 0;
    case 5:
        if (func_02023b74(e->b, e) == 0) {
            func_020275a0(e->c);
        }
        e->a = 0;
        e->st = 0;
        return 1;
    case 6:
        func_020276fc(e->d);
        if (func_02023b74(e->b, e) == 0) {
            func_020275a0(e->c);
            e->d = 0;
        }
        e->a = 0;
        e->st = 0;
        return 1;
    case 7:
        return 0;
    default:
        return 0;
    }
}
