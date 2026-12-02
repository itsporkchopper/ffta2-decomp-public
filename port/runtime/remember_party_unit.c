#include "gameplay_qol.h"
#include "party_menu_scope.h"

#include <stdint.h>

#include "window.h"

extern void khdays_impl_PartyMenu_ImportUnitListState(khdays_ref context);
extern void (*khdays_route_PartyMenu_ImportUnitListState)(khdays_ref context);
extern void khdays_impl_PartyMenu_FreeContext(void);
extern void (*khdays_route_PartyMenu_FreeContext)(void);
extern void khdays_impl_WorldMap_ResetMenuResumeStates(void);
extern void (*khdays_route_WorldMap_ResetMenuResumeStates)(void);
extern void khdays_impl_Scene_RequestChange(uint32_t scene);
extern void (*khdays_route_Scene_RequestChange)(uint32_t scene);
extern void PartyMenu_SelectUnitEntry(khdays_ref context, khdays_ref entry);
extern void MapCursor_SetTilePosition(uint32_t x, uint32_t y);
extern uint32_t Unit_EncodeStorageReference(khdays_ref unit);
extern uint32_t Unit_GetProperty(khdays_ref unit, int property);

enum {
    TITLE_SCENE = 9,
    PARTY_CONTEXT = 0x02143ca0, ENTRIES = 8, MAX_ENTRIES = 25,
    SELECTED_ENTRY = 0x6c, INITIAL_ENTRY = 0x70, ENTRY_COUNT = 0x608, ENTRY_TILE = 0x6e,
    TEMPLATE_ID = 4, RACE_ID = 5, NAME_ID = 9, LAST_ROSTER_REFERENCE = 24 << 16,
};

typedef struct {
    uint32_t storage, template, race, name;
} PartyMember;

static PartyMember remembered_member;

static PartyMember identify_member(khdays_ref entry)
{
    if (entry) {
        khdays_ref unit = *(const khdays_ref *)window_host(entry, 4);
        uint32_t storage = unit ? Unit_EncodeStorageReference(unit) : 0;
        if (storage && storage <= LAST_ROSTER_REFERENCE) {
            return (PartyMember){
                storage, Unit_GetProperty(unit, TEMPLATE_ID), Unit_GetProperty(unit, RACE_ID),
                Unit_GetProperty(unit, NAME_ID),
            };
        }
    }
    return (PartyMember){0};
}

static void remember_selected_member(void)
{
    if (gameplay_in_world_map_party()) {
        khdays_ref context = *(const khdays_ref *)window_host(PARTY_CONTEXT, 4);
        if (context) {
            khdays_ref entry = *(const khdays_ref *)window_host(context + SELECTED_ENTRY, 4);
            remembered_member = identify_member(entry);
        }
    }
    khdays_impl_PartyMenu_FreeContext();
}

static void restore_selected_member(khdays_ref context)
{
    khdays_impl_PartyMenu_ImportUnitListState(context);
    if (!remembered_member.storage || !gameplay_in_world_map_party())
        return;

    int count = *(const int8_t *)window_host(context + ENTRY_COUNT, 1);
    if (count <= 0 || count > MAX_ENTRIES)
        return;
    const khdays_ref *entries = window_host(context + ENTRIES, (size_t)count * sizeof(*entries));
    for (int i = 0; i < count; ++i) {
        khdays_ref entry = entries[i];
        PartyMember member = identify_member(entry);
        if (member.storage == remembered_member.storage && member.template == remembered_member.template &&
            member.race == remembered_member.race && member.name == remembered_member.name) {
            const uint8_t *tile = window_host(entry + ENTRY_TILE, 2);
            PartyMenu_SelectUnitEntry(context, entry);
            *(khdays_ref *)window_host(context + INITIAL_ENTRY, 4) = entry;
            MapCursor_SetTilePosition(tile[0], tile[1]);
            return;
        }
    }
}

static void reset_after_save_load(void)
{
    khdays_impl_WorldMap_ResetMenuResumeStates();
    remembered_member = (PartyMember){0};
}

static void reset_before_title(uint32_t scene)
{
    if (scene == TITLE_SCENE)
        remembered_member = (PartyMember){0};
    khdays_impl_Scene_RequestChange(scene);
}

void gameplay_install_remember_party_unit(void)
{
    khdays_route_PartyMenu_ImportUnitListState = restore_selected_member;
    khdays_route_PartyMenu_FreeContext = remember_selected_member;
    khdays_route_WorldMap_ResetMenuResumeStates = reset_after_save_load;
    khdays_route_Scene_RequestChange = reset_before_title;
}
