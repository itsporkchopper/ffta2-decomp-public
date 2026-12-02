/* The game's interface sounds, by what its menus use them for. The kit
 * draws; it plays nothing itself. A host gives it a function that plays
 * (in the native port: the game's own Sound_PlayMenuEffect, which starts
 * sequence ID of SEQARC 0 of sound/common/menu_common.sdat,
 * Sound_PlayMenuEffect.c:4-8, SndPlayer.c:277-286) and kit code calls
 * kit_sound. Without a host function kit_sound does nothing. */
#ifndef PORT_KIT_SOUND_H
#define PORT_KIT_SOUND_H

/* Ids passed to Sound_PlayMenuEffect, named by the event at their call
 * sites. */
typedef enum {
    KIT_SOUND_CONFIRM = 1,        /* A on an enabled row (Obj_ProcessListInput.c:111; UiList_Create.c:31) */
    KIT_SOUND_SUMMARY_CLOSE = 3,  /* the unit summary closing (UiWindow_HandleUnitSummaryMessage.c:137) */
    KIT_SOUND_CANCEL = 4,         /* B (Obj_ProcessListInput.c:119; UiList_Create.c:32) */
    KIT_SOUND_WINDOW_CLOSE = 5,   /* a window closes (Obj_RequestClose.c:8) */
    KIT_SOUND_MAP_CURSOR = 6,     /* the map cursor moved a tile (MapCursor_HandleTileInput.c:180) */
    KIT_SOUND_MOVE = 8,           /* the selection moved; tab and page changes too (Obj_ProcessListInput.c:213-264) */
    KIT_SOUND_SWITCH = 9,         /* keyboard layout switched (NameEntryInputRuntime.c:640) */
    KIT_SOUND_ERROR = 10,         /* A on a disabled row, a refused action (Obj_ProcessListInput.c:106) */
    KIT_SOUND_PROMPT = 11,        /* a message or choice prompt appears (PartyMenu_BeginListMessage.c:16) */
    KIT_SOUND_WINDOW_OPEN = 12,   /* a window or panel opens (Obj_RequestOpen.c:8) */
    KIT_SOUND_GLYPH = 14,         /* one glyph of revealed text (TextEncodingAndInlineGraphics.c:669) */
    KIT_SOUND_DETAIL = 16,        /* the detail view toggled (ItemMenu_RunItemList.c:489-527) */
    KIT_SOUND_TEXT_BASE = 17,     /* + N: the text marker {sfx:N} (ObjMessageMarker.c:86) */
    KIT_SOUND_COUNT_DONE = 21,    /* a counting number finished a step (UiWindow_PlayNumericAdjustmentSound.c:3) */
    KIT_SOUND_NOTICE = 22,        /* a notice or summary appears (UiWindow_HandleUnitSummaryMessage.c:89) */
} KitSound;

typedef void (*KitSoundPlayer)(void *user, int id);

/* The host's player; NULL for silence. */
void kit_sound_set_player(KitSoundPlayer play, void *user);
/* Play ID through the host's player. Returns 1 when one is set. */
int kit_sound(int id);

/* What a list does on input, as UiList_PlayActionSound.c:5-32 maps it:
 * action 0 confirm, 1 cancel, 2 confirm refused, 3 the selection moved. */
int kit_sound_list_action(int action);

#endif
