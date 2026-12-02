#ifndef FFTA2_ENTRY_STATE_H
#define FFTA2_ENTRY_STATE_H

#include "types.h"
#include "assert_size.h"

/*
 * Saved menu entry (quest) state: 0x200 records of 4 bytes in the main
 * save block at +0x2a90, one per MenuEntryDefinition (entry_data.h, table
 * 11). MenuWidget_GetSavedEntryRecord returns record entryId, or 0 for
 * entryId >= 0x200 (MenuWidgetSavedEntryStateRuntime.c:71-75). This is
 * save data, not the ROM table: MenuWidget_ClearTypeThreeSavedEntryRecord
 * zero-fills the 4 bytes (MenuWidgetSavedEntryStateRuntime.c:81).
 *
 * Fields carry the file:line of a reader or writer; unk_ fields are bits
 * no source names. The getter prototype stays in each source (callers
 * declare it with different return types), as with battle_context.h.
 */

#define MENU_WIDGET_SAVED_ENTRY_COUNT 0x200
#define MENU_WIDGET_SAVED_ENTRY_RECORD_SIZE 4
#define MENU_WIDGET_SAVED_ENTRY_MAPPING_ALL_CHOICES 0xfe

typedef struct MenuWidgetSavedEntryRecord {
    u8 state : 4;                   /* 0x00 bits 0-3, 0-14: written whole-byte by MenuWidget_TransitionEntryState */
                                    /*      (MenuWidgetEntryFilteringRuntime.c:331,366); MenuWidget_GetSavedEntryState.c:6 */
    u8 resultCode : 3;              /* 0x00 bits 4-6: MenuWidget_SetSavedEntryResultCode.c:7-8, */
                                    /*      MenuWidget_GetSavedEntryResultCode.c:6; group codes 2, 4-6 MenuWidgetSavedEntryStateRuntime.c:147-151 */
    u8 unk_00_7 : 1;                /* 0x00 bit 7 */
    u8 countdown;                   /* 0x01 days left, decremented per calendar day: MenuWidget_UpdateEntryStateForCalendarDay.c:20-21; */
                                    /*      set from countdownStart MenuWidget_StartEntryCountdown.c:12; MenuWidget_GetSavedEntryDisplayValue.c:5 */
    u8 stateOrder;                  /* 0x02 order within the state's filter, set on transition MenuWidgetEntryFilteringRuntime.c:361; */
                                    /*      compacted :298,312,336; MenuWidget_GetSavedEntryStateOrder.c:5 */
    union {
        u8 mappingSelector;         /* 0x03 outside states 7, 8, 12: location node id, or 0xfe = the six choice codes */
                                    /*      (MenuWidget_ExpandEntryMappingSelector, MenuWidgetEntryFilteringRuntime.c:606-620); */
                                    /*      MenuWidget_UpdateEntryMappedFlagsAndBytes.c:36,38,63, MenuWidget_FindFirstEntryMappedToValue.c:21-23 */
        u8 evaluationSummary;       /* 0x03 in states 7, 8, 12: one byte copied in and out, MenuWidget_StoreEntryEvaluationSummary.c:9-10, */
                                    /*      MenuWidget_ReadEntryPreviewSummaryByte.c:10-11; bits 0-2 a count, bits 3-4 a code */
                                    /*      (ClanPub_ApplyEntryEvaluationResults.c:26-27, MenuWidget_InitializeEntryPreview.c:21-22) */
                                    /* The state split is the readers' gates (FindFirst :21, Store :9, Read :10); */
                                    /* MenuWidget_ProcessExpiredEntryGroupCountdown.c:14 zeroes the byte on its way to */
                                    /* state 12, spelled mappingSelector; which use it ends there is unproven. */
    };
} MenuWidgetSavedEntryRecord;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetSavedEntryRecord, MENU_WIDGET_SAVED_ENTRY_RECORD_SIZE);

#endif
