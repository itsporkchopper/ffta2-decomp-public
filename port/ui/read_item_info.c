#include "read_item_info.h"

#include "ram.h"

/* The permission page's getters are all reads only (each read 2026-12-01:
 * JobLabel_GetUnitTypes.c, UnitData_GetProperty.c (no stores),
 * SystemData_GetUnitTypeRequirementRecord.c, SystemDataTableLoads.c
 * SystemData_GetTable, UnitType_GetData.c, UnitRoster_FindByProperty.c,
 * Unit_GetProperty.c, SaveData_GetFlag.c, BitArray_Test.c). */
enum {
    ITEM_INFO = 0x02132634,  /* gItemInfoState: +4 item, +0x20 / +0x28 the permission page */
    JOB_LABELS = 0x0211e894, /* gJobLabelIdsByAtlasIndexStorage, byte[57], 0-terminated */
};

int item_info_permission_page(void)
{
    return ui_read32(ITEM_INFO + 0x20) == 1 && ui_read32(ITEM_INFO + 0x28) == 1;
}

int item_info_item(void)
{
    return ui_read16(ITEM_INFO + 4);
}

int item_info_read_jobs(int item, ItemJob *jobs, int max)
{
    uint32_t record = ItemData_GetRecord(item);
    int type = ui_in_main_ram(record, 2) ? ui_read16(record) : 0;
    int n = 0;
    for (int i = 0; i < ITEM_JOBS_MAX - 1 && n < max; i++) {
        int label = ui_read8(JOB_LABELS + (uint32_t)i);
        if (!label)
            break;
        uint32_t types = JobLabel_GetUnitTypes(label);
        if (!ui_in_main_ram(types, 4))
            break;
        ItemJob *j = &jobs[n++];
        j->label = label;
        j->unit_type = ui_read8(types);
        int index = (int)(UnitData_GetProperty(0, (uint32_t)j->unit_type, 0x87) & 0xff);
        uint32_t req = SystemData_GetUnitTypeRequirementRecord(index);
        int flag = ui_in_main_ram(req, 5) ? ui_read16(req) : 0;
        int template_id = ui_in_main_ram(req, 5) ? ui_read8(req + 4) : 0;
        if (j->unit_type == 0x91)
            j->available = UnitRoster_FindByProperty(4, 7) != 0;
        else
            j->available = (!flag || SaveData_GetFlag((unsigned int)flag)) &&
                           (!template_id || UnitRoster_FindByProperty(4, (unsigned int)template_id) != 0);
        j->permission = j->available && item ? (int)UnitData_GetProperty(0, (uint32_t)j->unit_type, type + 0x8f) : 0;
    }
    return n;
}
