#include "views.h"
#include "inline_graphic.h"
#include "motion.h"
#include "reduce_motion.h"

#include "view.h"
#include "widgets.h"

extern const View view_shop;
extern const View view_story;
extern const View view_battle;
extern const View view_party;
extern const View view_title;
extern const View view_name;
extern const View view_save;
extern const View view_credits;
extern const View view_travel;
extern const View view_clan;
extern const View view_pub;
extern const View view_dispatch;
extern const View view_bazaar;
extern const View view_auction;
extern const View view_auction_hall;
extern const View view_scion;
extern const View view_scene;

void views_register(void)
{
    if (ui_kit_init() == 0)
        inline_graphic_install(); /* reads the game's tables from RAM, so here, not in the kit */
    motion_set_reduced(host_reduce_motion());
    ui_register_view(&view_shop);
    ui_register_view(&view_auction_hall); /* ahead of story: claims the hall's event lines */
    ui_register_view(&view_story);
    ui_register_view(&view_scion); /* ahead of battle: the Scion effect's fade and restore are battle frames */
    ui_register_view(&view_battle);
    ui_register_view(&view_party);
    ui_register_view(&view_title);
    ui_register_view(&view_name);
    ui_register_view(&view_save);
    ui_register_view(&view_credits);
    ui_register_view(&view_travel);
    ui_register_view(&view_dispatch); /* ahead of clan and pub: the dispatch party opens from both */
    ui_register_view(&view_clan);
    ui_register_view(&view_pub);
    ui_register_view(&view_bazaar);
    ui_register_view(&view_auction);
    ui_register_view(&view_scene); /* last: pass-through */
}
