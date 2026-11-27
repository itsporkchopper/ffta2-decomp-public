#include "types.h"
typedef struct { u8 pad[0xf]; u8 f0f; u8 pad2[8]; u32 f14; u32 f18; } O;
typedef struct { u32 f0; u32 f4; O *o; } H;
typedef struct { H *f0; } G;
typedef struct { u8 pad[0x14]; u32 f14; s32 f : 1; } O2;
extern G *gEventScriptManagerControl;
extern void EventScript_NoopTaskIndexCleanup(u8);
extern void EventScript_ClearTaskIndexRecord(u8);
extern void Mem_Free();
extern void Task_Kill();
void EventScript_DestroyTask(H *h)
{
    O2 *o;
    if (h == (H *)-1) return;
    o = (O2 *)h->o;
    EventScript_NoopTaskIndexCleanup(((u8 *)o)[0xf]);
    EventScript_ClearTaskIndexRecord(((u8 *)o)[0xf]);
    if (o->f != 0) {
        Mem_Free(o->f14);
        o->f = 0;
    }
    if (h == gEventScriptManagerControl->f0) gEventScriptManagerControl->f0 = 0;
    Mem_Free(o);
    h->o = 0;
    Task_Kill(h);
}
