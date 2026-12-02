/* Item Info's pages that the shop and the party share, drawn in the kit:
 * the permission page (L: who can equip the item) and the ability preview
 * (R: the abilities the item teaches). docs/native/views/shop.md section 1
 * and party.md "Item Info pages". The readers are in read_item_info.h. */
#ifndef PORT_UI_ITEM_INFO_H
#define PORT_UI_ITEM_INFO_H

#include "canvas.h"

/* One cell of the permission page (ItemInfoEquipmentPermissionView.c:62-150),
 * in the game's atlas order: a job label, its first unit type, whether the
 * job is known (its save flag and roster template), and the item type's
 * permission for it (0: cannot equip). */
enum { ITEM_JOBS_MAX = 58 };
typedef struct {
    int label, unit_type, available, permission;
} ItemJob;

/* One ability of the preview. The shop's (ItemMenuAbilityPreviewRuntime.c)
 * shows the AP; the party's (PartyMenu_RefreshItemLearningPreview.c) also
 * the selected unit's progress. */
typedef struct {
    int ability, ap;       /* ap: max AP x10, as the row shows it */
    int shows_job, job_type; /* the job that learns it: its first unit type */
    int shows_progress, percent, learned;
} ItemPreviewRow;

typedef struct {
    int count, selected;
    ItemPreviewRow rows[3];
} ItemPreview;

/* The permission page in R: the item's icon and name, then every job four
 * to a row, the ones that can equip it lit, unknown jobs as the game's
 * unknown-job label. */
void item_info_draw_permissions(Canvas *c, UiRect r, int item, const ItemJob *jobs, int njobs);
/* The preview's rows in R under the item's icon and name; HITS (or NULL)
 * gets each row's rectangle. Returns the y under the last row. */
int item_info_draw_preview(Canvas *c, UiRect r, int item, const ItemPreview *p, UiRect *hits);
/* The selected ability's help (group 31, the game's help popup text) in BOX. */
void item_info_draw_ability_help(Canvas *c, UiRect box, const ItemPreview *p);

#endif
