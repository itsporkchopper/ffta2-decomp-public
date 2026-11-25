#include "types.h"

typedef struct { u8 pad[0xc]; u8 *f0c; u32 f10; u32 f14; u32 f18; } A;
typedef struct { A *f0; u8 *f4; } B;

extern void BattleVisual_QueueUnitValueIndicators(void *a, void *b, void *c);
extern void BattleVisual_ApplyUnitVisualStateRecord(u32 a, void *b, u32 c, void *d, u32 e, void *f, u32 g, u32 h);
extern s32 Mem_Free(void *p);

s32 BattleVisual_ApplyDisplacementStepVisuals(void *a, B *b) {
    u8 buf[8];
    BattleVisual_QueueUnitValueIndicators(a, b->f4, a);
    BattleVisual_ApplyUnitVisualStateRecord(b->f0->f14, a, *(u32 *)(b->f0->f0c + 0x38), b->f4, 0, buf, b->f0->f18, 0xff);
    return Mem_Free(b);
}
