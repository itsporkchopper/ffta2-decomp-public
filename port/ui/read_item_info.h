/* Item Info's state that the shop and the party share (gItemInfoState,
 * docs/native/views/shop.md section 1, party.md "Item Info pages"). Reads
 * only, plus the permission page's getters (read_item_info.c lists them). */
#ifndef PORT_UI_READ_ITEM_INFO_H
#define PORT_UI_READ_ITEM_INFO_H

#include <stdint.h>

#include "item_info.h"

/* Item Info shows the permission page (gItemInfoState +0x20 and +0x28 both 1). */
int item_info_permission_page(void);
/* Item Info's item (gItemInfoState +4). */
int item_info_item(void);
/* ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps
 * (ItemInfoEquipmentPermissionView.c:62-150) for ITEM, without the
 * tilemaps: up to MAX jobs, the count returned. */
int item_info_read_jobs(int item, ItemJob *jobs, int max);

/* the getters it calls (the runtime links the game's; tests stub them) */
uint32_t ItemData_GetRecord(int item);
uint32_t JobLabel_GetUnitTypes(int label);
unsigned int UnitData_GetProperty(uint32_t template_index, uint32_t unit_type, int property);
uint32_t SystemData_GetUnitTypeRequirementRecord(int index);
int SaveData_GetFlag(unsigned int flag);
uint32_t UnitRoster_FindByProperty(unsigned int property, unsigned int value);

#endif
