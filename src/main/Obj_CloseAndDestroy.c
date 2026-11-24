#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
extern void Obj_RequestCloseById(u32 a);
extern u32 Obj_GetStateById(u32 a);
extern void Obj_DestroyById(u32 *p);

void Obj_CloseAndDestroy(T *t, u32 *p, s32 flag)
{
    if (flag == 0) {
        Obj_RequestCloseById(*p);
    }
    for (;;) {
        if (Obj_GetStateById(*p) == 5) break;
        t->f0c(1);
    }
    Obj_DestroyById(p);
}
