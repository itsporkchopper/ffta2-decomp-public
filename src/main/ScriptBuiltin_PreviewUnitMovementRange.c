#include "types.h"
typedef struct { u8 pad[0xc0]; void *f0c0; } H;
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinPreviewUnitMovementRangeArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void Battle_SetUnitSelectionEnabled(s32 a);
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32 a);
extern H *UnitActor_FindByUnit(u8 *a, s32 b);
extern void Map_GetTileDimensions(u8 *a, u8 *b);
extern void *Battle_AllocateTileSearchRequest(u8 a, u8 b);
extern void Battle_InitializeTileSearchRequestFromUnit(void *p, s32 x);
extern void Battle_EnqueueTileSearchRequest(void *p);
extern s32 Battle_IsTileSearchRequestQueued(void *p);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Battle_GetUnitTileHighlightCode(s32 a);
extern void Battle_HighlightTileSearchResults(void *p, s32 a, s32 b);
extern void UnitActorManager_SetPaletteTintMode(u8 *p, s32 a);
extern s32 Pad_GetHeld(void);
extern void UnitActorManager_SetPaletteEffectsEnabled(u8 *p, s32 a);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(s32 a);
extern void Mem_Free(void *p);
s32 ScriptBuiltin_PreviewUnitMovementRange(void *self, u32 functionId)
{
    s32 a;
    u8 x, y;
    u32 fl;
    s32 st;
    s32 id;
    H *h;
    void *c;
    void *p;
    s32 t;
    ScriptVm_ReadArguments(self, gScriptBuiltinPreviewUnitMovementRangeArgumentFormat, &a);
    fl = *(u32 *)(Battle_GetContext() + 0xc000 + 0x930);
    Battle_SetUnitSelectionEnabled(0);
    st = MapCursor_GetMode();
    MapCursor_SetMode(3);
    id = a;
    c = 0;
    if (id != 0) {
        h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, id);
        if (h != 0) {
            if (h->f0c0 == 0) {
                Map_GetTileDimensions(&x, &y);
                c = Battle_AllocateTileSearchRequest(x, y);
                Battle_InitializeTileSearchRequestFromUnit(c, a);
                Battle_EnqueueTileSearchRequest(c);
            }
            t = 1;
            p = 0;
        w:
            if (Battle_IsTileSearchRequestQueued(p) != 0) {
                ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
                goto w;
            }
            if (c != 0) p = c; else p = h->f0c0;
            t = Unit_GetBattleSlotProperty(a, 0x34);
            Battle_HighlightTileSearchResults(p, (u8)Battle_GetUnitTileHighlightCode(a), (u16)t);
        }
    }
    UnitActorManager_SetPaletteTintMode(Battle_GetContext() + 0x1b8 + 0x9c00, 4);
    ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(1);
    t = 1;
w2:
    if (Pad_GetHeld() & 2) {
        ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
        goto w2;
    }
    UnitActorManager_SetPaletteTintMode(Battle_GetContext() + 0x1b8 + 0x9c00, 0);
    UnitActorManager_SetPaletteEffectsEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, 1);
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    if (c != 0) Mem_Free(c);
    MapCursor_SetMode(st);
    *(u32 *)(Battle_GetContext() + 0xc000 + 0x930) = fl;
    Battle_SetUnitSelectionEnabled((*(u32 *)(Battle_GetContext() + 0xc000 + 0x930) & 1) != 0);
    return 2;
}
