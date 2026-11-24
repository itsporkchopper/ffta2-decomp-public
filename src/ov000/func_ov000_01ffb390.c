#include "types.h"

typedef struct { u32 a, b, c, type; } ElemB;
typedef struct { u32 a, b, c; } ElemA;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    ElemA *a;
    u32 capA;
    u32 na;
    ElemB *b;
    u32 capB;
    u32 nb;
} Ctx;
extern Ctx *data_027e1070;
extern void func_ov000_01ffada4(void);
extern void G3X_SetToonTable(void *);
extern void func_02041890(void);
extern u8 data_027e1134[];

void func_ov000_01ffb390(s32 x) {
    func_ov000_01ffada4();
    G3X_SetToonTable(data_027e1134);
    if (x != 0) {
        *(vu32 *)0x4000540 = 1;
    }
    func_02041890();
    data_027e1070->f8 = data_027e1070->f0;
    data_027e1070->na = 0;
    data_027e1070->nb = 0;
}
