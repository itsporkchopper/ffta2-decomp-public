#include "types.h"

typedef struct S { u8 pad[0x34]; void *p; } S;
typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
extern S *data_ov005_02138dc0;
extern void Pad_ClearPressed(void);
extern u32 Pad_GetPressed(void);
extern s32 func_02053574(void *);
extern u32 func_020ca450(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 func_020ca90c(s32, u8, u8);
extern void func_020ca4ac(void);
extern void Obj_FindById(void *);
extern void func_0204ff50(void);

void func_ov005_0213627c(C *c)
{
    u8 x, y;
    u32 r;
    Pad_ClearPressed();
    for (;;) {
        if (func_02053574(data_ov005_02138dc0->p) == 8) {
            Pad_ClearPressed();
            return;
        }
        r = Pad_GetPressed();
        if (func_020ca450() & 2) {
            if (Touch_GetPos(&x, &y) != 0) {
                if (func_020ca90c(0, x, y) == 0) {
                    func_020ca4ac();
                    r = 1;
                }
            }
        }
        if (r & 1) {
            Obj_FindById(data_ov005_02138dc0->p);
            func_0204ff50();
        }
        c->cb(1);
    }
}
