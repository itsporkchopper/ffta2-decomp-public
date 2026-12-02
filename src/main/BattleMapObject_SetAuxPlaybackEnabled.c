#include "save_data.h"
typedef struct { u32 f0, f4, f8, fc, f10; } E;
typedef struct { u8 p[0x10]; s16 auxPlaybackKey; } O;
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *);
extern u32 BattleMapObject_NormalizeAuxPlaybackSelector(u8);
extern s16 EfxAux_AppendTilePlaybackNode(u32, u8, u8);
extern void EfxAux_RemoveSharedPlaybackNodeByKey(s16);
void BattleMapObject_SetAuxPlaybackEnabled(O *mapObjectEntry, u32 enabled, u32 updateTileOverride)
{
    if (enabled != 0) {
        if (mapObjectEntry->auxPlaybackKey == 0) {
            u32 normalizedSelector = BattleMapObject_NormalizeAuxPlaybackSelector(BattleMapObject_GetTileData(mapObjectEntry)->auxPlaybackSelector);
            SaveMapObjectTileData *p = BattleMapObject_GetTileData(mapObjectEntry);
            SaveMapObjectTileData *q = BattleMapObject_GetTileData(mapObjectEntry);
            mapObjectEntry->auxPlaybackKey = EfxAux_AppendTilePlaybackNode(normalizedSelector, p->tileX, q->tileY);
        }
    } else if (mapObjectEntry->auxPlaybackKey != 0) {
        EfxAux_RemoveSharedPlaybackNodeByKey(mapObjectEntry->auxPlaybackKey);
        mapObjectEntry->auxPlaybackKey = 0;
    }
    if (updateTileOverride != 0) {
        BattleMapObject_GetTileData(mapObjectEntry)->auxPlaybackOverride = enabled;
    }
}
