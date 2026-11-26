#include "types.h"

extern u32 Obj_GetStateById(u32 a);
extern u32 Obj_GetChoiceIndexById(u32 a);

typedef struct { u32 a; u32 b; u32 c; void (*cb)(u32); } CB;

u32 Shop_WaitForChoiceConfirmation(CB *p, u32 q)
{
    for (;;) {
        u32 r = Obj_GetStateById(q);
        switch (r) {
        case 7:
            return Obj_GetChoiceIndexById(q) == 0;
        case 9:
            return 0;
        default:
            break;
        }
        p->cb(1);
    }
}
