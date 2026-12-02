#ifndef BATTLE_MENU_CHOICE_BUILDER_H
#define BATTLE_MENU_CHOICE_BUILDER_H

#include "types.h"

typedef s32 (*BattleMenuChoiceBuilder)(void *choiceHost, void *listConfiguration, u8 *choiceListData);
extern const BattleMenuChoiceBuilder gBattleMenuChoiceBuilders[13];

s32 BattleMenu_BuildRootChoiceEntries(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildAbilityGroupChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildSelectedGroupAbilityChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildItemCategoryChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildAvailableItemChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildFilteredLoadoutAbilityChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildUniqueFilteredLoadoutAbilityChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildUnitDataGroupChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildPowerOfTenValueChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildGroup87AbilityChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildFilteredUnitChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);
s32 BattleMenu_BuildAlternateUnitAbilityChoices(void *choiceHost, void *listConfiguration, u8 *choiceListData);

#endif
