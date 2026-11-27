#include "types.h"
typedef struct { u16 a, b; } T;
extern const T data_02119d0c[];
extern const T data_02119cf8[];
typedef struct { u8 pad[0x10]; s16 f10; s16 f12; s16 f14; u8 f16; u8 f17; u8 f18; u8 f19; } E;
extern void SpriteFrame_DrawAtFullAlpha(u32, u32, s32, s32, s32, u32, u32, u32);
void UnitActorManager_DrawFrameSequenceEntry(u8 *a, E *e)
{
    const T *t;
    if (e->f19 & 2) t = data_02119d0c; else t = data_02119cf8;
    SpriteFrame_DrawAtFullAlpha(*(u32 *)(a + 0x74), t[e->f17].a, e->f10, e->f12, e->f14, 1, 0, 0x16);
}
