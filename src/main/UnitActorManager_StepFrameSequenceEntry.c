#include "types.h"
typedef struct { u16 a, b; } T;
extern const T gUnitActorAlternateFrameSequence[];
extern const T gUnitActorDefaultFrameSequence[];
typedef struct { u8 pad[0x16]; u8 f16; u8 f17; u8 f18; u8 f19; } E;
extern u32 List_Remove(u32);
void UnitActorManager_StepFrameSequenceEntry(u8 *a, E *e)
{
    const T *t;
    if (e->f19 & 2) t = gUnitActorAlternateFrameSequence; else t = gUnitActorDefaultFrameSequence;
    if (e->f16 != 0) {
        e->f16--;
        return;
    }
    e->f17 = e->f18;
    e->f16 = t[e->f18].b;
    if (t[e->f18].a != 0xffff) {
        e->f18++;
        return;
    }
    e->f19 = 0;
    *(u32 *)(a + 0x70) = List_Remove(*(u32 *)(a + 0x70));
}
