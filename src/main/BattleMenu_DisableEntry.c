#include "battle_menu_choice.h"
extern s32 BitArray_Set(u8 *bitArray, s32 i, s32 b);
s32 BattleMenu_DisableEntry(BattleMenuChoiceHost *choiceHost, s32 choiceIndex)
{
    return BitArray_Set(choiceHost->disabledChoiceBits, choiceIndex, 1);
}
