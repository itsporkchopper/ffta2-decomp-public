#include "item_info.h"

#include "art.h"
#include "font.h"
#include "strings.h"
#include "text.h"
#include "widgets.h"

enum {
    MSG_JOB = 1000, MSG_ABILITY = 3000, MSG_ITEM = 11000, MSG_UNKNOWN_JOB = 9154,
    HELP_GROUP = 31, PERM_COLS = 4, PERM_ROW_H = 16,
};

/* the item's icon and name on R's first line */
static void item_line(Canvas *c, UiRect r, int x, int y, int item)
{
    if (!item)
        return;
    UiImage icon;
    if (art_item_icon(item, &icon) == 0)
        canvas_blit(c, r, x, y, &icon, (UiRect){0, 0, 16, 16});
    ui_message(c, (UiRect){x + 20, y, r.w - 40, 16}, MSG_ITEM + item, UI_LEFT, UI_INK);
}

void item_info_draw_permissions(Canvas *c, UiRect r, int item, const ItemJob *jobs, int njobs)
{
    ui_panel(c, r, UI_PANEL_INFO);
    int x = r.x + 10, y = r.y + 8;
    item_line(c, r, x, y, item);
    ui_ascii(c, (UiRect){x, y + 18, r.w - 20, 16}, ui_string(S_WHO_CAN_EQUIP), UI_LEFT, UI_INK_HEADER);
    int gy = y + 40, cw = (r.w - 20) / PERM_COLS;
    canvas_fill(c, (UiRect){r.x + 6, gy - 4, r.w - 12, 1}, UI_RGBA(255, 255, 255, 40));
    for (int i = 0; i < njobs; i++) {
        const ItemJob *j = &jobs[i];
        UiRect cell = {x + (i % PERM_COLS) * cw, gy + (i / PERM_COLS) * PERM_ROW_H, cw - 4, PERM_ROW_H};
        if (!j->available) {
            ui_message(c, (UiRect){cell.x + 3, cell.y, cell.w - 6, cell.h}, MSG_UNKNOWN_JOB, UI_LEFT, UI_INK_DIM);
            continue;
        }
        if (j->permission)
            canvas_fill(c, (UiRect){cell.x, cell.y + 1, cell.w, cell.h - 2}, UI_RGBA(236, 120, 64, 200));
        ui_message(c, (UiRect){cell.x + 3, cell.y, cell.w - 6, cell.h}, MSG_JOB + j->unit_type, UI_LEFT,
                   j->permission ? UI_INK : UI_INK_SOFT);
    }
}

int item_info_draw_preview(Canvas *c, UiRect r, int item, const ItemPreview *p, UiRect *hits)
{
    ui_panel(c, r, UI_PANEL_INFO);
    int x = r.x + 10, y = r.y + 8;
    item_line(c, r, x, y, item);
    ui_message(c, (UiRect){x, y + 18, r.w - 20, 16}, M_ABILITIES, UI_LEFT, UI_INK_HEADER);
    int ry = y + 40;
    for (int i = 0; i < p->count; i++) {
        const ItemPreviewRow *row = &p->rows[i];
        int h = row->shows_progress ? 40 : 34;
        UiRect box = {r.x + 6, ry, r.w - 12, h};
        if (hits)
            hits[i] = box;
        int selected = i == p->selected;
        canvas_fill(c, box, selected ? UI_RGBA(236, 120, 64, 200) : UI_RGBA(0, 0, 0, 56));
        ui_message(c, (UiRect){box.x + 6, box.y + 1, box.w - 12, 16}, MSG_ABILITY + row->ability, UI_LEFT, UI_INK);
        if (row->shows_job) {
            ui_ascii(c, (UiRect){box.x + 6, box.y + 17, 60, 16}, "AP", UI_LEFT, UI_INK_HEADER);
            ui_number(c, (UiRect){box.x + 24, box.y + 17, 40, 16}, row->ap, UI_RIGHT, UI_INK);
            ui_message(c, (UiRect){box.x + 80, box.y + 17, box.w - 86, 16}, MSG_JOB + row->job_type, UI_RIGHT,
                       selected ? UI_INK : UI_INK_ACCENT);
        }
        if (row->shows_progress) {
            /* the unit's progress toward it (the game's bar: percent of
             * max AP, full once learned) */
            UiRect track = {box.x + 6, box.y + h - 5, box.w - 12, 2};
            canvas_fill(c, track, UI_RGBA(0, 0, 0, 120));
            int percent = row->learned ? 100 : row->percent < 0 ? 0 : row->percent > 100 ? 100 : row->percent;
            canvas_fill(c, (UiRect){track.x, track.y, track.w * percent / 100, 2},
                        row->learned ? UI_RGBA(250, 214, 96, 255) : UI_RGBA(96, 208, 120, 255));
        }
        ry += h + 2;
    }
    return ry;
}

void item_info_draw_ability_help(Canvas *c, UiRect box, const ItemPreview *p)
{
    if (p->selected < 0 || p->selected >= p->count)
        return;
    int length = 0;
    const unsigned char *text = text_message(HELP_GROUP, p->rows[p->selected].ability, &length);
    if (text)
        font_draw(c, box, box.x, box.y, text, length, UI_INK_SOFT);
}
