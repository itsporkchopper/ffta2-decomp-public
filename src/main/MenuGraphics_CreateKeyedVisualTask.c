#include "types.h"

typedef struct O { u32 f0, f4; void *f8; u32 fc, f10; u8 pad[0xa4]; u8 f0b : 1; } O;
typedef struct P { u32 f0, f4, f8; } P;
extern void *Mem_AllocSigned(s32 a, s32 b);
extern void MenuGraphics_ClearKeyedVisualState(void *p);
extern P *Task_Create(s32 a, void (*fn)(void), s32 b, s32 c);
extern void DList_Append(void *o, void *d);
extern void MenuGraphics_RunKeyedVisualTask(void);
extern u8 gMenuGraphicsKeyedVisualListHead;

void MenuGraphics_CreateKeyedVisualTask(u32 a, u32 b, u32 c, u32 d)
{
    O *o;
    P *p;
    o = Mem_AllocSigned(3, 0xbc);
    MenuGraphics_ClearKeyedVisualState(o);
    o->f8 = Task_Create(3, MenuGraphics_RunKeyedVisualTask, 0x1000, 0xb9);
    ((P *)o->f8)->f8 = (u32)o;
    o->f10 = d;
    if (a != 0) {
        o->fc = a;
        o->f0b = 0;
    } else {
        o->fc = c | (b << 16);
        o->f0b = 1;
    }
    DList_Append(o, &gMenuGraphicsKeyedVisualListHead);
}
