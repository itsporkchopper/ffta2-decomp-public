#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } G;
typedef struct { u32 pad[2]; u32 f8; } O;
extern G gMenuGraphicsControl;
extern O *Task_Create(s32 a, void *fn, u32 sz, u32 n);
extern void MenuTransition_RunTask(void *o);
s32 MenuTransition_Start(u32 a, O *b)
{
    if (gMenuGraphicsControl.f8 != 0) {
        return 0;
    }
    gMenuGraphicsControl.f8 = 1;
    if (b == 0) {
        O *o = Task_Create(3, MenuTransition_RunTask, 0x1000, 0xbc);
        o->f8 = a;
    } else {
        b->f8 = a;
        MenuTransition_RunTask(b);
    }
    return 1;
}
