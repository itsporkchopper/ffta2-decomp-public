#ifndef FFTA2_MENU_GRAPHICS_UNIT_STRIP_STORAGE_H
#define FFTA2_MENU_GRAPHICS_UNIT_STRIP_STORAGE_H

#include "menu_graphics_unit_strip_control.h"
#include "menu_graphics_unit_strip_selection.h"
#include "menu_graphics_unit_strip_presentation.h"
#include "menu_graphics_unit_strip_motion.h"
#include "menu_graphics_unit_strip_slot.h"
#include "menu_graphics_unit_strip_shift.h"
#include "menu_graphics_unit_strip_transition.h"
#include "menu_graphics_unit_preview.h"

typedef struct MenuGraphicsUnitStripStorage {
    MenuGraphicsUnitStripSlot slots[MENU_GRAPHICS_UNIT_STRIP_SLOT_COUNT];
    MenuGraphicsUnitStripMotionState motion;
    MenuGraphicsUnitListTransition unitListTransition;
    MenuGraphicsQueuedUnitStripShift queuedShifts[MENU_GRAPHICS_QUEUED_UNIT_STRIP_SHIFT_COUNT];
    u8 propertyIconStates[9];
    u8 propertyIconStatesResetGap[3];
    MenuGraphicsUnitStripPresentationState presentation;
    MenuGraphicsUnitStripPresentationBytes presentationBytes;
    MenuGraphicsUnitStripMarkerState marker;
    u8 unk_6ef[5];
    MenuGraphicsCollectedUnitStripState collected;
    MenuGraphicsUnitPreviewState previews[MENU_GRAPHICS_UNIT_PREVIEW_COUNT];
    MenuGraphicsUnitStripControlState control;
} MenuGraphicsUnitStripStorage;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripStorage, 0x868);

extern MenuGraphicsUnitStripStorage gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;

#endif
