#ifndef PORT_BATTLE_WIDE_H
#define PORT_BATTLE_WIDE_H

/* BATTLE_UI: the game's UI layer (Scene_DrawUiTask, the orthographic root
 * trees): windows, menus, text rows. Unrouted drawing stays BATTLE_HUD
 * (effects among it). */
typedef enum { BATTLE_HUD, BATTLE_WORLD, BATTLE_BACKDROP, BATTLE_OVERLAY, BATTLE_UI } BattleGeometry;

void battle_wide_install(void);
void battle_wide_enable(int enabled);
/* Whether the widened list keeps BATTLE_UI polygons (the game's windows and
 * menus); one-screen views drop them to get the scene without its UI. */
void battle_wide_keep_hud(int keep);
/* Whether Map_IntersectsViewportRectangle admits tiles beyond the DS view.
 * It makes the game draw (and time) more tiles, so the one-screen views only
 * allow it in battle, where the stock wide layout has always done it. */
void battle_wide_widen_culling(int widen);
int battle_wide_keeps_hud(void);
int battle_wide_widens_culling(void);
int battle_wide_active(void);
BattleGeometry battle_wide_scope(void);
BattleGeometry battle_wide_dma_begin(unsigned int source);
BattleGeometry battle_wide_set_scope(BattleGeometry scope);
void battle_wide_tag_command(unsigned int address);
void battle_wide_admit_tile(void);
void battle_wide_swap(void);
unsigned int battle_wide_admitted_tiles(void);

#endif
