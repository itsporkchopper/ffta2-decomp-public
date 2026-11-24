#include "types.h"

#pragma opt_strength_reduction off
typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

extern s32 data_0211be7c;
extern u8 data_02127d04[];
extern u8 data_02127cfc[];
extern struct {
    E e[32];
    s32 n;
} data_02127d0c;

extern void func_02021458(void *);
extern void func_020276b8(u32);
extern s32 Scene_GetCurrentId(void);
extern s32 Scene_GetSubmode(void);
extern void Mem_SetAllocMode(u32);
extern void func_02036c8c(u32);
extern void func_02021af4(void);
extern void func_02036c9c(void);
extern void Mem_ResetAllocMode(void);
extern void func_020d0ef0(void);
extern void func_020d0f5c(void);
extern void func_020d0f88(void);

void func_02021490(void)
{
    s32 i;
    E *p;

    data_0211be7c = 1;
    func_02021458(data_02127d04);
    func_02021458(data_02127cfc);
    i = 0;
    goto cond;
body:
    p = &data_02127d0c.e[i];
    p->a = 0;
    p->b = 0;
    i++;
cond:
    if (i < 32) goto body;
    data_02127d0c.n = 0;
    func_020276b8(2);
    if (Scene_GetCurrentId() == 2 && Scene_GetSubmode() != 2 && Scene_GetSubmode() != 3
        && Scene_GetSubmode() != 4 && Scene_GetSubmode() != 5 && Scene_GetSubmode() != 6
        && Scene_GetSubmode() != 7 && Scene_GetSubmode() != 8) {
        Mem_SetAllocMode(2);
        func_02036c8c(0);
        func_02021af4();
        func_02036c9c();
        Mem_ResetAllocMode();
        return;
    }
    if (Scene_GetCurrentId() == 4 || Scene_GetCurrentId() == 6) {
        Mem_SetAllocMode(3);
        func_020d0ef0();
        Mem_ResetAllocMode();
    } else if (Scene_GetCurrentId() == 5) {
        Mem_SetAllocMode(3);
        func_020d0f5c();
        Mem_ResetAllocMode();
    } else if (Scene_GetCurrentId() == 9) {
        Mem_SetAllocMode(2);
        func_02036c8c(0);
        func_020d0f88();
        func_02036c9c();
        Mem_ResetAllocMode();
    }
}
