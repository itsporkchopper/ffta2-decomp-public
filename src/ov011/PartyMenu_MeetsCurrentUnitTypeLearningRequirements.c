#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
} Ent;

extern s32 Unit_GetProperty(void *, s32);
extern Ent *PartyMenu_FindUnitTypeChoiceMetadata(u32);
extern s32 Unit_SummarizeAbilityGroupLearning(void *, u8, void *);

s32 PartyMenu_MeetsCurrentUnitTypeLearningRequirements(void *obj) {
    Ent *e = PartyMenu_FindUnitTypeChoiceMetadata((u8)Unit_GetProperty(obj, 6));
    if (e->b6 != 0 && e->b7 != 0) {
        if (Unit_SummarizeAbilityGroupLearning(obj, e->b6, 0) < e->b7) {
            return 0;
        }
    }
    if (e->b8 != 0 && e->b9 != 0) {
        if (Unit_SummarizeAbilityGroupLearning(obj, e->b8, 0) < e->b9) {
            return 0;
        }
    }
    return 1;
}
