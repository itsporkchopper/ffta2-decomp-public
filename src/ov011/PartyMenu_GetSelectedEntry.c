#include "types.h"

typedef struct {
    u8 pad[0x6c];
    void **selectedEntryRecord;
} PartyMenuSelectionContextAccess;

void *PartyMenu_GetSelectedEntry(u8 *self) {
    PartyMenuSelectionContextAccess *context = *(PartyMenuSelectionContextAccess **)(self + 0x84);
    if (context->selectedEntryRecord != 0) {
        return *context->selectedEntryRecord;
    }
    return 0;
}
