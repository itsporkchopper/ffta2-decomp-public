#include "save_data.h"
extern SaveMenuOptionFlags *SaveData_GetMenuOptionFlags(void);
void SaveData_ClearMenuOptionFlags(void) {
    SaveData_GetMenuOptionFlags();
    SaveData_GetMenuOptionFlags()->alternateDirectionKeyMapping = 0;
    SaveData_GetMenuOptionFlags()->textRevealDelay = 0;
    SaveData_GetMenuOptionFlags()->hideDisallowedEquipmentCandidates = 0;
    SaveData_GetMenuOptionFlags()->showAbilityHelpMessage = 0;
}
