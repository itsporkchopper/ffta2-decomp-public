/* The clan card, drawn natively for the one-screen Clan hub views (the
 * clan menu, its sub-screens and the pub): the DS shows it on the upper
 * screen as sub-engine tiles and sprites
 * (MenuGraphicsSubScreenMenuRuntime.c:263-411); here it is a kit panel
 * from the same save fields (read_clan.h ClanCard), with the talent icons
 * and names from the pub's own art (pub_clan layout 2). */
#ifndef PORT_UI_CLAN_CARD_H
#define PORT_UI_CLAN_CARD_H

#include "canvas.h"
#include "dsl.h"
#include "read_clan.h"

enum { CLAN_CARD_W = 256, CLAN_CARD_H = 184 };

/* Draw CARD with its top-left at X, Y (CLAN_CARD_W x CLAN_CARD_H). */
void clan_card_draw(Canvas *c, int x, int y, const ClanCard *card);

/* Talent I's icon and name images (pub_clan layout 2, the card's talent
 * order), or NULL. The name is copied to OUT with the palette the game
 * draws it in: REQUIRED (a quest asks for the talent) or not. */
const DslElement *clan_talent_icon(const Dsl *art, int i);
const DslElement *clan_talent_name(const Dsl *art, int i, int required, DslElement *out);

/* The clan menu's parchment over the whole canvas (view_clan.c), once the
 * clan menu has been drawn; 0 (nothing drawn) before. */
int clan_parchment(Canvas *c);

#endif
