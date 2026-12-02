#include "read_dispatch.h"

#include <string.h>

#include "ram.h"

/* docs/native/views/clan-travel.md "Dispatch party"; include/clan_pub.h:
 * the window (0x2e0) +0x7c state, +0x80 quest, +0x82 destinations, +0x83
 * the selected one, +0xa8 flags, +0xcc entries (0x7c each: the 0x20-byte
 * prefix, slot evaluations from +0x20 at 0xc each, +0x78 resultCode),
 * +0x2c8 the destination list (MenuWidgetContentLists). */
enum {
    CURRENT_SCENE = 0x02126160, SCENE_SUBMODE = 0x0212615c,
    CLAN_PUB_WINDOW = 0x02142960,   /* gClanPubWindow (ov007 symbols.txt) */
    CLAN_PUB_HANDLER = 0x02135158,  /* ClanPub_HandleMessage (ov007) */
    REGISTRY = 0x02130fc8, ROOTS = 0x1c,
    WINDOW_SIZE = 0x2e0, ENTRY = 0xcc, ENTRY_SIZE = 0x7c,
    LISTS_SIZE = 0x400,
};

/* the window is a registered, visible root with ClanPub_HandleMessage: the
 * ov007 global is only the window's while ov007 is loaded */
static int registered(uint32_t w)
{
    for (int i = 0; i < ROOTS; i++) {
        uint32_t object = ui_read32(REGISTRY + 4 * (uint32_t)i);
        if (object == w)
            return (ui_read32(object) & ~1u) == CLAN_PUB_HANDLER && (ui_read32(object + 0x78) & 4);
    }
    return 0;
}

int dispatch_read(DispatchSnapshot *s)
{
    memset(s, 0, sizeof *s);
    int sub = ui_read16(SCENE_SUBMODE);
    if (ui_read16(CURRENT_SCENE) != 2 || (sub != 4 && sub != 6))
        return 0;
    uint32_t w = ui_read32(CLAN_PUB_WINDOW);
    if (!ui_in_main_ram(w, WINDOW_SIZE) || !registered(w))
        return 0;
    s->state = ui_read8(w + 0x7c);
    s->flags = ui_read32(w + 0xa8);
    s->quest = ui_read16(w + 0x80);
    s->count = ui_read8(w + 0x82);
    if (s->count > DISPATCH_ENTRIES)
        s->count = DISPATCH_ENTRIES;
    s->header_index = ui_read8(w + 0x83);
    for (int i = 0; i < s->count; i++) {
        uint32_t e = w + ENTRY + ENTRY_SIZE * (uint32_t)i;
        DispatchEntry *d = &s->entries[i];
        d->id = ui_read16(e);
        d->area_message = 4000 + ui_read8(e + 2);
        d->size = ui_read8(e + 3);
        d->units = ui_read8(e + 4);
        d->lead_code = ui_read8(e + 5);
        for (int k = 0; k < DISPATCH_SLOTS; k++) {
            d->slot_unit[k] = ui_read32(e + 8 + 4 * (uint32_t)k);
            d->slot_code[k] = ui_read8(e + 0x20 + 0xc * (uint32_t)k + 0xb);
        }
        d->result = ui_read8(e + 0x78);
    }
    /* states 3, 10, 11: the entry header over the formation
     * (ClanPubWindow.c:57-64, :170-190) */
    s->header = s->state == 3 || s->state == 10 || s->state == 11;
    uint32_t lists = ui_read32(w + 0x2c8);
    if (ui_in_main_ram(lists, LISTS_SIZE) && (ui_read32(lists + 0x78) & 4)) {
        s->lists = 1;
        /* the preview list (UiList +0x3f0): cursor and scroll rows
         * (include/ui_list.h:96-101; MenuWidget_HandleListFocusInput.c:85-88) */
        uint32_t list = ui_read32(lists + 0x3f0);
        if (ui_in_main_ram(list, 0xaa))
            s->cursor = (short)ui_read16(list + 0x9e) * ((short)ui_read16(list + 0xa6) + (short)ui_read16(list + 0xa4)) +
                        (short)ui_read16(list + 0xa8) + (short)ui_read16(list + 0xa2);
        if (s->cursor < 0 || s->cursor >= s->count)
            s->cursor = 0;
        /* the Dispatch row: lists +0x3fc, focused while +0x2ec bit 2 is set
         * (include/menu_widget_kinds.h:540, :685) */
        uint32_t row = ui_read32(lists + 0x3fc);
        s->dispatch_row = ui_in_main_ram(row, 0x80) && (ui_read32(row + 0x78) & 4);
        s->dispatch_focus = s->dispatch_row && (ui_read32(lists + 0x2ec) & 4);
    }
    return 1;
}
