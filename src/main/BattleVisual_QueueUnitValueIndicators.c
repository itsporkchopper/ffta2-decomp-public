#include "types.h"

typedef struct { u8 x; u8 type; s16 value; } UnitValueEntryAccess;
typedef struct { u8 pad[4]; u16 f4; u16 pad6; u16 entryCount : 8; u16 b8 : 1; u16 queueForReferenceUnit : 1; u16 rest : 6; u16 padA; UnitValueEntryAccess entries[1]; } UnitValueListAccess;

extern s32 EventScript_GetSceneMode(void);
extern s32 abs(s32 x);
extern void BattleVisual_QueueUnitValueIndicator(void *unit, s32 value, u32 c, s32 d);

static inline s32 is16(void) { return EventScript_GetSceneMode() == 0x10; }

void BattleVisual_QueueUnitValueIndicators(void *unit, UnitValueListAccess *step, void *referenceUnit) {
    s32 i;
    s32 entryCount;
    if (is16() != 0) return;
    if (step->f4 & 0x4000) return;
    if (!(step->f4 & 1)) return;
    entryCount = step->entryCount;
    i = 0;
    goto cond;
body:
    switch (step->entries[i].type) {
    case 1:
        BattleVisual_QueueUnitValueIndicator(unit, abs(step->entries[i].value), step->f4 & 0x2000, 0);
        break;
    case 2:
        BattleVisual_QueueUnitValueIndicator(unit, abs(step->entries[i].value), step->f4 & 0x2000, 1);
        break;
    }
    if (referenceUnit != 0 && step->queueForReferenceUnit != 0) {
        BattleVisual_QueueUnitValueIndicator(referenceUnit, abs(step->entries[i].value), step->f4 & 0x2000, 1);
    }
    i++;
cond:
    if (i < entryCount) goto body;
}
