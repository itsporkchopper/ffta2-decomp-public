#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
typedef struct { u16 a; u16 b; u32 c; O *d; } W;
extern void Task_ResumeAfterInputOrTimeout(void);
extern W *Task_Create(u32 a, void (*f)(void), u32 b);
extern void Task_Pause(O *o);
void Task_WaitForInputOrTimeout(O *o, u16 a, u16 b, u32 c, u32 e)
{
    W w;
    *(W **)((u8 *)Task_Create(5, Task_ResumeAfterInputOrTimeout, 0x100) + 8) = &w;
    w.d = o;
    w.a = a;
    w.b = b;
    w.c = e;
    Task_Pause(o);
    o->f(1);
}
