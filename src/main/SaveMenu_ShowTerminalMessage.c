#include "types.h"

extern void Pad_Disable(void);
extern void Touch_Disable(void);
extern void Obj_ShowMessageAndWaitForClose(void *a, void *b, u32 c, u32 d, u32 e, u32 f, u32 g);

typedef struct { u8 pad[0xc]; void (*fn)(u32 a); } O;

void SaveMenu_ShowTerminalMessage(O *o, void *b)
{
    Pad_Disable();
    Touch_Disable();
    Obj_ShowMessageAndWaitForClose(o, b, 0x40, 0, 8, 0, 0);
    for (;;) {
        o->fn(1);
    }
}
