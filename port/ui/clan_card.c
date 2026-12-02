#include "clan_card.h"

#include <stddef.h>

#include "dsl.h"
#include "strings.h"
#include "widgets.h"

enum {
    MSG_NO_NAME = 9154, MSG_AREAS = 16005, MSG_CP = 16002, MSG_GIL = 18014,
    MSG_ACCEPTED = 17009, MSG_DISPATCHED = 17010,
};

/* pub_clan layout 2, the requirements page's talent rows: icon (17x17)
 * and name (64x16) per talent, in the card's order (Negotiation,
 * Aptitude, Teamwork, Adaptability; save +0x2664 bytes 0-3, as the card
 * draws counter i in row i, MenuGraphicsSubScreenMenuRuntime.c:283-352).
 * The rows are gMenuWidgetEntryGroup1DisplayPreset's {icon, text, number,
 * palette target, ...} (ov007/MenuWidgetDisplayRecordData.c:83-88). */
static const int talent_icon[CLAN_TALENTS] = {0x28, 0x2e, 0x71, 0x77};
static const int talent_name[CLAN_TALENTS] = {0x80, 0x83, 0x84, 0x85};

const DslElement *clan_talent_icon(const Dsl *art, int i)
{
    return art && i >= 0 && i < CLAN_TALENTS ? dsl_find(art, 2, talent_icon[i]) : NULL;
}

/* The names' palettes in the file differ (0x80 palette 11, 0x83-0x85
 * palette 0) and the game never shows them: before the requirements page
 * draws the four rows (always four, MenuWidget_BuildEntryGroupDisplayData.c:57-68)
 * it sets each name's palette to 0xb when the quest requires that talent,
 * else 8 (ov007/MenuWidget_UpdateEntryGroupDisplay.c:52-60). */
const DslElement *clan_talent_name(const Dsl *art, int i, int required, DslElement *out)
{
    const DslElement *e = art && i >= 0 && i < CLAN_TALENTS ? dsl_find(art, 2, talent_name[i]) : NULL;
    if (!e)
        return NULL;
    *out = *e;
    out->palette = required ? 0xb : 8;
    return out;
}
/* bar colours sampled from each talent's icon */
static const unsigned int talent_rgba[CLAN_TALENTS] = {
    UI_RGBA(72, 152, 232, 255), UI_RGBA(224, 88, 64, 255), UI_RGBA(80, 184, 80, 255), UI_RGBA(160, 96, 216, 255),
};

static void stat(Canvas *c, UiRect r, int message, const char *label, long value, const char *suffix)
{
    if (message)
        ui_message(c, r, message, UI_LEFT, UI_INK_SOFT);
    else
        ui_ascii(c, r, label, UI_LEFT, UI_INK_SOFT);
    UiRect v = {r.x, r.y, r.w - (suffix ? 20 : 0), r.h};
    if (value < 0)
        ui_ascii(c, v, "-", UI_RIGHT, UI_INK_DIM);
    else
        ui_number(c, v, value, UI_RIGHT, UI_INK);
    if (suffix)
        ui_ascii(c, (UiRect){r.x + r.w - 20, r.y, 20, r.h}, suffix, UI_RIGHT, UI_INK_SOFT);
}

void clan_card_draw(Canvas *c, int x, int y, const ClanCard *card)
{
    UiRect box = {x, y, CLAN_CARD_W, CLAN_CARD_H};
    ui_panel(c, box, UI_PANEL_INFO);
    /* the clan: name, then its title */
    UiRect head = {x + 10, y + 6, CLAN_CARD_W - 20, 16};
    if (card->name_length)
        ui_text(c, head, card->name, card->name_length, UI_LEFT, UI_INK);
    else
        ui_message(c, head, MSG_NO_NAME, UI_LEFT, UI_INK);
    if (card->title)
        ui_message(c, head, card->title, UI_RIGHT, UI_INK_HEADER);
    canvas_fill(c, (UiRect){x + 8, y + 24, CLAN_CARD_W - 16, 1}, UI_RGBA(0, 0, 0, 96));
    /* the talents: icon, name, value and a bar out of 99 */
    const Dsl *art = NULL;
    dsl_open("pub_clan", &art);
    for (int i = 0; i < CLAN_TALENTS; i++) {
        int ry = y + 30 + 18 * i;
        /* every name as the requirements page shows a talent the quest
         * does not ask for: the four alike */
        DslElement named;
        const DslElement *icon = clan_talent_icon(art, i), *name = clan_talent_name(art, i, 0, &named);
        if (icon)
            dsl_draw_image(c, box, x + 8, ry, art, icon);
        if (name)
            dsl_draw_image(c, box, x + 28, ry + 1, art, name);
        ui_number(c, (UiRect){x + 96, ry + 1, 40, 16}, card->talent[i], UI_RIGHT, UI_INK);
        UiRect trough = {x + 144, ry + 6, 100, 6};
        canvas_fill(c, trough, UI_RGBA(0, 0, 0, 140));
        int w = card->talent[i] * (trough.w - 2) / 99;
        if (w > 0)
            canvas_fill(c, (UiRect){trough.x + 1, trough.y + 1, w, trough.h - 2}, talent_rgba[i]);
    }
    canvas_fill(c, (UiRect){x + 8, y + 104, CLAN_CARD_W - 16, 1}, UI_RGBA(0, 0, 0, 96));
    /* the counts, in two columns */
    int cw = (CLAN_CARD_W - 28) / 2, lx = x + 10, rx = x + 18 + cw;
    stat(c, (UiRect){lx, y + 108, cw, 16}, 0, ui_string(S_MEMBERS), card->members, NULL);
    stat(c, (UiRect){lx, y + 124, cw, 16}, MSG_DISPATCHED, NULL, card->dispatched, NULL);
    stat(c, (UiRect){lx, y + 140, cw, 16}, MSG_AREAS, NULL, card->areas, NULL);
    stat(c, (UiRect){rx, y + 108, cw, 16}, MSG_ACCEPTED, NULL, card->accepted, "/15"); /* the limit (message 45013) */
    stat(c, (UiRect){rx, y + 124, cw, 16}, 0, ui_string(S_COMPLETED), card->completed, NULL);
    stat(c, (UiRect){rx, y + 140, cw, 16}, MSG_CP, NULL, card->cp, NULL);
    /* gil, as the card shows it under the talents */
    UiRect g = {x + 10, y + 162, CLAN_CARD_W - 20, 16};
    int w = ui_message(c, g, MSG_GIL, UI_RIGHT, UI_INK_HEADER);
    ui_number(c, (UiRect){g.x, g.y, g.w - w - 4, 16}, card->gil, UI_RIGHT, UI_INK);
}
