#include "battle_menu_choice_builder.h"

const BattleMenuChoiceBuilder gBattleMenuChoiceBuilders[13] = {
    BattleMenu_BuildRootChoiceEntries,
    BattleMenu_BuildAbilityGroupChoices,
    BattleMenu_BuildSelectedGroupAbilityChoices,
    BattleMenu_BuildItemCategoryChoices,
    BattleMenu_BuildAvailableItemChoices,
    BattleMenu_BuildFilteredLoadoutAbilityChoices,
    BattleMenu_BuildFilteredLoadoutAbilityChoices,
    BattleMenu_BuildUniqueFilteredLoadoutAbilityChoices,
    BattleMenu_BuildUnitDataGroupChoices,
    BattleMenu_BuildPowerOfTenValueChoices,
    BattleMenu_BuildGroup87AbilityChoices,
    BattleMenu_BuildFilteredUnitChoices,
    BattleMenu_BuildAlternateUnitAbilityChoices,
};
