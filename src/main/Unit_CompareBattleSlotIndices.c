#include "types.h"

typedef struct E {
    u8 pad[4];
    u8 battleSlotIndexPlusOne;
} E;

s32 Unit_CompareBattleSlotIndices(E **leftUnitEntry, E **rightUnitEntry)
{
    return (*leftUnitEntry)->battleSlotIndexPlusOne - (*rightUnitEntry)->battleSlotIndexPlusOne;
}
