#include "types.h"

void UiSequence_AppendCommand(u8 *sequenceObject, u8 commandType, u32 operand)
{
    (*(u8 **)(sequenceObject + 0x9c))[sequenceObject[0xa0] * 8] = commandType;
    *(u32 *)(*(u8 **)(sequenceObject + 0x9c) + sequenceObject[0xa0] * 8 + 4) = operand;
    sequenceObject[0xa0] = sequenceObject[0xa0] + 1;
}
